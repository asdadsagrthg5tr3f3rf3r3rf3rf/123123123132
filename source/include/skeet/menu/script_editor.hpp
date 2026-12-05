#pragma once
#include "skeet/core.hpp"
#include <atomic>
#include <mutex>
#include <string>
#include <vector>

namespace skeet::ui {
class MenuWindow;
struct WindowMessage;
struct RenderQueue;

class ScriptEditor {
public:
    bool active() const {
        return active_.load();
    }
    void open(const std::u16string& path);
    bool input(MenuWindow&, WindowMessage&);
    void draw(MenuWindow&, RenderQueue&, std::uint32_t accent);

private:
    void index_lines();
    std::size_t row(std::size_t offset) const;
    std::size_t end_of_line(std::size_t line) const;
    void move(std::size_t to, bool extend);
    void replace(std::u16string_view value);
    void find_next();
    void close();
    bool save();
    std::atomic<bool> active_{false};
    std::mutex mutex_;
    std::u16string path_, text_, query_, status_, newline_;
    std::string original_;
    std::vector<std::size_t> lines_;
    std::size_t caret_ = 0, anchor_ = 0, first_ = 0, column_ = 0;
    int rows_ = 1, columns_ = 1, cell_ = 7, height_ = 16;
    Rectangle panel_{}, body_{}, search_{}, buttons_[3]{};
    bool dirty_ = false, writable_ = false, finding_ = false, confirming_ = false;
    bool bom_ = false, selecting_ = false, reveal_ = true;
};
}
