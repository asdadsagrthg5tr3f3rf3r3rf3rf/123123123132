#pragma once
#include <cstdint>

namespace skeet::lagcomp {
enum class HistorySelectionReject : std::uint8_t {
    none = 0,
    no_source,
    source_outside_window,
    alternative_failed,
    extrapolation_failed,
    pose_scope_invalid,
    movement_flag_missing,
    prepared_tick_mismatch,
    prepared_outside_window,
    scan_policy_rejected
};

struct HistorySelectionAudit {
    bool attempted = false;
    bool adaptive = true;
    bool window_valid = false;
    bool source_found = false;
    bool accepted = false;
    std::int32_t requested_tick = -1;
    std::int32_t source_tick = -1;
    std::int32_t newest_tick = -1;
    std::int32_t prepared_tick = -1;
    std::int32_t arrival_tick = -1;
    std::int32_t window_first = -1;
    std::int32_t window_last = -1;
    std::int32_t window_corrected = -1;
    std::int32_t rewind_limit_ticks = -1;
    std::int32_t minimum_bt_ticks = -2;
    std::int32_t maximum_bt_ticks = -1;
    std::int32_t ping_spike_rewind_ticks = 0;
    std::int32_t lerp_ticks = -1;
    std::int32_t maximum_unlag_ms = -1;
    std::int32_t tick_d4 = -1;
    std::int32_t tick_18c = 0;
    std::int32_t command_cap = -1;
    float interval = 0.0f;
    float view_lerp_seconds = 0.0f;
    float interpolation_seconds = 0.0f;
    float correction_seconds = 0.0f;
    HistorySelectionReject rejection = HistorySelectionReject::none;
};

// Shot-correlated, read-only snapshot. Counts describe the contiguous history
// segment seen by acquisition; they do not imply that every record was scanned.
struct BacktrackRangeAudit {
    bool captured = false;
    bool selection_attempted = false;
    bool selection_succeeded = false;
    bool scan_submitted = false;
    bool lag_compensation_enabled = false;
    bool used_fallback_record = false;
    std::int32_t command_number = -1;
    std::int32_t command_tick = -1;
    std::int32_t requested_tick = -1;
    std::int32_t source_tick = -1;
    std::int32_t prepared_tick = -1;
    std::int32_t history_count = 0;
    std::int32_t history_newest_tick = -1;
    std::int32_t history_oldest_tick = -1;
    // -1 means the exact candidate window is not represented by the shared adaptive window.
    std::int32_t records_in_window = -1;
    std::int32_t oldest_record_in_window = -1;
    std::int32_t newest_record_in_window = -1;
    std::int32_t candidate_count = 0;
    std::int32_t candidate_newest_tick = -1;
    std::int32_t candidate_oldest_tick = -1;
    HistorySelectionAudit selection{};
    int scanned = 0;
    int skipped = 0;
    int rejected = 0;
    int predicted_ticks = 0;
    bool hit_first = false;
    bool corrected_pose = false;
    bool resolver_advanced = false;
    bool damage_override = false;
    std::int32_t minimum_damage = 0;
};

inline const char* history_selection_reject_name(HistorySelectionReject value) noexcept {
    switch (value) {
    case HistorySelectionReject::none: return "none";
    case HistorySelectionReject::no_source: return "no_source";
    case HistorySelectionReject::source_outside_window: return "source_outside_window";
    case HistorySelectionReject::alternative_failed: return "alternative_failed";
    case HistorySelectionReject::extrapolation_failed: return "extrapolation_failed";
    case HistorySelectionReject::pose_scope_invalid: return "pose_scope_invalid";
    case HistorySelectionReject::movement_flag_missing: return "movement_flag_missing";
    case HistorySelectionReject::prepared_tick_mismatch: return "prepared_tick_mismatch";
    case HistorySelectionReject::prepared_outside_window: return "prepared_outside_window";
    case HistorySelectionReject::scan_policy_rejected: return "scan_policy_rejected";
    }
    return "unknown";
}
} // namespace skeet::lagcomp
