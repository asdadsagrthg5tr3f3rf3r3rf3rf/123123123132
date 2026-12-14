#pragma once
#include "history.hpp"
#include "update_timing.hpp"
#include <cmath>
#include <cstdint>
#include <limits>

namespace skeet::lagcomp {
enum class HistoryObservation { rejected, duplicate, advanced, new_segment, visual_rollback };

// Portable sidecar: never changes the native LagRecord or player-cache ABI.
// A segment cannot span an entity serial change, clock reset or teleport.
struct HistoryContinuity {
    std::uintptr_t entity = 0;
    std::uint32_t handle = UINT32_MAX;
    std::uint64_t generation = 0;
    std::int32_t receive_tick = 0, simulation_tick = 0;
    float interval = 0;
    Vector origin{};
    bool active = false;
    bool replaying = false;

    bool matches(const HistoryContinuity& live) const noexcept {
        return active && live.active && entity == live.entity && handle == live.handle &&
               generation == live.generation && interval == live.interval;
    }

    void invalidate() noexcept {
        if (active)
            ++generation;
        active = false;
        replaying = false;
        entity = 0;
        handle = UINT32_MAX;
    }

    HistoryObservation observe(std::uintptr_t address, std::uint32_t serial_handle,
                               std::int32_t received, std::int32_t simulated, float step,
                               const Vector& position, const char** segment_reason = nullptr) noexcept {
        if (segment_reason) *segment_reason = nullptr;
        if (!address || serial_handle == UINT32_MAX || !std::isfinite(step) || step <= 0 ||
            received == std::numeric_limits<std::int32_t>::min() ||
            simulated == std::numeric_limits<std::int32_t>::min())
            return HistoryObservation::rejected;
        for (float axis : position)
            if (!std::isfinite(axis))
                return HistoryObservation::rejected;
        const char* boundary = nullptr;
        if (!active) boundary = "activation";
        else if (entity != address) boundary = "entity_changed";
        else if (handle != serial_handle) boundary = "handle_changed";
        else if (received < receive_tick) boundary = "receive_tick_rollback";
        else if (interval != step) boundary = "interval_changed";
        if (!boundary) {
            if (simulated < simulation_tick || (replaying && simulated == simulation_tick)) {
                replaying = true;
                return HistoryObservation::visual_rollback;
            }
            if (simulated == simulation_tick) {
                receive_tick = received;
                return HistoryObservation::duplicate;
            }
            double squared = 0;
            for (unsigned axis = 0; axis < 3; ++axis) {
                const double delta = double(position[axis]) - origin[axis];
                squared += delta * delta;
            }
            if (squared > 4096.0) boundary = "origin_jump";
            else if ((std::int64_t(simulated) - simulation_tick) * double(step) > 1.0)
                boundary = "simulation_gap";
        }
        if (boundary) {
            if (segment_reason) *segment_reason = boundary;
            ++generation;
        }
        entity = address;
        handle = serial_handle;
        receive_tick = received;
        simulation_tick = simulated;
        interval = step;
        origin = position;
        active = true;
        replaying = false;
        return boundary ? HistoryObservation::new_segment : HistoryObservation::advanced;
    }
    HistoryObservation observe_frame(std::uintptr_t address, std::uint32_t serial_handle,
                                     std::int32_t received, SimulationTickSpan& ticks, float step,
                                     const Vector& position, const char** segment_reason = nullptr) noexcept {
        const auto previous = simulation_tick;
        const bool recovering = replaying;
        const auto result = observe(address, serial_handle, received, ticks.last, step, position, segment_reason);
        if (result == HistoryObservation::duplicate || result == HistoryObservation::visual_rollback) {
            ticks.first = ticks.last;
            ticks.count = 0;
        } else if (recovering && result == HistoryObservation::advanced && ticks.first < previous) {
            ticks.first = previous;
            ticks.count = ticks.last - previous;
        }
        return result;
    }
};
// Walk a contiguous history segment once, even when selecting several ticks.
struct HistoryCursor {
    Vector previous;
    std::int64_t previous_tick;
    float interval;

    explicit HistoryCursor(const HistoryContinuity& live) noexcept
        : previous(live.origin), previous_tick(std::int64_t(live.simulation_tick) + 1),
          interval(live.interval) {}
    bool advance(const LagRecordHeader& record) noexcept {
        double squared = 0;
        for (unsigned axis = 0; axis < 3; ++axis) {
            const double delta = double(record.origin[axis]) - previous[axis];
            squared += delta * delta;
        }
        if (!std::isfinite(squared) || squared > 4096.0 || !(record.flags & 4U) ||
            record.simulation_tick >= previous_tick ||
            (previous_tick - record.simulation_tick) * double(interval) > 1.0)
            return false;
        previous = record.origin;
        previous_tick = record.simulation_tick;
        return true;
    }
};

inline bool history_source_is_current(const LagRecordRing& history, const HistoryContinuity& live,
                                      std::int32_t source_tick, std::int32_t receive_tick) noexcept {
    if (!live.active || !std::isfinite(live.interval) || live.interval <= 0 ||
        history.count > history.records.size())
        return false;
    HistoryCursor cursor(live);
    for (std::uint32_t age = 0; age < history.count; ++age) {
        const auto* entry = history.find(age);
        if (!entry)
            return false;
        const auto& record = entry->header;
        if (!cursor.advance(record)) return false;
        if (record.simulation_tick == source_tick && record.receive_tick == receive_tick)
            return true;
    }
    return false;
}

}
