#include "skeet/menu/script_editor.hpp"
#include "skeet/menu/window_render.hpp"
#include "skeet/menu_window.hpp"
#include "skeet/config_storage/presets.hpp"
#include "skeet/text_metrics.hpp"
#include <algorithm>
#include <array>
#include <cstring>
#include <filesystem>
#include <optional>
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <shellapi.h>

namespace skeet::ui {
namespace {
constexpr DWORD max_bytes = 16 * 1024 * 1024;
const wchar_t* wide(const std::u16string& value) {
    static_assert(sizeof(wchar_t) == sizeof(char16_t));
    return reinterpret_cast<const wchar_t*>(value.c_str());
}
std::optional<std::string> read_text(const std::u16string& path) {
    HANDLE file = CreateFileW(wide(path), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_DELETE,
                              nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return {};
    LARGE_INTEGER size{};
    const bool valid =
        GetFileSizeEx(file, &size) && size.QuadPart >= 0 && size.QuadPart <= max_bytes;
    std::string result(valid ? static_cast<std::size_t>(size.QuadPart) : 0, '\0');
    DWORD count = 0;
    const bool ok = valid && ReadFile(file, result.data(), DWORD(result.size()), &count, nullptr) &&
                    count == result.size();
    CloseHandle(file);
    if (!ok)
        return {};
    return result;
}
bool write_text(const std::u16string& path, const std::string& data, const std::string& baseline) {
    std::array<wchar_t, MAX_PATH> temp{};
    const auto directory = std::filesystem::path(path).parent_path();
    if (!GetTempFileNameW(directory.c_str(), L"lua", 0, temp.data()))
        return false;
    HANDLE file = CreateFileW(temp.data(), GENERIC_WRITE, 0, nullptr, TRUNCATE_EXISTING,
                              FILE_ATTRIBUTE_NORMAL, nullptr);
    bool ok = false;
    if (file != INVALID_HANDLE_VALUE) {
        DWORD count = 0;
        ok = WriteFile(file, data.data(), DWORD(data.size()), &count, nullptr) &&
             count == data.size() && FlushFileBuffers(file);
        CloseHandle(file);
    }
    if (ok && read_text(path) == baseline &&
        ReplaceFileW(wide(path), temp.data(), nullptr, 0, nullptr, nullptr))
        return true;
    DeleteFileW(temp.data());
    return false;
}
struct LuaToken {
    std::size_t end;
    std::uint32_t color;
};
LuaToken lua_token(std::u16string_view line, std::size_t start) {
    constexpr unsigned normal = 0xffdddddd, comment = 0xff82936f, literal = 0xffe6bd77;
    const auto c = line[start];
    if (line.substr(start).starts_with(u"--"))
        return {line.size(), comment};
    if (c == u'"' || c == u'\'') {
        auto end = start + 1;
        while (end < line.size()) {
            if (line[end++] == c)
                break;
            if (line[end - 1] == u'\\' && end < line.size())
                ++end;
        }
        return {end, literal};
    }
    const auto digit = [](char16_t ch) { return ch >= u'0' && ch <= u'9'; };
    const auto letter = [](char16_t ch) {
        return (ch >= u'a' && ch <= u'z') || (ch >= u'A' && ch <= u'Z') || ch == u'_';
    };
    if (digit(c)) {
        auto end = start + 1;
        while (end < line.size() && (digit(line[end]) || letter(line[end]) || line[end] == u'.'))
            ++end;
        return {end, literal};
    }
    if (!letter(c))
        return {start + 1, normal};
    auto end = start + 1;
    while (end < line.size() && (letter(line[end]) || digit(line[end])))
        ++end;
    constexpr std::u16string_view keywords[] = {
        u"and",      u"break",  u"do",   u"else", u"elseif", u"end",  u"false", u"for",
        u"function", u"goto",   u"if",   u"in",   u"local",  u"nil",  u"not",   u"or",
        u"repeat",   u"return", u"then", u"true", u"until",  u"while"};
    const auto word = line.substr(start, end - start);
    if (std::find(std::begin(keywords), std::end(keywords), word) != std::end(keywords))
        return {end, 0xffc9a1e7};
    const auto next = line.find_first_not_of(u" \t", end);
    const auto previous = start ? line.find_last_not_of(u" \t", start - 1) : line.npos;
    const bool declaration =
        previous != line.npos && previous >= 7 && line.substr(previous - 7, 8) == u"function";
    return {end, declaration || (next != line.npos && line[next] == u'(') ? 0xff7ac7ed : normal};
}
bool pair(char16_t left, char16_t right) {
    return (left == u'\r' && right == u'\n') ||
           (left >= 0xd800 && left <= 0xdbff && right >= 0xdc00 && right <= 0xdfff);
}
std::u16string clipboard_read(HWND window) {
    std::u16string result;
    if (!OpenClipboard(window))
        return result;
    auto handle = GetClipboardData(CF_UNICODETEXT);
    if (handle) {
        auto count = GlobalSize(handle) / sizeof(char16_t);
        auto* text = static_cast<const char16_t*>(GlobalLock(handle));
        if (text) {
            if (count <= max_bytes)
                result.assign(text, std::find(text, text + count, u'\0'));
            GlobalUnlock(handle);
        }
    }
    CloseClipboard();
    return result;
}
bool clipboard_write(HWND window, std::u16string_view text) {
    if (!OpenClipboard(window))
        return false;
    auto memory = GlobalAlloc(GMEM_MOVEABLE, (text.size() + 1) * sizeof(char16_t));
    auto* out = memory ? static_cast<char16_t*>(GlobalLock(memory)) : nullptr;
    if (out) {
        std::copy(text.begin(), text.end(), out);
        out[text.size()] = 0;
        GlobalUnlock(memory);
    }
    const bool ok = out && EmptyClipboard() && SetClipboardData(CF_UNICODETEXT, memory);
    if (memory && !ok)
        GlobalFree(memory);
    CloseClipboard();
    return ok;
}
}
void ScriptEditor::open(const std::u16string& path) {
    std::lock_guard lock(mutex_);
    if (active_)
        return;
    path_ = path;
    active_ = true;
    dirty_ = finding_ = confirming_ = selecting_ = writable_ = false;
    reveal_ = true;
    placed_ = dragging_ = scrolling_ = false;
    panel_ = {};
    caret_ = anchor_ = first_ = column_ = 0;
    text_.clear();
    query_.clear();
    status_.clear();
    original_.clear();
    auto bytes = read_text(path);
    if (!bytes)
        status_ = u"Cannot read file (16 MB limit)";
    else {
        original_ = std::move(*bytes);
        std::string_view source(original_);
        bom_ = source.starts_with("\xEF\xBB\xBF");
        if (bom_)
            source.remove_prefix(3);
        text_ = config_name_from_utf8(source);
        writable_ = source.find('\0') == source.npos && config_name_to_utf8(text_) == source;
        if (!writable_) {
            text_.clear();
            status_ = u"Only UTF-8 Lua source can be edited";
        }
    }
    const auto eol = text_.find_first_of(u"\r\n");
    newline_ = eol != text_.npos && text_[eol] == u'\r'
                   ? (text_.compare(eol, 2, u"\r\n") == 0 ? u"\r\n" : u"\r")
                   : u"\n";
    index_lines();
}
void ScriptEditor::index_lines() {
    lines_.assign(1, 0);
    for (std::size_t i = 0; i < text_.size(); ++i) {
        if (text_[i] != u'\n' && text_[i] != u'\r')
            continue;
        if (text_[i] == u'\r' && i + 1 < text_.size() && text_[i + 1] == u'\n')
            ++i;
        lines_.push_back(i + 1);
    }
}
std::size_t ScriptEditor::row(std::size_t offset) const {
    return std::size_t(std::upper_bound(lines_.begin(), lines_.end(), offset) - lines_.begin() - 1);
}
std::size_t ScriptEditor::end_of_line(std::size_t line) const {
    if (line + 1 == lines_.size())
        return text_.size();
    auto end = lines_[line + 1] - 1;
    return end > lines_[line] && text_[end] == u'\n' && text_[end - 1] == u'\r' ? end - 1 : end;
}
void ScriptEditor::move(std::size_t to, bool extend) {
    caret_ = std::min(to, text_.size());
    if (caret_ && caret_ < text_.size() && pair(text_[caret_ - 1], text_[caret_]))
        ++caret_;
    if (!extend)
        anchor_ = caret_;
    reveal_ = true;
}
void ScriptEditor::replace(std::u16string_view value) {
    if (!writable_)
        return;
    auto begin = std::min(caret_, anchor_), count = std::max(caret_, anchor_) - begin;
    if (text_.size() - count + value.size() > max_bytes) {
        status_ = u"File too large";
        return;
    }
    if (!count && value.empty())
        return;
    text_.replace(begin, count, value);
    index_lines();
    move(begin + value.size(), false);
    dirty_ = true;
    status_.clear();
}
void ScriptEditor::find_next() {
    if (query_.empty())
        return;
    auto at = text_.find(query_, caret_);
    if (at == text_.npos)
        at = text_.find(query_);
    if (at == text_.npos) {
        status_ = u"No match";
        return;
    }
    anchor_ = at;
    move(at + query_.size(), true);
    status_.clear();
}
bool ScriptEditor::save() {
    if (!writable_)
        return false;
    if (!dirty_) {
        status_ = u"Saved";
        return true;
    }
    if (read_text(path_) != original_) {
        status_ = u"File changed on disk";
        return false;
    }
    auto encoded = config_name_to_utf8(text_);
    if (config_name_from_utf8(encoded) != text_) {
        status_ = u"Invalid Unicode character";
        return false;
    }
    if (bom_)
        encoded.insert(0, "\xEF\xBB\xBF");
    if (encoded.size() > max_bytes || !write_text(path_, encoded, original_)) {
        status_ = u"Save failed";
        return false;
    }
    original_ = std::move(encoded);
    dirty_ = false;
    status_ = u"Saved";
    return true;
}
void ScriptEditor::close() {
    if (dirty_) {
        confirming_ = true;
        status_ = u"Save changes?";
    } else
        active_ = false;
}
bool ScriptEditor::input(MenuWindow& window, WindowMessage& message) {
    std::lock_guard lock(mutex_);
    const auto& m = message.input;
    auto hwnd = reinterpret_cast<HWND>(window.native_window);
    if (m.message >= WM_MOUSEFIRST && m.message <= WM_MOUSELAST) {
        Point p{static_cast<short>(m.key_data), static_cast<short>(m.key_data >> 16)};
        if (m.message == WM_MOUSEWHEEL)
            window.event_services.screen_to_client(window.event_services.context,
                                                   window.native_window, p);
        pointer_ = p;
        const auto limit = std::max(0, int(lines_.size()) - rows_);
        const bool captured = dragging_ || scrolling_ || selecting_;
        if (m.message == WM_LBUTTONUP)
            dragging_ = scrolling_ = selecting_ = false;
        if (!captured && (!placed_ || !contains(panel_, p)))
            return false;
        if (m.message == WM_MOUSEMOVE && dragging_) {
            origin_.x += p.x - drag_anchor_.x;
            origin_.y += p.y - drag_anchor_.y;
            drag_anchor_ = p;
            return true;
        }
        if (scrolling_ && m.message == WM_MOUSEMOVE) {
            const int travel = track_.height - thumb_.height;
            const int offset = std::clamp(p.y - scroll_grab_ - track_.y, 0, std::max(0, travel));
            if (travel > 0)
                first_ = std::size_t(std::int64_t(offset) * limit / travel);
            reveal_ = false;
            return true;
        }
        if (m.message == WM_MOUSEWHEEL) {
            first_ = std::clamp<int>(int(first_) -
                                         3 * static_cast<short>(m.parameter >> 16) / WHEEL_DELTA,
                                     0, std::max(0, int(lines_.size()) - rows_));
            reveal_ = false;
            return true;
        }
        window.cursor = p;
        if (m.message == WM_LBUTTONDOWN) {
            selecting_ = false;
            if (limit && contains(track_, p)) {
                if (contains(thumb_, p)) {
                    scrolling_ = true;
                    scroll_grab_ = p.y - thumb_.y;
                } else {
                    first_ = std::size_t(
                        std::clamp(int(first_) + (p.y < thumb_.y ? -rows_ : rows_), 0, limit));
                    reveal_ = false;
                }
                return true;
            }
            if (p.y < body_.y && (!finding_ || p.y < search_.y)) {
                dragging_ = true;
                drag_anchor_ = p;
                return true;
            }
            if (!confirming_ && contains(buttons_[3], p)) {
                const auto directory = std::filesystem::path(path_).parent_path();
                const auto result = ShellExecuteW(hwnd, L"open", directory.c_str(), nullptr,
                                                  nullptr, SW_SHOWNORMAL);
                if (reinterpret_cast<INT_PTR>(result) <= 32)
                    status_ = u"Cannot open folder";
                return true;
            }
            if (contains(buttons_[0], p)) {
                if (save() && confirming_)
                    active_ = false;
                return true;
            }
            if (contains(buttons_[1], p)) {
                if (confirming_)
                    active_ = false;
                else if (finding_)
                    find_next();
                else {
                    finding_ = true;
                    status_.clear();
                }
                return true;
            }
            if (contains(buttons_[2], p)) {
                if (confirming_) {
                    confirming_ = false;
                    status_.clear();
                } else
                    close();
                return true;
            }
            if (confirming_)
                return true;
            if (contains(body_, p)) {
                finding_ = false;
                selecting_ = true;
            }
        }
        if (selecting_ && (m.message == WM_LBUTTONDOWN || m.message == WM_MOUSEMOVE)) {
            const auto line = std::min(
                first_ + std::size_t(std::clamp((p.y - body_.y - 3) / height_, 0, rows_ - 1)),
                lines_.size() - 1);
            const int col = std::max(0, (p.x - body_.x - 4 + cell_ / 2) / cell_);
            move(std::min(end_of_line(line), lines_[line] + column_ + col),
                 m.message == WM_MOUSEMOVE || (m.parameter & MK_SHIFT));
        }
        return true;
    }
    if (m.message == WM_KEYUP)
        return true;
    const auto key = m.parameter;
    if (m.message == WM_CHAR) {
        if (confirming_)
            return true;
        if (key == 13) {
            if (finding_)
                find_next();
            else
                replace(newline_);
        } else if (key == 9 && !finding_)
            replace(u"\t");
        else if (key >= 32 && key != 127 && key <= 0xffff) {
            const auto c = static_cast<char16_t>(key);
            if (finding_) {
                if (query_.size() < 512)
                    query_.push_back(c);
                status_.clear();
            } else
                replace({&c, 1});
        }
        return true;
    }
    if (m.message != WM_KEYDOWN)
        return false;
    bool ctrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
    bool shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
    if (key == VK_ESCAPE) {
        if (confirming_) {
            confirming_ = false;
            status_.clear();
        } else if (finding_)
            finding_ = false;
        else
            close();
        return true;
    }
    if (confirming_)
        return true;
    if (ctrl && key == 'S') {
        save();
        return true;
    }
    if (ctrl && key == 'F') {
        finding_ = true;
        query_.clear();
        status_.clear();
        return true;
    }
    if (key == VK_F3) {
        finding_ = true;
        find_next();
        return true;
    }
    if (finding_) {
        if (key == VK_BACK && !query_.empty())
            query_.pop_back();
        if (ctrl && key == 'V')
            query_ = clipboard_read(hwnd).substr(0, 512);
        return true;
    }
    const auto line = row(caret_);
    const auto left =
        caret_ == 0 ? 0
                    : caret_ - (caret_ >= 2 && pair(text_[caret_ - 2], text_[caret_ - 1]) ? 2 : 1);
    const auto right =
        caret_ == text_.size()
            ? caret_
            : caret_ +
                  (caret_ + 1 < text_.size() && pair(text_[caret_], text_[caret_ + 1]) ? 2 : 1);
    if (ctrl && key == 'A') {
        anchor_ = 0;
        move(text_.size(), true);
    } else if (ctrl && (key == 'C' || key == 'X')) {
        auto [lo, hi] = std::minmax(caret_, anchor_);
        if (lo != hi && clipboard_write(hwnd, std::u16string_view(text_).substr(lo, hi - lo)) &&
            key == 'X')
            replace({});
    } else if (ctrl && key == 'V') {
        auto value = clipboard_read(hwnd);
        if (!value.empty())
            replace(value);
    } else if (key == VK_BACK || key == VK_DELETE) {
        if (caret_ == anchor_)
            anchor_ = key == VK_BACK ? left : right;
        replace({});
    } else if (key == VK_LEFT || key == VK_RIGHT) {
        auto to = key == VK_LEFT ? left : right;
        if (!shift && caret_ != anchor_)
            to = key == VK_LEFT ? std::min(caret_, anchor_) : std::max(caret_, anchor_);
        move(to, shift);
    } else if (key == VK_HOME || key == VK_END) {
        move(key == VK_HOME ? (ctrl ? 0 : lines_[line]) : (ctrl ? text_.size() : end_of_line(line)),
             shift);
    } else if (key == VK_UP || key == VK_DOWN || key == VK_PRIOR || key == VK_NEXT) {
        int step = key == VK_UP ? -1 : key == VK_DOWN ? 1 : key == VK_PRIOR ? -rows_ : rows_;
        auto target = std::size_t(std::clamp(int(line) + step, 0, int(lines_.size()) - 1));
        move(std::min(end_of_line(target), lines_[target] + caret_ - lines_[line]), shift);
    }
    return true;
}

void ScriptEditor::draw(MenuWindow& window, RenderQueue& q, std::uint32_t accent) {
    std::lock_guard lock(mutex_);
    auto px = [&](int n) { return std::max(1, round_layout_coordinate(n * window.input.scale)); };
    const auto screen = q.screen();
    int w = std::min(px(610), std::max(1, screen.x - 12));
    int h = std::min(px(430), std::max(1, screen.y - 12));
    if (!placed_) {
        const auto right = window.position.x + window.geometry.size.x + px(12);
        const auto left = window.position.x - px(12);
        const auto available = screen.x - right - 6;
        if (available >= px(300)) {
            w = std::min(w, available);
            origin_ = {right, window.position.y};
        } else if (left >= px(300)) {
            w = std::min(w, left);
            origin_ = {left - w, window.position.y};
        } else {
            origin_ = {screen.x - w - 6, window.position.y};
        }
        preferred_width_ = w;
        placed_ = true;
    }
    w = std::min(w, preferred_width_);
    origin_.x = std::clamp(origin_.x, 0, std::max(0, screen.x - w));
    origin_.y = std::clamp(origin_.y, 0, std::max(0, screen.y - h));
    panel_ = {origin_.x, origin_.y, w, h};
    const int x = panel_.x, y = panel_.y, pad = px(15), bottom = y + h - pad - px(35);
    WindowRenderState frame{panel_, window.background_texture};
    draw_window_frame(q, frame);
    draw_window_accent(q, frame);
    const auto filename = std::filesystem::path(path_).filename().u16string();
    q.text(x + pad, y + px(14), 0xffeeeeee, 1, w - 2 * pad, filename + (dirty_ ? u" *" : u""));
    int top = y + px(35);
    if (finding_) {
        search_ = {x + pad, top, w - 2 * pad, px(21)};
        q.outlined_rectangle({search_.x, top, search_.width, search_.height, 0xff191919},
                             0xff323232, 1);
        q.text(x + pad + 4, top + 2, accent, 0, search_.width - 8, u"Find  " + query_ + u"_");
        top += search_.height + 4;
    }
    body_ = {x + pad, top, w - 2 * pad, std::max(1, bottom - top - px(7))};
    q.outlined_rectangle({body_.x, body_.y, body_.width, body_.height, 0xff191919}, 0xff323232, 1);
    auto glyph = measure_text(q, u"M", esp_console_font_flag);
    cell_ = std::max(1, glyph.x);
    height_ = std::max(px(14), glyph.y + 2);
    rows_ = std::max(1, (body_.height - 6) / height_);
    const int track_width = px(10);
    columns_ = std::max(1, (body_.width - track_width - 12) / cell_);
    track_ = {body_.x + body_.width - track_width - 2, body_.y + 3, track_width, body_.height - 6};
    const auto caret_row = row(caret_), col = caret_ - lines_[caret_row];
    first_ = std::min(first_, lines_.size() - 1);
    if (reveal_) {
        first_ = std::clamp(first_, caret_row + 1 > std::size_t(rows_) ? caret_row + 1 - rows_ : 0,
                            caret_row);
        column_ =
            std::clamp(column_, col + 1 > std::size_t(columns_) ? col + 1 - columns_ : 0, col);
        reveal_ = false;
    }
    const int extent = std::max(0, int(lines_.size()) - rows_);
    first_ = std::min(first_, std::size_t(extent));
    if (extent && track_.height > 0) {
        const int thumb_height =
            std::clamp(int(std::int64_t(track_.height) * rows_ / lines_.size()),
                       std::min(px(18), track_.height), track_.height);
        const int offset = int(std::int64_t(first_) * (track_.height - thumb_height) / extent);
        thumb_ = {track_.x, track_.y + offset, track_.width, thumb_height};
        q.rectangle({track_.x, track_.y, track_.width, track_.height, 0xff262626});
        q.rectangle({thumb_.x, thumb_.y, thumb_.width, thumb_.height,
                     scrolling_ || contains(thumb_, pointer_) ? 0xff727272u : 0xff454545u});
    }
    auto [lo, hi] = std::minmax(caret_, anchor_);
    for (int i = 0; i < rows_ && first_ + i < lines_.size(); ++i) {
        auto line = first_ + i;
        auto start = std::min(lines_[line] + column_, end_of_line(line));
        auto end = std::min(start + columns_, end_of_line(line));
        int tx = body_.x + 4, ty = body_.y + 3 + i * height_;
        if (hi > start && lo < end) {
            auto a = std::max(lo, start), b = std::min(hi, end);
            q.rectangle({tx + int(a - start) * cell_, ty, int(b - a) * cell_, height_, 0xff434343});
        }
        const auto line_start = lines_[line];
        auto display = text_.substr(line_start, end - line_start);
        for (auto& ch : display)
            if (ch < 32)
                ch = u' ';
        for (std::size_t offset = 0; offset < display.size();) {
            const auto token = lua_token(display, offset);
            const auto shown = std::max(offset, start - line_start);
            if (shown < token.end) {
                const auto x_offset = int(shown - (start - line_start)) * cell_;
                q.text(tx + x_offset, ty, token.color, esp_console_font_flag,
                       body_.width - track_width - 12 - x_offset,
                       std::u16string_view(display).substr(shown, token.end - shown));
            }
            offset = token.end;
        }
        if (line == caret_row && !finding_ && writable_ && !confirming_ && col >= column_ &&
            col - column_ < std::size_t(columns_))
            q.rectangle({tx + int(col - column_) * cell_, ty, 1, height_ - 1, accent});
    }
    const int bw = std::min(px(64), std::max(1, (w - 2 * pad - 12) / 3));
    const std::array<std::u16string_view, 3> labels{u"Save", confirming_ ? u"Discard" : u"Find",
                                                    confirming_ ? u"Cancel" : u"Close"};
    for (int i = 0; i < 3; ++i) {
        auto& b = buttons_[i];
        b = {x + w - pad - (3 - i) * bw - (2 - i) * 4, bottom, bw, px(24)};
        q.outlined_rectangle({b.x, b.y, b.width, b.height, 0xff323232}, 0xff0c0c0c, 1);
        q.vertical_gradient({b.x + 2, b.y + 2, b.width - 4, b.height - 4,
                             contains(b, window.cursor) ? 0xff272727u : 0xff222222u, 0xff1e1e1e});
        const auto size = measure_text(q, labels[i], 0);
        q.text(b.x + (bw - size.x) / 2, b.y + (b.height - size.y) / 2, 0xffdddddd, 0, bw - 4,
               labels[i]);
    }
    buttons_[3] = {x + pad, bottom, std::min(px(110), std::max(1, buttons_[0].x - x - pad - 5)),
                   px(24)};
    if (!confirming_) {
        const auto& b = buttons_[3];
        q.outlined_rectangle({b.x, b.y, b.width, b.height, 0xff323232}, 0xff0c0c0c, 1);
        q.vertical_gradient({b.x + 2, b.y + 2, b.width - 4, b.height - 4,
                             contains(b, pointer_) ? 0xff272727u : 0xff222222u, 0xff1e1e1e});
        q.text(b.x + 5, b.y + 4, 0xffdddddd, 0, b.width - 10, u"Open in folder");
    }
    q.text(x + pad, bottom + px(24), accent, 0, w - 2 * pad, status_);
}
}
