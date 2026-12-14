#include "skeet/render/backend_container.hpp"
#include <stdexcept>

namespace skeet::ui {
namespace {
std::atomic_flag publication_lock = ATOMIC_FLAG_INIT; // 43475BC0, 433B32F6/433CCB51
struct PublicationGuard {
    PublicationGuard() {
        while (publication_lock.test_and_set(std::memory_order_acquire)) {
        }
    }
    ~PublicationGuard() {
        publication_lock.clear(std::memory_order_release);
    }
};
struct FontExclusiveGuard {
    explicit FontExclusiveGuard(SRWLOCK& value) : lock(&value) {
        AcquireSRWLockExclusive(lock);
    }
    ~FontExclusiveGuard() {
        ReleaseSRWLockExclusive(lock);
    }
    SRWLOCK* lock;
};
// Reuse the existing Segoe UI Symbol font for glyphs absent from a text face.
// The links point to an existing root so its glyph atlas is uploaded normally.
void link_symbol_fallback(FontSet& set) noexcept {
    constexpr std::size_t symbol = 3;
    for (std::size_t i = 0; i < set.size(); ++i)
        set[i].next = i == symbol ? nullptr : &set[symbol];
}
std::int32_t font_height(std::int32_t height, float scale) {
    const auto value = float(height) * scale + 0.5f;
    if (!(value >= -2147483648.0f && value < 2147483648.0f))
        return INT32_MIN;
    return static_cast<std::int32_t>(value);
}
}
RendererContainer::RendererContainer(IDirect3DDevice9* device)
    : backend_(std::make_unique<RendererBackend>(device)) {
    backend_->fonts = &fonts;
    for (auto& frame : frames_) {
        frame.queue.fonts = &fonts;
        frame.queue.renderer_ = this;
    }
}
RendererContainer::~RendererContainer() {
    destroy();
}
void RendererContainer::configure_fonts(std::span<const FontDefinition, 7> definitions) {
    FontExclusiveGuard lock(font_lock_);
    for (std::size_t i = 0; i < native_font_count; ++i)
        font_definitions[i] = definitions[i];
    // Dedicated ESP faces: never replace the menu's native font roots.
    font_definitions[7] = {u"Lucida Console", 9, 2 | FontRuntime::emoji_fallback};
    font_definitions[8] = {u"Verdana", 8, 3 | FontRuntime::emoji_fallback};
    font_definitions[9] = {u"Verdana", 8, 2 | FontRuntime::emoji_fallback};
    font_definitions[10] = {u"Small Fonts", 6, 4 | FontRuntime::emoji_fallback};
    font_definitions[11] = {u"Segoe UI Semibold", 13, 2};
    for (std::size_t i = 0; i < renderer_font_count; ++i) {
        const auto& definition = font_definitions[i];
        auto runtime = std::make_unique<FontRuntime>(definition.face, definition.height,
                                                     definition.flags);
        if (!runtime->valid())
            throw std::runtime_error("Native font creation failed");
        default_fonts[i] = std::move(runtime);
        fonts.default_fonts[i].cache = &default_fonts[i]->cache();
    }
    link_symbol_fallback(fonts.default_fonts);
    fonts_configured_ = true;
}
void RendererContainer::set_font_scale(float scale) noexcept {
    requested_scale_.store(scale, std::memory_order_relaxed);
} // 433EA298
float RendererContainer::requested_font_scale() const noexcept {
    return requested_scale_.load(std::memory_order_relaxed);
}
void RendererContainer::refresh_fonts() { // 433C95EA..433C96CB
    const auto requested = requested_font_scale();
    if (fonts.scale == requested)
        return;
    if (requested != 1.0f) {
        if (!fonts_configured_)
            throw std::logic_error("Seven native font definitions are required");
        FontExclusiveGuard lock(font_lock_);
        for (std::size_t i = 0; i < renderer_font_count; ++i) {
            const auto& definition = font_definitions[i];
            auto runtime = std::make_unique<FontRuntime>(
                definition.face, font_height(definition.height, requested), definition.flags);
            if (!runtime->valid())
                throw std::runtime_error("Native scaled font creation failed");
            scaled_fonts[i] = std::move(runtime);
            auto& link = fonts.scaled_fonts[i];
            link.cache = &scaled_fonts[i]->cache();
            for (auto& gpu : backend_->font_textures_)
                if (gpu.link == &link && gpu.texture) {
                    gpu.texture->Release();
                    gpu.texture = nullptr;
                }
        }
        link_symbol_fallback(fonts.scaled_fonts);
    }
    fonts.scale = requested;
}
RenderQueue* RendererContainer::begin() {
    active_ = nullptr;
    for (auto& frame : frames_) {
        std::uint32_t expected = 0;
        if (frame.state.compare_exchange_strong(expected, 1, std::memory_order_acq_rel)) {
            frame.queue.renderer_ = this;
            frame.queue.commands.clear();
            frame.queue.desaturate = false;
            frame.queue.esp_font_style = -1;
            frame.queue.bounds_reset = false;
            frame.queue.depth = 0.5f;
            active_ = &frame;
            AcquireSRWLockShared(&font_lock_);
            return &frame.queue;
        }
    }
    return nullptr;
}
void RendererContainer::publish() {
    if (!active_)
        return;
    ReleaseSRWLockShared(&font_lock_);
    auto* frame = active_;
    active_ = nullptr;
    auto next = std::make_shared<PublishedFrame>(*frame);
    frame->state.exchange(2, std::memory_order_acq_rel);
    {
        PublicationGuard lock;
        published_.swap(next);
    }
}
bool RendererContainer::has_draw_commands() const noexcept {
    PublicationGuard lock;
    return published_ && backend_ && !published_->frame->queue.commands.empty();
}
bool RendererContainer::draw() {
    std::shared_ptr<PublishedFrame> frame;
    {
        PublicationGuard lock;
        frame = published_;
    }
    if (!frame || !backend_ || frame->frame->queue.commands.empty())
        return false;
    refresh_fonts();
    return backend_->render(frame->frame->queue);
}
void RendererContainer::release_context() { // 433F529D / 4340AF6A
    if (!backend_)
        return;
    backend_->wait_for_render();
    backend_->release_device_objects();
    for (std::size_t i = renderer_font_count; i != 0; --i)
        scaled_fonts[i - 1].reset();
    for (std::size_t i = renderer_font_count; i != 0; --i)
        default_fonts[i - 1].reset();
    backend_.reset();
    for (std::size_t i = renderer_font_count; i != 0; --i)
        std::u16string().swap(font_definitions[i - 1].face);
}
void RendererContainer::destroy() {
    // Native publication guard is released first, then queue storage in the
    // order +4C,+38,+24,+10. Context cleanup follows those four vector frees.
    published_.reset();
    for (std::size_t i = frames_.size(); i != 0; --i)
        std::vector<std::byte>().swap(frames_[i - 1].queue.commands);
    release_context();
    for (auto& frame : frames_)
        frame.queue.renderer_ = nullptr;
    active_ = nullptr;
}
} // namespace skeet::ui
