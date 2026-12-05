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
        if (m.message == WM_MOUSEWHEEL) {
            first_ = std::clamp<int>(int(first_) -
                                         3 * static_cast<short>(m.parameter >> 16) / WHEEL_DELTA,
                                     0, std::max(0, int(lines_.size()) - rows_));
            reveal_ = false;
            return true;
        }
        window.cursor = p;
        if (m.message == WM_LBUTTONUP)
            selecting_ = false;
        if (m.message == WM_LBUTTONDOWN) {
            selecting_ = false;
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
    panel_ = {std::clamp(window.position.x + (window.geometry.size.x - w) / 2, 0,
                         std::max(0, screen.x - w)),
              std::clamp(window.position.y + (window.geometry.size.y - h) / 2, 0,
                         std::max(0, screen.y - h)),
              w, h};
    const int x = panel_.x, y = panel_.y, pad = px(15), bottom = y + h - pad - px(24);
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
    columns_ = std::max(1, (body_.width - 8) / cell_);
    const auto caret_row = row(caret_), col = caret_ - lines_[caret_row];
    first_ = std::min(first_, lines_.size() - 1);
    if (reveal_) {
        first_ = std::clamp(first_, caret_row + 1 > std::size_t(rows_) ? caret_row + 1 - rows_ : 0,
                            caret_row);
        column_ =
            std::clamp(column_, col + 1 > std::size_t(columns_) ? col + 1 - columns_ : 0, col);
        reveal_ = false;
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
        auto display = text_.substr(start, end - start);
        for (auto& ch : display)
            if (ch < 32)
                ch = u' ';
        q.text(tx, ty, 0xffdddddd, esp_console_font_flag, body_.width - 8, display);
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
    q.text(x + pad, bottom + 4, accent, 0, std::max(1, buttons_[0].x - x - pad - 4), status_);
}
}
