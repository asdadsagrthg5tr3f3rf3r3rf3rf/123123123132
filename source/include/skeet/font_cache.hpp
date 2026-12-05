#pragma once
#include <array>
#include <cstdint>
#include <string_view>

namespace skeet::ui {
class FontRuntime;
struct GlyphMetrics {
    std::int32_t advance_first = 0;
    std::int32_t advance_second = 0;
};
struct GlyphCache {
    void* context;
    bool (*prepare)(void*, char32_t);
    std::int32_t (*height)(void*) = nullptr;
    bool (*metrics)(void*, char32_t, GlyphMetrics&) = nullptr;
    std::int32_t (*internal_leading)(void*) = nullptr;
    std::int32_t (*ascent)(void*) = nullptr;
    FontRuntime* runtime = nullptr;
};
struct FontLink {
    GlyphCache* cache = nullptr;
    FontLink* next = nullptr;
};
inline constexpr std::size_t native_font_count = 7;
inline constexpr std::size_t renderer_font_count = 12;
inline constexpr std::uint32_t esp_console_font_flag = 0x200u;
inline constexpr std::uint32_t esp_bold_font_flag = 0x400u;
inline constexpr std::uint32_t esp_default_font_flag = 0x800u;
inline constexpr std::uint32_t grenade_badge_font_flag = 0x1000u;
inline constexpr std::uint32_t esp_text_font_mask =
    esp_console_font_flag | esp_bold_font_flag | esp_default_font_flag;
// Consume one scalar, never feed a UTF-16 surrogate half to a font.
constexpr char32_t next_text_scalar(std::u16string_view text, std::size_t& i) noexcept {
    const auto first = static_cast<char32_t>(text[i]);
    if (first >= 0xd800 && first <= 0xdbff && i + 1 < text.size()) {
        const auto second = static_cast<char32_t>(text[i + 1]);
        if (second >= 0xdc00 && second <= 0xdfff) {
            ++i;
            return 0x10000 + ((first - 0xd800) << 10) + second - 0xdc00;
        }
    }
    return first >= 0xd800 && first <= 0xdfff ? 0xfffd : first;
}
constexpr bool skip_esp_text_scalar(char32_t c, std::uint32_t flags) noexcept {
    return (flags & esp_text_font_mask) && (c == 0xfe0e || c == 0xfe0f || c == 0x200d);
}
constexpr std::size_t text_font_index(std::uint32_t flags) noexcept {
    return (flags & grenade_badge_font_flag) ? 11 : (flags & esp_console_font_flag) ? 7 : (flags & esp_bold_font_flag) ? 8
         : (flags & esp_default_font_flag) ? ((flags & 4) ? 10 : 9)
         : (flags & 2) ? 2 : (flags & 1) ? 1 : (flags & 4) ? 4 : 0;
}
using FontSet = std::array<FontLink, renderer_font_count>;
struct FontBackend {
    float scale = 1.0f;
    FontSet default_fonts;
    FontSet scaled_fonts;
};
FontSet& select_fonts(FontBackend& backend, std::uint32_t flags) noexcept;
void prepare_glyphs(FontBackend* backend, std::u16string_view text, std::uint32_t flags);
} // namespace skeet::ui
