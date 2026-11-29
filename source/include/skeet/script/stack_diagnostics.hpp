#pragma once
#include <cstdint>
namespace skeet::script::diagnostics {
// File-only diagnostics: never calls the game console, Lua logging or script callbacks.
void start(void* module) noexcept;
void stop() noexcept;
void animation(const char* stage, const char* values) noexcept;
void note(const char* kind, const char* text) noexcept;
void image(const char* stage, int format, std::uint32_t width, std::uint32_t height,
           std::uint32_t hash, std::uint32_t result) noexcept;
void lua_report(void* state, const char* message) noexcept;
struct Context {
    const char* previous;
    int previous_id;
    unsigned previous_depth;
    bool previous_busy;
    Context(const char* event, int id = -1) noexcept;
    ~Context() noexcept;
    Context(const Context&) = delete;
    Context& operator=(const Context&) = delete;
};
}
