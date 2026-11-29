// Included once by lua_runtime_bindings.cpp, after Windows/Lua headers.
#include "skeet/script/stack_diagnostics.hpp"
#include <atomic>
namespace skeet::script::diagnostics {
namespace {
constexpr unsigned ring_size = 96;
struct Breadcrumb { char text[224]; };
struct ThreadData {
    const char* event = "unlabelled";
    int callback = -1;
    unsigned depth = 0, written = 0, images = 0;
    bool busy = false;
    std::uint32_t signatures[64]{};
    unsigned repeats[64]{};
    Breadcrumb ring[ring_size]{};
};
thread_local ThreadData thread;
HANDLE log_file = INVALID_HANDLE_VALUE;
PVOID observer = nullptr;
std::atomic_flag lock = ATOMIC_FLAG_INIT;
std::atomic<unsigned> errors{0};
std::atomic<unsigned> handler_failures{0};
std::atomic<unsigned> native_faults{0};
std::atomic<unsigned> image_failures{0};
std::atomic<unsigned> dropped{0};
std::atomic<unsigned> bytes_written{0};
char log_path[MAX_PATH + 64]{};
constexpr unsigned max_bytes = 24u * 1024u * 1024u;
void line(const char* text) noexcept {
    if (log_file == INVALID_HANDLE_VALUE) return;
    if (lock.test_and_set(std::memory_order_acquire)) { ++dropped; return; }
    const DWORD saved = GetLastError();
    if (bytes_written.load(std::memory_order_relaxed) < max_bytes) {
        char output[1536];
        const int n = std::snprintf(output, sizeof output,
            "tick=%lu tid=%lu event=%.96s callback=%d depth=%u %s\r\n",
            static_cast<unsigned long>(GetTickCount()),
            static_cast<unsigned long>(GetCurrentThreadId()), thread.event,
            thread.callback, thread.depth, text ? text : "(null)");
        if (n > 0) {
            const DWORD length = static_cast<DWORD>(n < int(sizeof output) ? n : int(sizeof output)-1);
            DWORD done = 0;
            if (WriteFile(log_file, output, length, &done, nullptr)) bytes_written += done;
        }
    }
    SetLastError(saved);
    lock.clear(std::memory_order_release);
}
void recent() noexcept {
    const unsigned count = thread.written < ring_size ? thread.written : ring_size;
    for (unsigned i = 0; i < count; ++i) {
        const unsigned at = (thread.written - count + i) % ring_size;
        line(thread.ring[at].text);
    }
}
void trace(lua_State* L) noexcept {
    lua_Debug ar{};
    unsigned level = 0;
    for (; level < 96 && lua_getstack(L, int(level), &ar); ++level) {
        if (!lua_getinfo(L, "Sln", &ar)) break;
        char b[768];
        std::snprintf(b, sizeof b, "LUA_FRAME level=%u source=%.320s line=%d defined=%d name=%.120s kind=%.16s",
            level, ar.source ? ar.source : "?", ar.currentline, ar.linedefined,
            ar.name ? ar.name : "?", ar.what ? ar.what : "?");
        line(b);
    }
    if (level == 96) line("LUA_TRACE_TRUNCATED at 96 frames");
}
LONG CALLBACK native_fault(EXCEPTION_POINTERS* p) noexcept {
    if (!p || !p->ExceptionRecord || !p->ContextRecord) return EXCEPTION_CONTINUE_SEARCH;
    const auto code = p->ExceptionRecord->ExceptionCode;
    if (code != 0xC00000FDu && code != 0xC0000005u && code != 0xC000001Du && code != 0xC0000094u)
        return EXCEPTION_CONTINUE_SEARCH;
    if (thread.busy) return EXCEPTION_CONTINUE_SEARCH;
    const unsigned seen = ++native_faults;
    if (seen > 8 && (seen & (seen-1)) != 0) return EXCEPTION_CONTINUE_SEARCH;
    thread.busy = true;
    char b[384];
#if defined(_M_IX86) || defined(__i386__)
    const auto* r = p->ContextRecord;
    std::snprintf(b, sizeof b, "NATIVE_OBSERVED code=%08lX ip=%08lX sp=%08lX bp=%08lX ax=%08lX bx=%08lX cx=%08lX dx=%08lX first_chance=1 NOT_PROOF_OF_FATAL",
        static_cast<unsigned long>(code), static_cast<unsigned long>(r->Eip),
        static_cast<unsigned long>(r->Esp), static_cast<unsigned long>(r->Ebp),
        static_cast<unsigned long>(r->Eax), static_cast<unsigned long>(r->Ebx),
        static_cast<unsigned long>(r->Ecx), static_cast<unsigned long>(r->Edx));
#else
    std::snprintf(b, sizeof b, "NATIVE_OBSERVED code=%08lX address=%p first_chance=1 NOT_PROOF_OF_FATAL",
        static_cast<unsigned long>(code), p->ExceptionRecord->ExceptionAddress);
#endif
    line(b); recent();
    if (log_file != INVALID_HANDLE_VALUE) FlushFileBuffers(log_file);
    thread.busy = false;
    // Observation only; never swallows exceptions or attempts unsafe recovery.
    return EXCEPTION_CONTINUE_SEARCH;
}
}
void animation(const char* stage, const char* values) noexcept {
    static std::atomic<unsigned> count{0};
    if (count.fetch_add(1, std::memory_order_relaxed) >= 65536)
        return;
    char text[640];
    std::snprintf(text, sizeof text, "ANIMATION stage=%s %s", stage, values);
    line(text);
}
void note(const char* kind, const char* text) noexcept {
    const DWORD saved = GetLastError();
    auto& b = thread.ring[thread.written++ % ring_size];
    std::snprintf(b.text, sizeof b.text, "RECENT tick=%lu %.32s %.160s",
                  static_cast<unsigned long>(GetTickCount()), kind ? kind : "?", text ? text : "?");
    SetLastError(saved);
}
Context::Context(const char* event, int id) noexcept
    : previous(thread.event), previous_id(thread.callback),
      previous_depth(thread.depth), previous_busy(thread.busy) {
    thread.event = event ? event : "?"; thread.callback = id;
    note("EVENT_ENTER", thread.event);
}
Context::~Context() noexcept {
    thread.event = previous; thread.callback = previous_id;
    // The outer event context survives the bridge checkpoint/longjmp.
    thread.depth = previous_depth; thread.busy = previous_busy;
}
void start(void* module) noexcept {
    if (log_file != INVALID_HANDLE_VALUE) return;
    const DWORD saved = GetLastError();
    char folder[MAX_PATH]{};
    const DWORD n = GetTempPathA(MAX_PATH, folder);
    if (n && n < MAX_PATH) {
        std::snprintf(log_path, sizeof log_path, "%sskeet_stack_diag_%lu_%lu.log", folder,
            static_cast<unsigned long>(GetCurrentProcessId()), static_cast<unsigned long>(GetTickCount()));
        log_file = CreateFileA(log_path, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE,
                               nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
    }
    if (log_file != INVALID_HANDLE_VALUE) {
        char b[768], module_path[MAX_PATH]{};
        GetModuleFileNameA(static_cast<HMODULE>(module), module_path, MAX_PATH);
        std::snprintf(b, sizeof b, "SESSION build=STACK-DIAG-2-FILTER5 compiled=%s_%s module=%p path=%.260s cap_bytes=%u",
                      __DATE__, __TIME__, module, module_path, max_bytes);
        line(b);
        line("ANIMATION_TRACE_1 enabled limit=65536");
        observer = AddVectoredExceptionHandler(0, native_fault);
        line(observer ? "NATIVE_OBSERVER installed; first-chance only" : "NATIVE_OBSERVER install_failed");
        FlushFileBuffers(log_file);
        OutputDebugStringA(log_path);
    } else OutputDebugStringA("STACK-DIAG-2-FILTER5: cannot create diagnostic file in TEMP");
    SetLastError(saved);
}
void stop() noexcept {
    const DWORD saved = GetLastError();
    if (observer) { RemoveVectoredExceptionHandler(observer); observer = nullptr; }
    if (log_file != INVALID_HANDLE_VALUE) {
        char b[192];std::snprintf(b,sizeof b,"SESSION_END errors=%u image_failures=%u dropped_lines=%u bytes=%u",
            errors.load(),image_failures.load(),dropped.load(),bytes_written.load());line(b);
        FlushFileBuffers(log_file); CloseHandle(log_file); log_file=INVALID_HANDLE_VALUE;
    }
    SetLastError(saved);
}
void lua_report(void* state, const char* message) noexcept {
    if (thread.busy || !state) return;
    thread.busy = true;
    const unsigned number = ++errors;
    // Rate limit separately by error text and event, not just a global counter.
    std::uint32_t signature = 2166136261u;
    const char* parts[2] = {thread.event, message ? message : "(non-string)"};
    for (const char* part : parts)
        for (unsigned i=0; part[i] && i<512; ++i) signature=(signature^static_cast<unsigned char>(part[i]))*16777619u;
    if (!signature) signature=1;
    unsigned slot=signature%64u;
    for (unsigned tries=0; tries<64; ++tries) {
        if (!thread.signatures[slot] || thread.signatures[slot]==signature) break;
        slot=(slot+1u)%64u;
    }
    if (thread.signatures[slot]!=signature) { thread.signatures[slot]=signature; thread.repeats[slot]=0; }
    const unsigned repetition=++thread.repeats[slot];
    const bool full = repetition <= 4 || (repetition & (repetition-1)) == 0;
    if (full) {
        char b[1024];std::snprintf(b,sizeof b,"LUA_ERROR count=%u state=%p top=%d dropped=%u message=%.768s",
            number,state,lua_gettop(static_cast<lua_State*>(state)),dropped.load(),message?message:"(non-string error)");
        line(b);recent();trace(static_cast<lua_State*>(state));line("LUA_ERROR_END");
        if (log_file != INVALID_HANDLE_VALUE) FlushFileBuffers(log_file);
    }
    thread.busy = false;
}
void image(const char* stage, int format, std::uint32_t width, std::uint32_t height,
           std::uint32_t hash, std::uint32_t result) noexcept {
    char b[192];
    std::snprintf(b,sizeof b,"stage=%.48s format=%d size=%ux%u content_hash=%08X result=%08X",
        stage,format,width,height,hash,result);note("IMAGE",b);
    if (std::strncmp(stage,"fail:",5)==0) {
        const unsigned n=++image_failures;
        if (n<=24 || (n&(n-1))==0) {line(b);if(log_file!=INVALID_HANDLE_VALUE)FlushFileBuffers(log_file);}
    }
}
int error_handler(lua_State* L) {
    const char* message = lua_type(L,1)==LUA_TSTRING ? lua_tostring(L,1) : "(non-string Lua error)";
    lua_report(L,message);
    // Return the SAME error object, not a replacement string; no Lua callbacks.
    return 1;
}
int protected_call(void* state,int arguments,int results,int handler) {
    auto* L=static_cast<lua_State*>(state);
    const int base=lua_gettop(L)-arguments;
    // Keep event breadcrumbs and the error handler/trace below, but do not
    // format strings or inspect debug metadata on every successful callback.
    // The handler records the live Lua stack before an error unwinds it.
    char b[512];
    const unsigned previous_depth = thread.depth;
    thread.depth = previous_depth + 1;
    int status;
    if (handler==0 && lua_checkstack(L,1)) {
        lua_pushcfunction(L,error_handler);lua_insert(L,base);
        status=lua_pcall(L,arguments,results,base);
        lua_remove(L,base);
    } else {
        status=lua_pcall(L,arguments,results,handler);
        if(status)lua_report(L,lua_type(L,-1)==LUA_TSTRING?lua_tostring(L,-1):"custom handler error; traceback already unwound");
    }
    thread.depth = previous_depth;
    if(status) {
        std::snprintf(b,sizeof b,"status=%d top_after=%d; 5 means error handler failed",status,lua_gettop(L));
        note("PCALL_RETURN_ERROR",b);
        if (status==LUA_ERRERR) {
            const unsigned n=++handler_failures;
            if (n<=4 || (n&(n-1))==0) {
                char summary[640];
                std::snprintf(summary,sizeof summary,"ERROR_HANDLER_FAILURE count=%u %s",n,b);
                line(summary);
                if(log_file!=INVALID_HANDLE_VALUE)FlushFileBuffers(log_file);
            }
        }
    }
    return status;
}
} // namespace skeet::script::diagnostics
