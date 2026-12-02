#include "skeet/rage/acquisition.hpp"
#include "skeet/rage/pending_shot_publication.hpp"
#include "skeet/events/engine_event.hpp"
#include "skeet/events/event_name_storage.hpp"
#include <cassert>
#include <cstdio>
#include <bit>
#include <cstdlib>
#include <cstring>
using namespace skeet;
void* allocate(void*, std::uint32_t, std::size_t n) { return std::calloc(1, n + 32768); }
unsigned char release(void*, std::uint32_t, void* p) { std::free(p); return 1; }
struct Target {
    void** table;
    std::uint32_t handle, life;
    std::int16_t model;
    std::uint32_t hitbox_set;
};
ShotFeedbackState* feedback_state;
namespace skeet::rage {
ShotFeedbackState* feedback_owner_state(FeedbackOwner* owner) noexcept { return owner ? feedback_state : nullptr; }
}
namespace skeet::events {
std::int32_t EngineEventPlayers::player_for_user_id(std::uint32_t) { return 0; }
std::int32_t EngineEventPlayers::local_player_index() { return 1; }
bool EngineEventPlayers::player_info(std::int32_t, std::array<std::byte, 0x158>&) { return false; }
std::array<char, 128> player_log_name(std::int32_t index, HitLogPlayerInfo&) {
    std::array<char, 128> name{};
    std::snprintf(name.data(), name.size(), "player%d", index);
    return name;
}
}
Target* live_target;
const std::uint32_t* handle(void* object) { return &static_cast<Target*>(object)->handle; }
void* entity(void*, std::uint32_t) { return live_target; }
int main() {
    rage::AcquisitionEvaluation source, frozen;
    source.native = {};
    source.record.header.flags = 4;
    source.requested_tick = 125;
    source.record.header.simulation_tick = 125;
    source.record.matrices[0].rows[0][0] = 7;
    source.record.alternatives[1].matrices[2].rows[1][1] = 9;
    source.target_handle = 123;
    rage::TargetCandidate candidate{};
    candidate.entity_index = 2;
    candidate.health = 90;
    candidate.primary.position = {1, 2, 3};
    candidate.primary.damage = 70;
    candidate.alternate_first.position = {4, 5, 6};
    candidate.alternate_first.damage = 80;
    candidate.primary = candidate.alternate_first;
    rage::synchronize_evaluation_state(candidate, source);
    rage::copy_acquisition_evaluation(frozen, source);
    assert(&frozen.record == &frozen.native.record && &frozen.record != &source.record);
    candidate.primary.position = {99, 99, 99};
    source.record.matrices[0].rows[0][0] = -1;
    source.record.alternatives[1].matrices[2].rows[1][1] = -1;
    source.requested_tick = 999;
    rage::synchronize_evaluation_state(candidate, source);
    assert(std::bit_cast<float>(frozen.native.words[3]) == 4);
    assert(std::bit_cast<float>(frozen.native.words[5]) == 6);
    assert(frozen.native.words[10] == 80 && frozen.native.words[45] == 125);
    assert(frozen.record.matrices[0].rows[0][0] == 7);
    assert(frozen.record.alternatives[1].matrices[2].rows[1][1] == 9);

    void* target_table[3]{};
    target_table[2] = reinterpret_cast<void*>(&handle);
    Target first{target_table, 123, 8, 4, 2};
    Target second{target_table, 456, 13, 9, 1};
    void* list_table[4]{};
    list_table[3] = reinterpret_cast<void*>(&entity);
    struct { void** table; } list{list_table};
    std::array<std::byte, 64> convar{};
    const void* parent = convar.data();
    std::memcpy(convar.data() + 0x1C, &parent, sizeof parent);
    const auto encoded = std::uint32_t(reinterpret_cast<std::uintptr_t>(parent));
    std::memcpy(convar.data() + 0x30, &encoded, sizeof encoded);
    engine::JobMemory memory{allocate, release, reinterpret_cast<void*>(1), nullptr};
    client::PlayerStateCache players(memory);
    float time = 2, interval = 1.f / 64;
    std::uint8_t enabled = 0;
    rage::FeedbackOwner* active = nullptr;
    resolver_runtime::AttemptEngine attempts{};
    rage::PendingShotPublicationBindings bindings{
        active, enabled, players, nullptr, &list, nullptr, convar.data(),
        {offsetof(Target, life), offsetof(Target, model), offsetof(Target, hitbox_set)},
        &time, &time, &interval, nullptr, attempts};
    live_target = &first;
    auto& history = players.get(2)->history_continuity;
    history.observe(reinterpret_cast<std::uintptr_t>(&first), first.handle, 128, 125, interval, {});
    frozen.selected_history = history;
    ShotFeedbackRecord pending{};
    pending.words[7] = 99;
    pending.words[8] = 6;
    pending.words[1] = 500;
    pending.words[5] = 42;
    const RageVector origin{10, 20, 30};
    assert(rage::shot_capture_target(pending, frozen.native, origin, 0, bindings, &frozen.selected_history));
    assert(pending.words[1] == 500 && pending.words[5] == 42);
    assert(pending.words[7] == 99 && pending.words[8] == 6);
    assert(pending.words[12] == 4 && pending.words[13] == 2);
    assert(std::bit_cast<float>(pending.words[11]) == 30);
    assert(std::memcmp(&pending.state, &frozen.native, sizeof frozen.native) == 0);
    const auto saved = pending;
    first.handle = 124;
    assert(!rage::shot_capture_target(pending, frozen.native, origin, 1, bindings, &frozen.selected_history));
    assert(std::memcmp(&pending, &saved, sizeof saved) == 0);
    first.handle = 123;
    history.invalidate();
    assert(!rage::shot_capture_target(pending, frozen.native, origin, 1, bindings, &frozen.selected_history));
    live_target = nullptr;
    assert(!rage::shot_capture_target(pending, frozen.native, origin, 1, bindings));
    live_target = &second;
    frozen.native.words[1] = 3;
    frozen.native.words[3] = std::bit_cast<std::uint32_t>(77.f);
    frozen.record.header.simulation_tick = 126;
    frozen.record.matrices[0].rows[0][0] = 12;
    auto& next_history = players.get(3)->history_continuity;
    next_history.observe(reinterpret_cast<std::uintptr_t>(&second), second.handle, 128, 126, interval, {});
    const RageVector moved{11, 22, 33};
    assert(rage::shot_capture_target(pending, frozen.native, moved, 1, bindings, &next_history));
    assert(pending.words[1] == 500 && pending.words[5] == 42);
    assert(pending.words[7] == 99 && pending.words[8] == 6);
    assert(pending.state.words[1] == 3 && pending.state.record.header.simulation_tick == 126);
    assert(pending.state.record.matrices[0].rows[0][0] == 12);
    assert(std::bit_cast<float>(pending.state.words[3]) == 77);
    assert(std::bit_cast<float>(pending.words[11]) == 33);

    rage::ResolverFeedbackGuard guard;
    const auto key = rage::ResolverFeedbackGuard::key(500, 42);
    rage::ResolverShotIdentity before{2, 123, 1, 125, 1, 0};
    rage::ResolverShotIdentity after{3, 456, 2, 126, 2, 1};
    guard.capture(key, before);
    assert(guard.replace(key, after));
    assert(!guard.matches(key, before) && guard.matches(key, after));
    assert(guard.consume(key, after));
    assert(!guard.replace(key, before));
    assert(!guard.matches(key, before));
    events::StandaloneEventNameStorage names;
    script::Bridge bridge(names.storage());
    ShotFeedbackState feedback(bridge);
    feedback_state = &feedback;
    active = reinterpret_cast<rage::FeedbackOwner*>(1);
    enabled = 1;
    feedback.pending.push_back(saved);
    auto unrelated = saved;
    unrelated.words[1] = 501;
    unrelated.words[5] = 43;
    feedback.pending.push_back(unrelated);
    rage::ShotLogSnapshot old_log;
    old_log.command = 500;
    old_log.id = 42;
    old_log.target = 2;
    old_log.pose_tick = 125;
    feedback.shot_log.add(old_log);
    feedback.resolver_feedback.capture(key, before);
    client::CommandFrame frame{};
    frame.command_number_ac = 500;
    frame.origin_dc = moved;
    client::Command command{};
    command.number = 500;
    command.tick = 127;
    frozen.target_handle = second.handle;
    frozen.selected_history = next_history;
    frozen.requested_tick = 126;
    frozen.native.words[45] = 126;
    assert(rage::refresh_pending_shot_selection(frame, command, frozen, bindings));
    const auto& updated = feedback.pending.front();
    assert(updated.words[1] == 500 && updated.words[5] == 42 && updated.words[7] == 99);
    assert(std::memcmp(&updated.state, &frozen.native, sizeof frozen.native) == 0);
    assert(std::bit_cast<float>(updated.words[11]) == moved[2]);
    assert(std::memcmp(&feedback.pending.back(), &unrelated, sizeof unrelated) == 0);
    const auto* log = feedback.shot_log.find(500, 42);
    assert(log && log->target == 3 && log->pose_tick == 126 && log->requested_tick == 126);
    assert(log->sent_tick == 127 && log->aim_point[0] == 77 && log->shot_origin == moved);
    assert(log->name == "player3");
    const rage::ResolverShotIdentity revised{3, 456, next_history.generation, 126, 0, 0};
    assert(feedback.resolver_feedback.matches(key, revised));
    const auto updated_copy = updated;
    command.number = 501;
    assert(!rage::refresh_pending_shot_selection(frame, command, frozen, bindings));
    command.number = 500;
    feedback.pending.push_back(updated_copy);
    assert(!rage::refresh_pending_shot_selection(frame, command, frozen, bindings));
    feedback.pending.pop_back();
    assert(feedback.resolver_feedback.consume(key, revised));
    assert(!rage::refresh_pending_shot_selection(frame, command, frozen, bindings));
    assert(std::memcmp(&feedback.pending.front(), &updated_copy, sizeof updated_copy) == 0);

}
