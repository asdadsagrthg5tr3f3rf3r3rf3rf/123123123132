#pragma once
#include <bit>
#include <span>
#include <cstdint>

namespace skeet::rage {
// Count point rejections separately from rejected records and commands.
struct PointFailures {
    unsigned record = 0, path = 0, final_check = 0;
    void add(const PointFailures& other) noexcept {
        record += other.record;
        path += other.path;
        final_check += other.final_check;
    }
    bool any() const noexcept { return record || path || final_check; }
};

// Each bit is an age relative to this command's ring head. Never persist across commands.
struct RecordPlan {
    std::uint32_t remaining = 0, transitions = 0;
    int first_tick = -1, last_tick = -1, newest = -1, oldest = -1;
    unsigned in_window = 0, visited = 0;

    // Caller checks remaining. Prefer the two freshest samples, then changes in pose.
    unsigned take() noexcept {
        const auto changed = transitions & remaining;
        const auto age = unsigned(std::countr_zero(visited >= 2 && changed ? changed : remaining));
        remaining &= ~(1U << age);
        ++visited;
        return age;
    }
};

// Each round visits every target once. A failed final check resumes at the
// next unvisited age. Only after all real samples fail do we try a forecast.
template<class Search, class Scan>
bool next_record_wave(std::span<Search> searches, Scan scan) {
    for (unsigned pass = 0; pass <= 32; ++pass) {
        bool hit = false, any = false;
        for (auto& search : searches) {
            if (!search.plan.remaining) continue;
            any = true;
            if (scan(search, false)) hit = true;
        }
        if (hit) return true;
        if (!any) break;
    }
    bool hit = false;
    for (auto& search : searches)
        if (search.predict && scan(search, true)) hit = true;
    return hit;
}
}
