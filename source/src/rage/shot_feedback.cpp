#include "skeet/rage/shot_log_extrapolation.hpp"
#include "skeet/rage/shot_log_animation.hpp"
#include "skeet/rage/shot_feedback.hpp"
#include "skeet/rage/feedback_entity_owner.hpp"
#include "skeet/misc/logs.hpp"
#include "skeet/resolver_runtime/attempts.hpp"
#include "skeet/resolver_runtime/build_validation.hpp"
#include "skeet/resolver_runtime/variant_index.hpp"
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <string_view>
#include <xmmintrin.h>

namespace skeet {
template <class Values>
bool shot_record_expired_body(const ShotRecordView&, const client::PlayerState&,
                              ShotFeedbackRuntime&, Values&);
namespace {
struct SnapshotFeedbackValues {
    const ShotFeedbackRuntime& runtime;
    bool enabled(const ShotFeedbackState& state) const noexcept {
        return state.events.enabled;
    }
    float now() const noexcept {
        return runtime.now;
    }
    float interval() const noexcept {
        return runtime.interval;
    }
    float receive_interval() const noexcept {
        return runtime.receive_interval;
    }
    float lerp() const noexcept {
        return maximum_number(runtime.interpolation,
                              runtime.interpolation_ratio / runtime.update_rate);
    }
    float correction_minimum() const noexcept {
        return runtime.correction_minimum;
    }
    float correction_extra() const noexcept {
        return runtime.correction_extra;
    }
    std::int32_t maximum_unlag_milliseconds() const noexcept {
        return runtime.maximum_unlag_milliseconds;
    }
    bool ray_tests_disabled() const noexcept {
        return runtime.ray_tests_disabled;
    }
    bool reworked() const noexcept {
        return runtime.resolver_rework && *runtime.resolver_rework;
    }
};
static_assert(offsetof(client::NativePlayerStateLayout, resolver_slots) == 0x10);
static_assert(offsetof(players::Record, adjustments) +
                  offsetof(players::Adjustments, correction_active) ==
              0xa);
float real(std::uint32_t value) noexcept {
    return std::bit_cast<float>(value);
}
std::int32_t integer(std::uint32_t value) noexcept {
    return std::bit_cast<std::int32_t>(value);
}
std::uint32_t bits(float value) noexcept {
    return std::bit_cast<std::uint32_t>(value);
}
RageVector vector_words(const std::uint32_t* words) noexcept {
    return {real(words[0]), real(words[1]), real(words[2])};
}
RageVector difference(const RageVector& a, const RageVector& b) noexcept {
    return {a[0] - b[0], a[1] - b[1], a[2] - b[2]};
}
float length(const RageVector& v) noexcept {
    return std::sqrt((v[0] * v[0] + v[1] * v[1]) + v[2] * v[2]);
}
RageVector normalized(const RageVector& delta) noexcept {
    const float inverse = 1.0f / (length(delta) + std::numeric_limits<float>::epsilon());
    return {inverse * delta[0], inverse * delta[1], inverse * delta[2]};
}
float distance_squared_yxz(const RageVector& v) noexcept {
    return (v[1] * v[1] + v[0] * v[0]) + v[2] * v[2];
}
float distance_squared_zyx(const RageVector& v) noexcept {
    return (v[2] * v[2] + v[1] * v[1]) + v[0] * v[0];
}
template <class T>
T target_field(const client::PlayerState& target, std::ptrdiff_t offset) noexcept {
    T value;
    std::memcpy(&value, reinterpret_cast<const std::byte*>(&target.native) + offset, sizeof value);
    return value;
}
template <class T>
void target_field(client::PlayerState& target, std::ptrdiff_t offset, const T& value) noexcept {
    std::memcpy(reinterpret_cast<std::byte*>(&target.native) + offset, &value, sizeof value);
}
client::PlayerState& target_state(ShotFeedbackRuntime& runtime, std::int32_t index) {
    if (index < 1 || index > 64)
        throw std::out_of_range("Native pending shot requires target index 1..64");
    return *runtime.players.get(std::uint32_t(index));
}
void log_resolver_decision(ShotFeedbackState& state, ShotFeedbackRuntime& runtime,
                           const ShotRecordView& shot, const char* decision, const char* guard,
                           int current_attempt = -1, int health = -1,
                           const rage::ResolverMissEvidence* evidence = nullptr,
                           const char* cause_detail = nullptr) {
    if (!state.shot_log.enabled()) return;
    int index_health = -1;
    if (shot.target() >= 1 && shot.target() <= 64) {
        const auto player = runtime.engine.entity_by_index(shot.target());
        if (player.exists) index_health = player.health;
        const std::string_view gate = guard ? guard : "";
        if (gate == "history_changed" || gate == "no_active_history") {
            const auto key = rage::ResolverFeedbackGuard::key(shot.record.words[1], shot.record.words[5]);
            const auto captured = state.resolver_feedback.captured_generation(key);
            const auto* target = runtime.players.find(std::uint32_t(shot.target()));
            if (captured && target) {
                const auto detail = rage::format_history_reset(
                    *captured, target->history_continuity.generation, target->history_resets.find(*captured));
                runtime.normal_log.console_format("[history_reset] cmd=%u id=%u target=%d %s",
                    shot.record.words[1], shot.record.words[5], shot.target(), detail.c_str());
            }
        }
    }
    const auto& pose = shot.record.state.record.header;
    const auto& events = state.events.feedback;
    const auto count = [&](events::ShotEventKind kind) {
        return int(std::count_if(events.begin(), events.end(), [kind](const auto& event) {
            return event.kind == kind;
        }));
    };
    if (cause_detail && *cause_detail) {
        runtime.normal_log.console_format(
            "[resolver] cmd=%u id=%u target=%d requested_tick=%d sim_tick=%d receive_tick=%d "
            "mode=%u state=%u shot_attempt=%u current_attempt=%d yaw=%.2f pitch=%.2f "
            "record_flags=%x feedback_flags=%x shot_flags=%x queue_fire=%d queue_impact=%d queue_hurt=%d queue_death=%d "
            "decision=%s guard=%s guard_hp=%d index_hp=%d fire_evidence=%d impact=%d intersection=%d ready=%d valid_record=%d clear_path=%d cause=\"%s\"",
            shot.record.words[1], shot.record.words[5], shot.target(), shot.record_tick(),
            pose.simulation_tick, pose.receive_tick, unsigned(pose.resolver_index), unsigned(pose.resolver_state),
            unsigned(pose.resolver_mode), current_attempt, double(pose.animation_yaw), double(pose.eye_pitch),
            pose.flags, shot.flags(), shot.shot_flags(), count(events::ShotEventKind::fire), count(events::ShotEventKind::impact),
            count(events::ShotEventKind::hurt), count(events::ShotEventKind::death), decision, guard, health, index_health,
            evidence ? int(evidence->matched_fire) : -1, evidence ? int(evidence->impact) : -1,
            evidence ? int(evidence->intersection) : -1, evidence ? int(evidence->ready) : -1,
            evidence ? int(evidence->valid_record) : -1, evidence ? int(evidence->clear_path) : -1,
            cause_detail);
        return;
    }
    runtime.normal_log.console_format(
        "[resolver] cmd=%u id=%u target=%d requested_tick=%d sim_tick=%d receive_tick=%d "
        "mode=%u state=%u shot_attempt=%u current_attempt=%d yaw=%.2f pitch=%.2f "
        "record_flags=%x feedback_flags=%x shot_flags=%x queue_fire=%d queue_impact=%d queue_hurt=%d queue_death=%d "
        "decision=%s guard=%s guard_hp=%d index_hp=%d fire_evidence=%d impact=%d intersection=%d ready=%d valid_record=%d clear_path=%d",
        shot.record.words[1], shot.record.words[5], shot.target(), shot.record_tick(),
        pose.simulation_tick, pose.receive_tick, unsigned(pose.resolver_index), unsigned(pose.resolver_state),
        unsigned(pose.resolver_mode), current_attempt, double(pose.animation_yaw), double(pose.eye_pitch),
        pose.flags, shot.flags(), shot.shot_flags(), count(events::ShotEventKind::fire), count(events::ShotEventKind::impact),
        count(events::ShotEventKind::hurt), count(events::ShotEventKind::death), decision, guard, health, index_health,
        evidence ? int(evidence->matched_fire) : -1, evidence ? int(evidence->impact) : -1,
        evidence ? int(evidence->intersection) : -1, evidence ? int(evidence->ready) : -1,
        evidence ? int(evidence->valid_record) : -1, evidence ? int(evidence->clear_path) : -1);
}
void notify_miss(ShotFeedbackState& state, const ShotRecordView& shot, std::uint32_t reason,
                 ShotFeedbackRuntime& runtime, bool ray_known = false, bool correction_evidence = false,
                 const rage::ShotOriginLog& origin_log = {},
                 const rage::MissDiagnostics& miss_diag = {}) {
    auto& book = state.shot_log;
    unsigned log_flags = shot.flags();
    if (book.enabled()) {
        rage::ShotLogSnapshot fallback;
        fallback.valid = true;
        fallback.command = integer(shot.record.words[1]);
        fallback.id = integer(shot.record.words[5]);
        fallback.target = shot.target();
        fallback.name = std::to_string(shot.target());
        fallback.expected_hitgroup = integer(shot.record.state.words[12]);
        fallback.expected_damage = integer(shot.record.state.words[10]);
        fallback.last_known_health = shot.target_health();
        fallback.desync = rage::shot_desync(shot.record.state.record.header.player_history_1ac,
            shot.record.state.record.header.animation_yaw);
        fallback.requested_tick = shot.record_tick();
        fallback.pose_tick = shot.record.state.record.header.simulation_tick;
        fallback.record_known = true;
        const bool unique_fire = book.uniquely_fired(fallback.command, fallback.id,
                                                      rage::ShotLogBook::now());
        if (!unique_fire) log_flags &= ~0x1Eu;
        if (unique_fire)
            fallback.origin_log = origin_log;
        else
            fallback.origin_log.unmatched_packet = origin_log.unmatched_packet;
        fallback.miss_diag = miss_diag;
        if (auto* stored = book.find(fallback.command, fallback.id)) {
            stored->origin_log = fallback.origin_log;
            stored->miss_diag = miss_diag;
            if (correction_evidence) {
                // A buffered shot can refresh the evaluated record after publication.
                stored->requested_tick = fallback.requested_tick;
                stored->pose_tick = fallback.pose_tick;
                stored->record_known = fallback.record_known;
            }
        }
        rage::log_missed_shot(book, runtime.normal_log, std::move(fallback), reason, log_flags,
                              ray_known, correction_evidence);
    }
    const auto event = shot.script_shot();
    script::dispatch_aim_miss(state.scripts, event, reason);
    state.notices.push_back({ShotFeedbackNoticeKind::miss, event, reason, 0, 0, 0});
}
void notify_hit(ShotFeedbackState& state, const ShotRecordView& shot, const events::ShotEvent& hurt) {
    if (auto* logged = state.shot_log.find(integer(shot.record.words[1]), integer(shot.record.words[5])))
        logged->resolved = true;
    const auto event = shot.script_shot();
    const auto target = integer(hurt.payload[0]), group = integer(hurt.payload[1]),
               damage = integer(hurt.payload[2]);
    script::dispatch_aim_hit(state.scripts, event, target, group, damage);
    state.notices.push_back({ShotFeedbackNoticeKind::hit, event, 0, target, group, damage});
}
void erase_shot(ShotFeedbackState& state, std::size_t index) {
    const ShotRecordView shot{state.pending[index]};
    const auto command = integer(shot.record.words[1]), id = integer(shot.record.words[5]);
    if (auto* logged = state.shot_log.find(command, id)) logged->resolved = true;
    state.resolver_feedback.erase(rage::ResolverFeedbackGuard::key(
        shot.record.words[1], shot.record.words[5]));
    for (std::size_t next = index + 1; next < state.pending.size(); ++next)
        lagcomp::assign_evaluation(state.pending[next - 1], state.pending[next]);
    state.pending.pop_back();
}
lagcomp::LagRecord& history_record(client::PlayerState& target, std::uint32_t age) {
    return *target.history.records[(target.history.first + age) & 31U];
}
const lagcomp::LagRecord& history_record(const client::PlayerState& target, std::uint32_t age) {
    return *target.history.records[(target.history.first + age) & 31U];
}
unsigned attempt_slot(std::uint8_t mode, std::uint8_t attempt) noexcept {
    return mode ? unsigned(attempt) % 3U : 0U;
}
std::ptrdiff_t attempt_offset(std::uint8_t mode, std::uint8_t attempt) noexcept {
    return 0x1c + std::uint32_t(mode) * 0x24 + attempt_slot(mode, attempt) * 8;
}
lagcomp::LagPacketTimingSample packet_sample(const client::PlayerState& target,
                                          std::uint32_t index) noexcept {
    return target_field<lagcomp::LagPacketTimingSample>(target, 0x23c + index * 0x20);
}
rage::ResolverShotIdentity feedback_identity(const client::PlayerState& target,
                                             ShotFeedbackRecord& record) {
    return {std::uint32_t(ShotRecordView{record}.target()), target.history_continuity.handle,
        target.history_continuity.generation, record.state.record.header.simulation_tick,
        record.state.record.header.resolver_index, record.state.record.header.resolver_mode};
}
struct ResolverCheck {
    const char* rejection = nullptr;
    int attempt = -1;
    int health = -1;
    const char* history_only = nullptr;
};
ResolverCheck check_resolver_feedback(ShotFeedbackState& state, ShotFeedbackRecord& record,
                                      ShotFeedbackRuntime& runtime, bool consume) {
    const auto index = ShotRecordView{record}.target();
    if (index < 1 || index > 64) return {"invalid_target"};
    auto* target = runtime.players.find(std::uint32_t(index));
    if (!target || !target->history_continuity.active) return {"no_active_history"};
    if (target->resolver_activity.bypass()) return {"resolver_inactive"};
    const auto identity = feedback_identity(*target, record);
    if (target->resolver_activity.active() && !identity.mode) return {"uncorrected_record"};
    if (identity.mode >= std::size(target->native.resolver_slots)) return {"invalid_mode"};
    const int attempt = target->native.resolver_slots[identity.mode].attempt;
    const auto key = rage::ResolverFeedbackGuard::key(record.words[1], record.words[5]);
    if (auto reason = state.resolver_feedback.snapshot_mismatch(key, identity)) return {reason, attempt};
    const auto entity = runtime.engine.entity_by_index(index);
    if (!entity.exists) return {"player_lookup_failed", attempt};
    if (entity.player_handle != identity.handle) return {"player_handle_changed", attempt};
    if (entity.hidden) return {"hidden", attempt};
    const int hp = entity.health;
    if (hp <= 0) return {"player_health_nonpositive", attempt, hp};
    const char* history_only = nullptr;
    if (state.resolver_feedback.superseded(key, identity)) history_only = "superseded";
    else if (identity.mode == 0 && target->native.resolver_index != identity.mode) history_only = "active_mode_changed";
    else if (attempt != identity.attempt) history_only = "active_attempt_changed";
    if (consume && !state.resolver_feedback.account(key, identity)) return {"consume_failed", attempt, hp};
    return {nullptr, attempt, hp, history_only};
}
void account_pose_result(client::PlayerState& target, const lagcomp::LagRecordHeader& pose, bool hit,
                         float interval) {
    auto& confidence = target.attempt_confidence;
    const auto motion = confidence.motion_class(pose.velocity[0], pose.velocity[1], pose.player_flags);
    if (!confidence.active || confidence.generation != target.history_continuity.generation)
        confidence.observe(target.history_continuity.generation, pose.simulation_tick, motion, interval);
    if (confidence.generation == target.history_continuity.generation)
        confidence.feedback(pose.resolver_index, resolver_runtime::feedback_slot(pose, pose.resolver_mode), motion, hit);
}
void confirm_target_hit(client::PlayerState& target, ShotFeedbackRecord& record) {
    for (std::uint32_t i = 0; i < target.history.count; ++i) {
        auto& current = history_record(target, i);
        if (current.header.simulation_tick <= ShotRecordView{record}.record_tick()) {
            current.header.flags |= 1U;
            break;
        }
    }
    const auto mode = record.state.record.header.resolver_index;
    const auto attempt = record.state.record.header.resolver_mode;
    target_field(target, attempt_offset(mode, attempt), 0.0f);
    target.native.resolver_slots[mode].attempt = attempt;
    target_field(target, 0xa4, std::uint8_t(target_field<std::uint8_t>(target, 0xa4) + 1U));
    target_field(target, 0x1a0, 0.0f);
    target_field(target, 0x108, bits(record.state.record.header.eye_pitch));
}
Matrix3x4 hitbox_rotation(const RageVector& angles, const RageTrigonometry& trig) {
    constexpr float radians = 0.01745329238474369f;
    const float sy = trig.sine(angles[1] * radians), cy = trig.cosine(angles[1] * radians);
    const float sp = trig.sine(angles[0] * radians), cp = trig.cosine(angles[0] * radians);
    const float sr = trig.sine(angles[2] * radians), cr = trig.cosine(angles[2] * radians);
    const float crcy = cr * cy, crsy = cr * sy, srcy = sr * cy, srsy = sr * sy;
    return {{{cp * cy, srcy * sp - crsy, crcy * sp + srsy, 0.0f},
             {cp * sy, srsy * sp + crcy, crsy * sp - srcy, 0.0f},
             {-sp, sr * cp, cr * cp, 0.0f}}};
}
Matrix3x4 compose(const Matrix3x4& matrix, const Matrix3x4& rotation) {
    Matrix3x4 result;
    for (unsigned row = 0; row < 3; ++row)
        for (unsigned column = 0; column < 4; ++column) {
            const auto& m = matrix.rows[row];
            const float value =
                (m[2] * rotation.rows[2][column] + m[1] * rotation.rows[1][column]) +
                m[0] * rotation.rows[0][column];
            result.rows[row][column] = value + (column == 3 ? m[3] : 0.0f);
        }
    return result;
}
void evaluate_saved_alternatives(resolver_runtime::AttemptShot& attempt_shot, const RageRay& ray,
                                 std::span<const RageLocalHitbox> boxes, ShotFeedbackRuntime& runtime) {
    auto& rays = attempt_shot.saved_rays.emplace();
    const auto& record = attempt_shot.record;
    if (boxes.empty() || boxes.size() > record.matrices.size()) return;
    for (std::size_t i = 0; i < boxes.size(); ++i) {
        const auto& box = boxes[i];
        if (box.hitgroup != 1) continue;
        attempt_shot.head_index = int(i);
        for (unsigned axis = 0; axis < 3; ++axis)
            attempt_shot.local_head_center[axis] = (box.minimum[axis] + box.maximum[axis]) * 0.5f;
        if (!(box.radius > 0)) {
            const auto rotation = hitbox_rotation(box.rotation, runtime.trigonometry);
            const auto center = attempt_shot.local_head_center;
            for (unsigned axis = 0; axis < 3; ++axis) {
                const auto& row = rotation.rows[axis];
                attempt_shot.local_head_center[axis] = row[0] * center[0] + row[1] * center[1] + row[2] * center[2];
            }
        }
        break;
    }
    if (attempt_shot.head_index < 0) return;
    for (unsigned attempt = 0; attempt < 3; ++attempt) {
        if (attempt == record.header.resolver_mode % 3u) continue;
        const int index = resolver_runtime::variant_index(record.header, attempt);
        if (index < 0) continue;
        const auto& matrices = record.alternatives[index].matrices;
        bool valid = true, hit = false;
        for (std::size_t i = 0; i < boxes.size(); ++i) {
            const auto& box = boxes[i];
            auto matrix = matrices[i];
            if (!(box.radius > 0.f))
                matrix = compose(matrix, hitbox_rotation(box.rotation, runtime.trigonometry));
            if (!resolver_runtime::valid_hitbox_matrix(matrix)) {
                valid = false;
                break;
            }
            if (hit || (attempt_shot.shot_flags & 0x28u)) continue;
            RageTrace trace{};
            if (runtime.engine.clip_hitbox(ray, box, matrix, trace) < 0) continue;
            if (!trace.start_solid && !(trace.fraction >= 0.f && trace.fraction <= 1.f)) {
                valid = false;
                break;
            }
            hit = true;
        }
        if (!valid) continue;
        rays.valid |= 1u << attempt;
        if (!hit && !(attempt_shot.shot_flags & 0x28u)) rays.missed |= 1u << attempt;
    }
}
struct FirstHitbox {
    const char* status = "unavailable";
    int index = -1;
    int group = -1;
    float distance = -1;
};
FirstHitbox first_record_hitbox(ShotFeedbackRuntime& runtime, const ShotRecordView& shot,
                                std::span<const RageLocalHitbox> boxes, const RageRay& ray) {
    FirstHitbox result;
    const float extent = length(ray.delta);
    if (boxes.empty() || !std::isfinite(extent) || extent <= 0 ||
        !std::all_of(ray.start.begin(), ray.start.end(), [](float v) { return std::isfinite(v); }))
        return result;
    result.status = "none";
    float nearest = std::numeric_limits<float>::infinity();
    const auto& matrices = shot.record.state.record.matrices;
    for (std::size_t i = 0; i < std::min(boxes.size(), matrices.size()); ++i) {
        const auto& box = boxes[i];
        auto matrix = matrices[i];
        if (!(box.radius > 0))
            matrix = compose(matrix, hitbox_rotation(box.rotation, runtime.trigonometry));
        RageTrace trace{};
        if (runtime.engine.clip_hitbox(ray, box, matrix, trace) < 0) continue;
        const float fraction = trace.start_solid ? 0.f : trace.fraction;
        if (!std::isfinite(fraction) || fraction < 0 || fraction > 1) return {};
        if (fraction < nearest) {
            nearest = fraction;
            result = {"hit", int(i), box.hitgroup, fraction * extent};
        } else if (fraction == nearest && result.group != box.hitgroup) {
            result = {"tie", -1, -1, fraction * extent};
        }
    }
    return result;
}
BallisticQuery shot_bullet_query(const ShotFeedbackRecord& record) {
    BallisticQuery query;
    query.allow_penetration = 1;
    query.weapon_id = std::uint16_t(record.words[27]);
    query.weapon_padding = std::uint16_t(record.words[27] >> 16);
    query.penetration = real(record.words[28]);
    query.range = real(record.words[29]);
    query.range_modifier = real(record.words[30]);
    query.armor_ratio = real(record.words[31]);
    query.base_damage = real(record.words[32]);
    query.reserved = record.words[33];
    return query;
}

struct DamagePath {
    const char* status = "unavailable";
    int surfaces = -1;
    float raw_damage = -1;
};

DamagePath replay_damage_path(ShotFeedbackRuntime& runtime, const ShotRecordView& shot,
                              const RageRay& ray, const FirstHitbox& hit) {
    auto query = shot_bullet_query(shot.record);
    if (hit.index < 0 || !(hit.distance > 0 && hit.distance <= query.range) ||
        !(query.base_damage > 0 && std::isfinite(query.base_damage)) ||
        !(query.range_modifier > 0 && query.range_modifier <= 1))
        return {};
    const auto unit = normalized(ray.delta);
    RageVector end;
    for (unsigned i = 0; i < 3; ++i)
        end[i] = ray.start[i] + unit[i] * hit.distance;
    BallisticFilter filter{nullptr, 0, 0x600400bU, 0x600400bU, 1.0f, BallisticFilterKind::reject_players};
    filter.require_confirmed_path = true;
    const auto damage = trace_ballistic_bullet(runtime.ballistics, 0, ray.start, end, filter, query);
    if (damage <= 0 || query.trace.end != end || query.trace.start_solid || query.trace.all_solid)
        return {"blocked", int(query.point_count), -1};
    return {"reached", int(query.point_count), query.damage};
}

void log_hurt_paths(ShotFeedbackState& state, ShotFeedbackRuntime& runtime, const ShotRecordView& shot,
                    const events::ShotEvent& hurt, const RageVector& origin, const RageVector& direction,
                    const events::ShotEvent* last_impact) {
    const auto& record = shot.record;
    const bool group_mismatch = record.state.words[12] != hurt.payload[1];
    if ((!group_mismatch && record.state.words[10] == hurt.payload[2]) || !state.shot_log.enabled())
        return;
    const auto boxes = runtime.engine.hitboxes(shot.model(), shot.hitbox_set());
    const auto saved = shot.origin();
    const RageRay aim_ray{saved, difference(shot.target_point(), saved)};
    const auto aim = first_record_hitbox(runtime, shot, boxes, aim_ray);
    FirstHitbox impact, unshifted;
    RageRay reconstructed{origin, {}};
    double angle = -1;
    if (last_impact) {
        const float range = length(difference(vector_words(last_impact->payload.data()), origin));
        for (unsigned i = 0; i < 3; ++i)
            reconstructed.delta[i] = direction[i] * range;
        impact = first_record_hitbox(runtime, shot, boxes, reconstructed);
        if (group_mismatch) {
            unshifted = first_record_hitbox(runtime, shot, boxes, {saved, reconstructed.delta});
            const double a = length(aim_ray.delta), b = length(reconstructed.delta);
            if (a > 0 && b > 0 && std::isfinite(a) && std::isfinite(b)) {
                double dot = 0;
                for (unsigned i = 0; i < 3; ++i)
                    dot += double(aim_ray.delta[i]) * reconstructed.delta[i];
                angle = std::acos(std::clamp(dot / (a * b), -1.0, 1.0)) * 57.29577951308232;
            }
        }
    }
    if (group_mismatch) {
        const int actual = integer(hurt.payload[1]);
        const char* comparison = "inconclusive";
        if (aim.index >= 0 && impact.index >= 0 && unshifted.index >= 0) {
            if (aim.group == actual) comparison = "aim_already_matches";
            else if (impact.group != actual) comparison = "impact_differs_from_hurt";
            else if (unshifted.group == actual) comparison = "direction_sufficient";
            else comparison = "origin_shift_required";
        }
        runtime.normal_log.console_format(
            "[resolver] cmd=%u id=%u event=hitgroup_rays expected=%u actual=%u "
            "aim=%s aim_box=%d aim_group=%d aim_dist=%.2f impact=%s impact_box=%d impact_group=%d impact_dist=%.2f "
            "saved_origin_impact=%s saved_origin_group=%d origin_shift=%.3f angle_deg=%.3f comparison=%s",
            record.words[1], record.words[5], record.state.words[12], hurt.payload[1],
            aim.status, aim.index, aim.group, double(aim.distance), impact.status, impact.index, impact.group,
            double(impact.distance), unshifted.status, unshifted.group,
            last_impact ? double(length(difference(origin, saved))) : -1., angle, comparison);
        return;
    }
    const auto planned = replay_damage_path(runtime, shot, aim_ray, aim);
    const auto observed = replay_damage_path(runtime, shot, reconstructed, impact);
    const auto* snapshot = state.shot_log.find(integer(record.words[1]), integer(record.words[5]));
    const bool same_record = snapshot && snapshot->target == shot.target() &&
        snapshot->pose_tick == record.state.record.header.simulation_tick;
    const int armor = same_record ? snapshot->target_armor : -1;
    const int helmet = same_record ? snapshot->target_helmet : -1;
    const auto per_pellet = [&](const DamagePath& path, const FirstHitbox& hit) {
        if (armor < 0 || helmet < 0 || path.raw_damage < 0 || hit.group < 0) return -1;
        return final_bullet_damage(path.raw_damage, real(record.words[31]), 1,
            std::uint16_t(record.words[27]), hit.group, armor, std::uint8_t(helmet));
    };
    const int aim_damage = per_pellet(planned, aim), impact_damage = per_pellet(observed, impact);
    const char* comparison = "inconclusive";
    if (record.words[33] == 1 && impact_damage >= 0 && impact.group == integer(hurt.payload[1]))
        comparison = impact_damage == integer(hurt.payload[2]) ? "impact_damage_matches" : "impact_damage_differs";
    runtime.normal_log.console_format(
        "[resolver] cmd=%u id=%u event=damage_paths predicted=%u hurt_damage=%u group=%u "
        "weapon=%u base=%.2f range_modifier=%.4f penetration=%.2f armor_ratio=%.3f pellets=%u "
        "aim_group=%d aim_dist=%.2f aim_replay=%s aim_surfaces=%d aim_raw=%.2f "
        "impact_group=%d impact_dist=%.2f impact_replay=%s impact_surfaces=%d impact_raw=%.2f "
        "saved_armor=%d saved_helmet=%d aim_per_pellet=%d impact_per_pellet=%d comparison=%s",
        record.words[1], record.words[5], record.state.words[10], hurt.payload[2], hurt.payload[1],
        unsigned(std::uint16_t(record.words[27])), double(real(record.words[32])), double(real(record.words[30])),
        double(real(record.words[28])), double(real(record.words[31])), record.words[33],
        aim.group, double(aim.distance), planned.status, planned.surfaces, double(planned.raw_damage),
        impact.group, double(impact.distance), observed.status, observed.surfaces, double(observed.raw_damage),
        armor, helmet, aim_damage, impact_damage, comparison);
}
// Complete nearest-point part of 4338590E, retaining its signed endpoint result.
float segment_distance(const RageVector& point, const RageVector& first, const RageVector& second,
                       RageVector& nearest) {
    const auto delta = difference(second, first), offset = difference(point, first);
    const float extent = length(delta),
                inverse = 1.0f / (extent + std::numeric_limits<float>::epsilon());
    const RageVector unit{delta[0] * inverse, delta[1] * inverse, delta[2] * inverse};
    const float projection = (unit[1] * offset[1] + unit[0] * offset[0]) + unit[2] * offset[2];
    if (projection < 0.0f) {
        nearest = first;
        return -length(offset);
    }
    if (projection > extent) {
        nearest = second;
        return -length(difference(point, second));
    }
    nearest = {unit[0] * projection + first[0], unit[1] * projection + first[1],
               unit[2] * projection + first[2]};
    return length(difference(point, nearest));
}
template <class Values>
void validate_shot_record(ShotFeedbackRecord& record, ShotFeedbackRuntime& runtime,
                          Values& values) {
    ShotRecordView shot{record};
    auto& target = target_state(runtime, shot.target());
    if (shot.record_tick() <= 0)
        return;
    if (shot_record_expired_body(shot, target, runtime, values))
        shot.flags() |= 2U;
    if (shot.shot_weapon_handle() != 0xffffffffU) {
        const auto entity = runtime.engine.entity_by_handle(shot.shot_weapon_handle());
        if (entity.exists) {
            const float lerp = values.lerp();
            float correct = maximum_number(values.correction_minimum(), lerp) +
                            (values.correction_extra() + 0.0f);
            correct = _mm_cvtss_f32(
                _mm_min_ss(_mm_max_ss(_mm_set_ss(correct), _mm_setzero_ps()),
                           _mm_set_ss(float(values.maximum_unlag_milliseconds()) * 0.001f)));
            const float interval = values.interval();
            const float rounded =
                float(lagcomp::time_to_tick(entity.simulation_time, interval)) * interval;
            const float recorded = float(shot.record_tick()) * interval;
            if (std::fabs(correct - (rounded - recorded)) > 0.2f)
                shot.flags() |= 4U;
        }
    }
    if (target.history.count >= 2) {
        const lagcomp::LagRecord* previous = nullptr;
        for (std::uint32_t age = 0; age < target.history.count; ++age) {
            const auto& current = history_record(target, age);
            if (previous && distance_squared_yxz(difference(current.header.origin,
                                                            previous->header.origin)) > 4096.0f) {
                shot.flags() |= 8U;
                break;
            }
            if (current.header.simulation_tick <= shot.record_tick()) {
                if (current.header.simulation_tick < shot.record_tick())
                    shot.flags() |= 0x10U;
                break;
            }
            previous = &current;
        }
    }
}
}

std::int32_t ShotRecordView::command() const noexcept {
    return integer(record.words[3]);
}
float ShotRecordView::time() const noexcept {
    return real(record.words[4]);
}
std::int32_t ShotRecordView::shot_tick() const noexcept {
    return integer(record.words[6]);
}
std::int32_t ShotRecordView::expected_ammunition() const noexcept {
    return integer(record.words[8]);
}
RageVector ShotRecordView::origin() const noexcept {
    return vector_words(record.words.data() + 9);
}
std::int32_t ShotRecordView::model() const noexcept {
    return integer(record.words[12]);
}
std::int32_t ShotRecordView::hitbox_set() const noexcept {
    return integer(record.words[13]);
}
std::int32_t ShotRecordView::target() const noexcept {
    return integer(record.state.words[1]);
}
std::int32_t ShotRecordView::target_health() const noexcept {
    return integer(record.state.words[2]);
}
std::int32_t ShotRecordView::record_tick() const noexcept {
    return integer(record.state.words[45]);
}
RageVector ShotRecordView::target_point() const noexcept {
    return vector_words(record.state.words.data() + 3);
}
script::AimShot ShotRecordView::script_shot() const noexcept {
    return {integer(record.words[5]), target(), integer(record.state.words[12]),
            real(record.state.words[14]), record_tick()};
}

float quantize_shot_coordinate(float value) noexcept {
    const auto whole = _mm_cvtt_ss2si(_mm_set_ss(std::fabs(value)));
    const auto scaled = _mm_cvtt_ss2si(_mm_set_ss(value * 32.0f));
    const auto sign = scaled < 0 ? 0xffffffffU : 0U;
    const auto fraction = ((std::uint32_t(scaled) ^ sign) - sign) & 31U;
    float result = 0.0f;
    if (whole || fraction) {
        result = float(double(fraction) * 0.03125 + double(whole));
        if (value <= -0.03125f)
            result = std::bit_cast<float>(bits(result) ^ 0x80000000U);
    }
    return result;
}
RageVector quantize_shot_origin(const RageVector& value) noexcept {
    return {quantize_shot_coordinate(value[0]), quantize_shot_coordinate(value[1]),
            quantize_shot_coordinate(value[2])};
}

template <class Values>
bool shot_record_expired_body(const ShotRecordView& shot, const client::PlayerState& target,
                              ShotFeedbackRuntime& runtime, Values& values) {
    const auto engine_time = runtime.engine.engine_time();
    const auto maximum_unlag = values.maximum_unlag_milliseconds();
    const auto received = lagcomp::receive_time_to_tick(engine_time, values.receive_interval());
    const float threshold = float(received) * values.interval() - float(maximum_unlag) * 0.001f;
    const auto lower = _mm_cvtt_ss2si(_mm_set_ss(threshold));
    for (std::uint32_t age = 0; age < target.history.count; ++age) {
        const auto tick = history_record(target, age).header.simulation_tick;
        if (tick > shot.record_tick())
            continue;
        const float time = float(tick) * values.interval();
        if (!(float(lower) > time))
            return false;
        const float newest_time =
            float(history_record(target, 0).header.simulation_tick) * values.interval();
        const auto entity = runtime.engine.entity_by_index(shot.target());
        return newest_time > time || (entity.exists && entity.field_d5fd2e2c > time);
    }
    return false;
}

template <class Values>
void classify_shot_ray_body(ShotFeedbackState& state, ShotFeedbackRecord& record,
                            const RageVector* origin, const RageVector* direction,
                             ShotFeedbackRuntime& runtime, Values& values, bool confirmed_impact = false,
                             const rage::ShotOriginLog& origin_log = {}, bool matched_fire = false,
                             float impact_distance = 0.0f,
                             rage::MissDiagnostics miss_diag = {}) {
    ShotRecordView shot{record};
    std::uint32_t reason = 0;
    if (shot.flags() & 0x20u)
        return;
    if (miss_diag.stage == rage::MissDiagStage::none)
        miss_diag.stage = rage::MissDiagStage::classified_ray;
    const auto finite = [](const RageVector& value) {
        return std::all_of(value.begin(), value.end(),
                           [](float axis) { return std::isfinite(axis); });
    };
    if (((origin && !finite(*origin)) ||
         (direction && (!finite(*direction) || distance_squared_zyx(*direction) < 1e-8f)))) {
        origin = nullptr;
        direction = nullptr;
    }
    bool verified_intersection = false;
    bool clear_path = false;
    bool penetrated_path = false;
    bool diagnostic_ray_known = false;
    RageRay diagnostic_ray{};
    std::span<const RageLocalHitbox> diagnostic_hitboxes;
    auto* log_snapshot = state.shot_log.enabled() ?
        state.shot_log.find(integer(record.words[1]), integer(record.words[5])) : nullptr;
    const bool unique_fire = log_snapshot && state.shot_log.uniquely_fired(
        integer(record.words[1]), integer(record.words[5]), rage::ShotLogBook::now());
    if (origin && std::sqrt(distance_squared_zyx(difference(*origin, shot.origin()))) >
                      rage::shot_origin_mismatch_threshold) {
        reason = 2;
        diagnostic_ray_known = unique_fire && origin_log.saved_to_packet.has_value() && finite(*origin);
        if (miss_diag.origin_shift_units < 0.0f)
            miss_diag.origin_shift_units = std::sqrt(distance_squared_zyx(difference(*origin, shot.origin())));
    }
    else if (origin && direction && !values.ray_tests_disabled()) {
        auto query = shot_bullet_query(record);
        // Never extend a confirmed bullet past its last observed impact.
        const float ray_range = confirmed_impact && std::isfinite(impact_distance) &&
            impact_distance > 0 ? std::min(query.range, impact_distance) : query.range;
        const RageVector end{(*direction)[0] * ray_range + (*origin)[0],
                             (*direction)[1] * ray_range + (*origin)[1],
                             (*direction)[2] * ray_range + (*origin)[2]};
        BallisticFilter filter{nullptr,    0,    0x600400bU,
                                     0x600400bU, 1.0f, BallisticFilterKind::reject_players};
        filter.require_confirmed_path = true;
        const auto damage = trace_ballistic_bullet(runtime.ballistics, 0, *origin, end, filter, query);
        penetrated_path = damage > 0 && !query.trace.start_solid &&
                          !query.trace.all_solid && finite(end) &&
                          query.trace.end == end;
        clear_path = penetrated_path && query.point_count == 0;
        const RageRay ray{*origin, difference(query.trace.end, *origin)};
        const auto hitboxes = runtime.engine.hitboxes(shot.model(), shot.hitbox_set());
        diagnostic_ray = ray;
        diagnostic_hitboxes = hitboxes;
        const auto count = std::min<std::size_t>(19, hitboxes.size());
        // A predicted command ray is not enough to attribute a physical miss.
        // For log classification require the actual bullet_impact event as well.
        diagnostic_ray_known = confirmed_impact && unique_fire && count > 0 && finite(ray.start) &&
            finite(ray.delta) && distance_squared_zyx(ray.delta) > 1e-8f && !origin_log.unmatched_packet;
        reason = 1;
        bool impact_beyond_hitbox = false;
        float best_fraction = 1.0f;
        for (std::size_t index = 0; index < count; ++index) {
            const auto& box = hitboxes[index];
            auto matrix = record.state.record.matrices[index];
            if (!(box.radius > 0.0f))
                matrix = compose(matrix, hitbox_rotation(box.rotation, runtime.trigonometry));
            RageTrace trace;
            if (runtime.engine.clip_hitbox(ray, box, matrix, trace) >= 0 &&
                std::isfinite(trace.fraction) && trace.fraction >= 0 && trace.fraction <= 1) {
                reason = 0;
                verified_intersection = true;
                if (confirmed_impact && trace.fraction < 0.999f) {
                    impact_beyond_hitbox = true;
                    if (trace.fraction < best_fraction)
                        best_fraction = trace.fraction;
                }
                if (clear_path)
                    break;
            }
        }
        if (!clear_path && impact_beyond_hitbox) {
            if (penetrated_path && query.point_count > 0)
                clear_path = true;
            else if (best_fraction > 0.0f && best_fraction < 0.999f) {
                const RageVector hitbox_point{
                    ray.start[0] + ray.delta[0] * best_fraction,
                    ray.start[1] + ray.delta[1] * best_fraction,
                    ray.start[2] + ray.delta[2] * best_fraction};
                if (finite(hitbox_point)) {
                    auto hitbox_query = shot_bullet_query(record);
                    const auto hitbox_damage = trace_ballistic_bullet(
                        runtime.ballistics, 0, *origin, hitbox_point, filter, hitbox_query);
                    if (hitbox_damage > 0 && !hitbox_query.trace.start_solid &&
                        !hitbox_query.trace.all_solid &&
                        hitbox_query.trace.end == hitbox_point)
                        clear_path = true;
                }
            }
        }
    }
    // Diagnostics only: compare received state at the exact predicted tick.
    // Extra traces use matrix COPIES and cannot change gameplay classification.
    if (state.shot_log.enabled()) {
        auto* logged = state.shot_log.find(integer(record.words[1]), integer(record.words[5]));
        auto* player = runtime.players.find(std::uint32_t(shot.target()));
        if (logged && player && logged->animation_evidence) {
            const auto match = state.shot_log.match_hit(shot.target(), shot.hurt_weapon(), rage::ShotLogBook::now());
            const bool animation_ray_evidence = confirmed_impact && unique_fire &&
                match.shot == logged && reason == 0 &&
                record.words[33] == 1u &&
                diagnostic_ray_known && verified_intersection && (record.state.record.header.flags & 4u) &&
                !(shot.flags() & 0x1Eu) && origin && direction && finite(*origin) && finite(*direction) &&
                distance_squared_zyx(*direction) > 1e-8f &&
                finite(diagnostic_ray.start) && finite(diagnostic_ray.delta) &&
                distance_squared_zyx(diagnostic_ray.delta)>1e-8f;
            rage::evaluate_animation_log(*logged, record.state.record, player->history, animation_ray_evidence,
                [&](const HitboxMatrices& reference) {
                    return rage::animation_log_geometry(diagnostic_hitboxes,
                        record.state.record.matrices,reference,
                        [&](Matrix3x4 matrix,const RageLocalHitbox& box) {
                            return box.radius>0.0f ? matrix :
                                compose(matrix,hitbox_rotation(box.rotation,runtime.trigonometry));
                        },
                        [&](const RageLocalHitbox& box,const Matrix3x4& matrix) {
                            RageTrace trace;
                            return runtime.engine.clip_hitbox(diagnostic_ray,box,matrix,trace)>=0;
                        });
                });
        }
        if (logged && logged->extrapolation_ticks > 0 && player) {
            const auto match = state.shot_log.match_hit(shot.target(), shot.hurt_weapon(), rage::ShotLogBook::now());
            const bool evidence = confirmed_impact && unique_fire && diagnostic_ray_known &&
                match.shot == logged && reason == 0 &&
                verified_intersection && (record.state.record.header.flags & 4u) &&
                !(shot.flags() & 0x1Eu) && origin && direction && finite(*origin) && finite(*direction) &&
                distance_squared_zyx(*direction) > 1e-8f;
            rage::evaluate_extrapolation_log(*logged, player->history, evidence,
                [&](const std::array<float, 3>& delta) {
                    for (std::size_t index = 0; index < std::min<std::size_t>(19, diagnostic_hitboxes.size()); ++index) {
                        const auto& box = diagnostic_hitboxes[index];
                        auto matrix = record.state.record.matrices[index];
                        for (unsigned axis = 0; axis < 3; ++axis) matrix.rows[axis][3] += delta[axis];
                        if (!(box.radius > 0.0f))
                            matrix = compose(matrix, hitbox_rotation(box.rotation, runtime.trigonometry));
                        RageTrace trace;
                        if (runtime.engine.clip_hitbox(diagnostic_ray, box, matrix, trace) >= 0) return true;
                    }
                    return false;
                });
        }
    }
    const auto* feedback_target = shot.target() > 0 && shot.target() <= 64 ?
        runtime.players.find(std::uint32_t(shot.target())) : nullptr;
    const auto check = check_resolver_feedback(state, record, runtime, false);
    const bool has_time_flags = state.resolver_feedback.time_flags(
        rage::ResolverFeedbackGuard::key(record.words[1], record.words[5])).has_value();
    const bool record_expired = feedback_target && !(shot.flags() & 0x1Eu) &&
        !has_time_flags && shot_record_expired_body(shot, *feedback_target, runtime, values);
    const rage::ResolverMissEvidence evidence{
        matched_fire, confirmed_impact && std::isfinite(impact_distance) && impact_distance > 0,
        verified_intersection, (record.state.record.header.flags & 4u) != 0,
        feedback_target && !(shot.flags() & 0x1Eu) && !record_expired,
        !check.rejection, clear_path && reason == 0};
    const bool resolver_miss = evidence.permits_feedback();
    miss_diag.has_origin_and_dir = (origin != nullptr && direction != nullptr);
    miss_diag.confirmed_impact = confirmed_impact;
    miss_diag.ray_tests_disabled = values.ray_tests_disabled();
    miss_diag.has_hitboxes = !diagnostic_hitboxes.empty();
    miss_diag.ray_intersected_hitbox = verified_intersection;
    miss_diag.clear_path = clear_path;
    miss_diag.penetrated_path = penetrated_path;
    miss_diag.record_ready = (record.state.record.header.flags & 4u) != 0;
    miss_diag.record_expired = record_expired;
    miss_diag.raw_shot_flags = shot.flags();
    miss_diag.has_log_snapshot = (log_snapshot != nullptr);
    miss_diag.log_fire_confirmed = (log_snapshot != nullptr && log_snapshot->fired);
    miss_diag.unique_fire = unique_fire;
    miss_diag.guard_rejection = check.rejection;
    miss_diag.guard_history_only = check.history_only;
    {
        const auto& pose = record.state.record.header;
        miss_diag.has_correction_context = true;
        miss_diag.record_flags = pose.flags;
        miss_diag.eval_flags = shot.shot_flags();
        miss_diag.target_player_flags = pose.player_flags;
        miss_diag.target_duck_amount = pose.duck_amount;
        miss_diag.target_eye_pitch = pose.eye_pitch;
        miss_diag.resolver_index = pose.resolver_index;
        miss_diag.resolver_state = pose.resolver_state;
        miss_diag.resolver_attempt = pose.resolver_mode % 3u;
        if (shot.target() >= 0 &&
            std::size_t(shot.target()) < runtime.player_adjustments.records.size())
            miss_diag.force_body_yaw =
                runtime.player_adjustments.records[std::size_t(shot.target())]
                    .adjustments.force_body_yaw != 0;
        const auto diag_shot_key =
            rage::ResolverFeedbackGuard::key(record.words[1], record.words[5]);
        if (const auto captured_phase = state.resolver_feedback.shot_phase(diag_shot_key))
            miss_diag.shot_phase = *captured_phase;
        if (log_snapshot && log_snapshot->shot_context_captured) {
            miss_diag.target_any_jitter = log_snapshot->target_any_jitter;
            miss_diag.target_two_way_jitter = log_snapshot->target_two_way_jitter;
            miss_diag.defensive_tickbase = log_snapshot->defensive_tickbase;
            miss_diag.defensive_breaking_lc = log_snapshot->defensive_breaking_lc;
            miss_diag.defensive_fake_update = log_snapshot->defensive_fake_update;
            if (!state.resolver_feedback.shot_phase(diag_shot_key).has_value())
                miss_diag.shot_phase = log_snapshot->shot_phase;
        } else if (feedback_target) {
            const bool resolver_matches =
                feedback_target->history_continuity.active &&
                feedback_target->resolver_state.matches_continuity(
                    feedback_target->history_continuity.handle,
                    feedback_target->history_continuity.generation);
            miss_diag.target_any_jitter =
                feedback_target->yaw_sequence.any_jitter() ||
                (resolver_matches && feedback_target->resolver_state.jittering);
            miss_diag.target_two_way_jitter =
                feedback_target->yaw_sequence.fast_jitter() ||
                feedback_target->yaw_sequence.alternating(pose.simulation_tick);
            miss_diag.defensive_tickbase = feedback_target->defensive_lag.tickbase_shift_active;
            miss_diag.defensive_breaking_lc = feedback_target->defensive_lag.breaking_lc;
            miss_diag.defensive_fake_update = feedback_target->defensive_lag.fake_update;
            if (!state.resolver_feedback.shot_phase(diag_shot_key).has_value() && resolver_matches) {
                const ResolverPlayerId pid{
                    std::uint32_t(shot.target()), feedback_target->history_continuity.handle,
                    feedback_target->history_continuity.generation};
                miss_diag.shot_phase =
                    feedback_target->resolver_state.phase_for_tick(pid, pose.simulation_tick);
            }
        }
    }
    std::optional<resolver_runtime::AttemptShot> precomputed_attempt_shot;
    {
        const auto& pose = record.state.record.header;
        if (resolver_miss && pose.resolver_index >= 1u && pose.resolver_index <= 3u &&
            (pose.flags & 0x80u) && diagnostic_ray_known && !diagnostic_hitboxes.empty()) {
            precomputed_attempt_shot.emplace(resolver_runtime::AttemptShot{
                record.state.record, shot.flags(), shot.shot_flags(),
                std::uint32_t(shot.target()), length(diagnostic_ray.delta)});
            evaluate_saved_alternatives(*precomputed_attempt_shot, diagnostic_ray,
                                        diagnostic_hitboxes, runtime);
            if (!(shot.shot_flags() & 0x28u) && precomputed_attempt_shot->saved_rays.has_value()) {
                const auto& saved_rays = *precomputed_attempt_shot->saved_rays;
                const unsigned other_mask = 0x7u & ~(1u << (pose.resolver_mode % 3u));
                miss_diag.other_variants_valid = saved_rays.valid & other_mask;
                miss_diag.other_variants_missed = saved_rays.missed & other_mask;
                miss_diag.all_variants_intersected =
                    (miss_diag.other_variants_valid == other_mask) &&
                    (miss_diag.other_variants_missed == 0u);
            }
        }
    }
    std::string logged_cause;
    if (state.shot_log.enabled()) {
        rage::ShotLogSnapshot preview = log_snapshot ? *log_snapshot : rage::ShotLogSnapshot{};
        preview.origin_log = origin_log;
        preview.miss_diag = miss_diag;
        const unsigned preview_flags = unique_fire ? shot.flags() : (shot.flags() & ~0x1Eu);
        logged_cause = rage::shot_log_miss_cause(
            preview, reason, preview_flags, diagnostic_ray_known, resolver_miss);
    }
    if (!(shot.flags() & 0x20U)) {
        notify_miss(state, shot, reason, runtime, diagnostic_ray_known,
                    resolver_miss,
                    origin_log, miss_diag);
        shot.flags() |= 0x20U;
    }
    // Consume only once, after notification (scripts may change player state).
    const auto final_check = resolver_miss ? check_resolver_feedback(state, record, runtime, true) : check;
    const char* cause_cstr = logged_cause.empty() ? nullptr : logged_cause.c_str();
    if (!resolver_miss || final_check.rejection) {
        log_resolver_decision(state, runtime, shot, "miss_skipped", final_check.rejection ?
            final_check.rejection : "ok", final_check.attempt, final_check.health, &evidence,
            cause_cstr);
        return;
    }
    auto& target = target_state(runtime, shot.target());
    account_pose_result(target, record.state.record.header, false, values.interval());
    const auto shot_key = rage::ResolverFeedbackGuard::key(record.words[1], record.words[5]);
    const auto shot_identity = feedback_identity(target, record);
    const ResolverPlayerId shot_player_id{
        shot_identity.target, shot_identity.handle, shot_identity.generation};
    const auto shot_phase = state.resolver_feedback.shot_phase(shot_key).value_or(
        target.resolver_state.phase_for_tick(shot_player_id,
                                             record.state.record.header.simulation_tick));
    if (final_check.history_only) {
        if (std::strcmp(final_check.history_only, "active_attempt_changed") == 0) {
            const auto mode = record.state.record.header.resolver_index;
            const auto attempt = record.state.record.header.resolver_mode;
            if (mode >= 1u && mode <= 3u) {
                unsigned intersected_mask = 1u << (attempt % 3u);
                if (record.state.record.header.flags & 0x80u) {
                    const resolver_runtime::AttemptShot* stale_ptr = nullptr;
                    std::optional<resolver_runtime::AttemptShot> local_stale;
                    if (precomputed_attempt_shot.has_value()) {
                        stale_ptr = &*precomputed_attempt_shot;
                    } else {
                        local_stale.emplace(resolver_runtime::AttemptShot{
                            record.state.record, shot.flags(), shot.shot_flags(),
                            std::uint32_t(shot.target()), length(diagnostic_ray.delta)});
                        evaluate_saved_alternatives(
                            *local_stale, diagnostic_ray,
                            runtime.engine.hitboxes(shot.model(), shot.hitbox_set()), runtime);
                        stale_ptr = &*local_stale;
                    }
                    if (stale_ptr && stale_ptr->saved_rays.has_value()) {
                        const auto& saved_rays = *stale_ptr->saved_rays;
                        for (unsigned candidate = 0; candidate < 3u; ++candidate) {
                            if (candidate == attempt % 3u)
                                continue;
                            if ((saved_rays.valid & (1u << candidate)) &&
                                !(saved_rays.missed & (1u << candidate)))
                                intersected_mask |= 1u << candidate;
                        }
                    }
                }
                target.resolver_state.record_miss_blacklist(
                    shot_player_id, mode, shot_phase, attempt, intersected_mask);
            }
        }
        log_resolver_decision(state, runtime, shot, "miss_recorded", final_check.history_only,
                              final_check.attempt, final_check.health, &evidence, cause_cstr);
        return;
    }
    const auto now = values.now();
    const resolver_runtime::AttemptOwner previous_times{
        target_field<float>(target, 0x88), target_field<float>(target, 0x1a0)};
    runtime.player_adjustments.records[std::size_t(shot.target())].adjustments.correction_active =
        1;
    target_field(target, 0xa8, std::uint16_t(target_field<std::uint16_t>(target, 0xa8) + 1U));
    target_field(target, 0x1a0, now);
    target_field(target, 0xa4, std::uint8_t(0));
    const auto mode = record.state.record.header.resolver_index;
    const auto attempt = record.state.record.header.resolver_mode;
    const auto slot = attempt_offset(mode, attempt);
    target_field(target, slot, values.now());
    target_field(target, slot + 4, target_field<std::uint32_t>(target, slot + 4) + 1U);
    if (!(shot.flags() & 0x40U)) {
        resolver_runtime::AttemptShot attempt_shot =
            precomputed_attempt_shot.has_value()
                ? *precomputed_attempt_shot
                : resolver_runtime::AttemptShot{record.state.record, shot.flags(),
                                                shot.shot_flags(), std::uint32_t(shot.target()),
                                                length(diagnostic_ray.delta)};
        attempt_shot.prefix_flags = shot.flags();
        if (!precomputed_attempt_shot.has_value() && mode &&
            (record.state.record.header.flags & 0x80u))
            evaluate_saved_alternatives(attempt_shot, diagnostic_ray,
                runtime.engine.hitboxes(shot.model(), shot.hitbox_set()), runtime);
        const auto shot_motion = resolver_runtime::AttemptConfidence::motion_class(
            record.state.record.header.velocity[0], record.state.record.header.velocity[1],
            record.state.record.header.player_flags);
        for (unsigned i = 0; i < attempt_shot.scores.size(); ++i)
            attempt_shot.scores[i] = target.attempt_confidence.score(
                mode, resolver_runtime::feedback_slot(record.state.record.header, i), shot_motion);
        std::uint8_t next = attempt;
        if (mode >= 1u && mode <= 3u && attempt_shot.saved_rays.has_value() &&
            attempt_shot.saved_rays->valid != 0u) {
            const auto& saved_rays = *attempt_shot.saved_rays;
            unsigned intersected_mask = 1u << (attempt % 3u);
            std::array<float, 3> head_displacements{};
            for (unsigned candidate = 0; candidate < 3u; ++candidate) {
                if (candidate == attempt % 3u)
                    continue;
                if ((saved_rays.valid & (1u << candidate)) &&
                    !(saved_rays.missed & (1u << candidate)))
                    intersected_mask |= 1u << candidate;
                head_displacements[candidate] =
                    resolver_runtime::saved_head_displacement(attempt_shot, std::uint8_t(candidate))
                        .value_or(0.0f);
            }
            next = target.resolver_state.on_miss(
                shot_player_id, mode, shot_phase, attempt,
                saved_rays.valid, intersected_mask, head_displacements, attempt_shot.scores,
                target.resolver_state.is_jittering(shot_player_id) ||
                    target.yaw_sequence.any_jitter());
        } else {
            next = resolver_runtime::choose_next_resolver_attempt(
                previous_times, attempt_shot, now, values.enabled(state), origin, direction,
                runtime.attempt_engine);
        }
        target.movement_confidence = {};
        target.native.resolver_slots[mode].attempt = next;
        std::uint32_t updated = 0;
        if (next != attempt && mode) {
            target.native.resolver_status = 0;
            resolver_runtime::LagRecordHistory history{target.history.records, target.history.first, target.history.count};
            updated = resolver_runtime::propagate_attempt_through_history(history, mode, attempt, next, false);
        }
        if (state.shot_log.enabled()) {
            const auto& pose = record.state.record.header;
            const auto shift = resolver_runtime::saved_head_displacement(attempt_shot, next);
            runtime.normal_log.console_format(
                "[resolver] cmd=%u id=%u event=pose_selection old_attempt=%u new_attempt=%u "
                "old_variant=%d new_variant=%d saved_head_delta=%.3f history_updated=%u",
                record.words[1], record.words[5], unsigned(attempt), unsigned(next),
                resolver_runtime::variant_index(pose, attempt), resolver_runtime::variant_index(pose, next),
                double(shift.value_or(-1.f)), updated);
        }
    }
    log_resolver_decision(state, runtime, shot, "miss_applied", "ok",
        target.native.resolver_slots[mode].attempt, final_check.health, &evidence, cause_cstr);
    if (shot.shot_flags() & 0x10U)
        target_field(target, 0xd0, values.now());
    if (record.state.record.header.resolver_state == 1) {
        target_field(target, 0xb8, target_field<std::uint32_t>(target, 0xb8) + 1U);
        target_field(target, 0xb4, values.now());
    }
    if (record.state.record.header.resolver_state == 2)
        target_field(target, 0xcc, values.now());

}

template <class Values>
void reconcile_shot_feedback_body(ShotFeedbackState& state, ShotFeedbackRuntime& runtime,
                                  Values& values) {
    auto finish = [&] {
        state.awaiting_impact_key.reset();
        state.events.feedback.clear();
        state.recent_position_count = 0;
        state.events.has_pending_shots = !state.pending.empty();
    };
    const auto enabled = values.enabled(state);
    state.events.enabled = enabled;
    if (!enabled) {
        state.resolver_feedback.clear();
        state.shot_log.clear();
        state.fire_snapshots.clear();
        finish();
        return;
    }
    const auto key_of = [](const ShotFeedbackRecord& item) {
        return rage::ResolverFeedbackGuard::key(item.words[1], item.words[5]);
    };
    const auto& events = state.events.feedback;
    const auto count_events = [&](events::ShotEventKind kind) {
        return std::count_if(events.begin(), events.end(), [kind](const auto& e) { return e.kind == kind; });
    };
    const bool single_fire = count_events(events::ShotEventKind::fire) == 1;
    const int local_index = runtime.engine.local_player_index();
    const auto target_death = [&](const ShotRecordView& shot) {
        return std::any_of(events.begin(), events.end(), [&](const auto& event) {
            return event.kind == events::ShotEventKind::death &&
                integer(event.payload[0]) == shot.target();
        });
    };
    const auto relevant_death = [&](const ShotRecordView& shot) {
        return std::any_of(events.begin(), events.end(), [&](const auto& event) {
            return event.kind == events::ShotEventKind::death &&
                (integer(event.payload[0]) == shot.target() || integer(event.payload[0]) == local_index);
        });
    };
    const auto* front = state.pending.empty() ? nullptr : &state.pending.front();
    const bool same_key = front && state.awaiting_impact_key == key_of(*front);
    const bool keyed_packet = front && !state.fire_snapshots.empty() &&
        state.fire_snapshots.front().matches_log_shot(front->words[3], {front->words[1], front->words[5]});
    if (front && state.pending.size() == 1 && !events.empty() && events.size() <= 32 &&
        count_events(events::ShotEventKind::death) == std::ptrdiff_t(events.size()) &&
        relevant_death(ShotRecordView{state.pending.front()})) {
        const float age = values.now() - ShotRecordView{state.pending.front()}.time();
        if (age >= 0 && age < 0.5f) {
            state.awaiting_impact_key = key_of(*front);
            return;
        }
    }
    const auto first_live_event = std::find_if(events.begin(), events.end(), [](const auto& event) {
        return event.kind != events::ShotEventKind::death;
    });
    const bool death_before_fire = front && single_fire && state.pending.size() == 1 &&
        first_live_event != events.begin() && first_live_event->kind == events::ShotEventKind::fire &&
        first_live_event->payload[0] == front->words[14];
    const bool matched_hurt = front && single_fire && state.pending.size() == 1 &&
        count_events(events::ShotEventKind::hurt) == 1 &&
        std::any_of(events.begin(), events.end(), [&](const auto& event) {
            return event.kind == events::ShotEventKind::hurt && event.payload[0] == front->state.words[1] &&
                   event.payload[3] == front->words[15];
        });
    if (front && single_fire && (matched_hurt || death_before_fire ||
        (events.front().kind == events::ShotEventKind::fire && events.front().payload[0] == front->words[14] &&
         (state.pending.size() == 1 || keyed_packet))) &&
        relevant_death(ShotRecordView{state.pending.front()})) {
        std::stable_partition(state.events.feedback.begin(), state.events.feedback.end(),
            [](const auto& e) { return e.kind != events::ShotEventKind::death; });
    }
    const bool isolated = front && single_fire && events.front().kind == events::ShotEventKind::fire &&
        events.front().payload[0] == front->words[14] &&
        (state.pending.size() == 1 || keyed_packet);
    const auto batch_key = isolated ? std::optional{key_of(*front)} : std::nullopt;
    const bool same_batch = same_key && isolated;
    if (front && !events.empty() && !isolated)
        state.resolver_feedback.invalidate(key_of(*front));
    const bool should_defer = state.pending.size() == 1 ||
        !count_events(events::ShotEventKind::impact);
    if (isolated && keyed_packet && should_defer && (!state.awaiting_impact_key || same_batch) &&
        !count_events(events::ShotEventKind::hurt) &&
        events.size() <= 32) {
        auto shot = ShotRecordView{state.pending.front()};
        const float age = values.now() - shot.time();
        if (age >= 0 && age < 0.5f) {
            state.awaiting_impact_key = key_of(state.pending.front());
            return;
        }
    }
    while (!state.pending.empty()) {
        ShotRecordView shot{state.pending.front()};
        const float age = values.now() - shot.time();
        if (same_batch && age >= 0 && age <= 0.5f + std::max(values.interval(), 0.25f) &&
            state.awaiting_impact_key == key_of(state.pending.front()))
            break;
        if (relevant_death(shot) || std::fabs(shot.time() - values.now()) < 0.5f)
            break;
        if (state.shot_log.enabled()) {
            runtime.normal_log.console_format(
                "[resolver] cmd=%u id=%u event=expired_before_match age_ms=%.1f isolated=%d "
                "packet_match=%d previously_bound=%d",
                shot.record.words[1], shot.record.words[5], double(age) * 1000.0, int(batch_key ==
                    key_of(state.pending.front())), int(!state.fire_snapshots.empty() && state.fire_snapshots.front().matches_log_shot(
                        shot.record.words[3], {shot.record.words[1], shot.record.words[5]})),
                int(state.awaiting_impact_key == key_of(state.pending.front())));
        }
        rage::MissDiagnostics timeout_diag{};
        timeout_diag.stage = rage::MissDiagStage::timeout_no_fire;
        timeout_diag.batch_isolated = (batch_key == key_of(state.pending.front()));
        timeout_diag.has_fire_packet = !state.fire_snapshots.empty();
        timeout_diag.matched_packet = !state.fire_snapshots.empty() &&
            state.fire_snapshots.front().matches_log_shot(
                shot.record.words[3], {shot.record.words[1], shot.record.words[5]});
        timeout_diag.raw_shot_flags = shot.flags();
        classify_shot_ray_body(state, state.pending.front(), nullptr, nullptr, runtime, values,
                               false, {}, false, 0.0f, timeout_diag);
        erase_shot(state, 0);
    }
    if (state.pending.empty()) {
        state.fire_snapshots.clear();
        finish();
        return;
    }
    const auto command = runtime.engine.current_command();
    std::size_t index = 0;
    while (index < state.pending.size()) {
        auto& record = state.pending[index];
        ShotRecordView shot{record};
        if (command < shot.command())
            break;
        if (!(shot.flags() & 0x100U)) {
            // The life-id check occurs after timing capture and before validity.
            auto& target = target_state(runtime, shot.target());
            shot.flags() |= 0x100U;
            record.words[16] = std::uint32_t(
                lagcomp::time_to_tick(target_field<float>(target, 0x110), values.interval()));
            record.words[17] = target_field<std::uint32_t>(target, 0x1ac);
            for (unsigned axis = 0; axis < 3; ++axis)
                record.words[18 + axis] = bits(target.native.cached_origin[axis]);
            const auto local_index = runtime.engine.local_player_index();
            if (local_index < shot.target()) {
                auto& local = target_state(runtime, runtime.engine.local_player_index());
                const auto target_head = target_field<std::uint32_t>(target, 0x234);
                const auto local_head = target_field<std::uint32_t>(local, 0x234);
                if (target.native.field_238 >= 2 && local.native.field_238 &&
                    packet_sample(target, target_head % 6U).field_18 ==
                        packet_sample(local, local_head % 6U).field_18) {
                    const auto sample = packet_sample(target, (target_head + 1U) % 6U);
                    record.words[16] = std::uint32_t(sample.field_00);
                    record.words[17] = sample.field_1c;
                    for (unsigned axis = 0; axis < 3; ++axis)
                        record.words[18 + axis] = sample.fields_04[axis];
                }
            }
            const auto local = runtime.engine.local_player();
            if (!local.hidden && shot.shot_weapon_handle() != 0xffffffffU &&
                shot.expected_ammunition() != -1) {
                const auto entity = runtime.engine.entity_by_handle(shot.shot_weapon_handle());
                if (entity.exists && entity.life_id != -1 && entity.life_id > shot.expected_ammunition() &&
                    !relevant_death(shot) && batch_key != key_of(record)) {
                    if (!(shot.flags() & 0x20U)) {
                        log_resolver_decision(state, runtime, shot, "skipped", "unregistered");
                        notify_miss(state, shot, 4, runtime);
                        shot.flags() |= 0x20U;
                    }
                    erase_shot(state, index);
                    continue;
                }
            }
            const auto time_flags = state.resolver_feedback.time_flags(
                rage::ResolverFeedbackGuard::key(record.words[1], record.words[5]));
            if (time_flags)
                shot.flags() |= *time_flags;
            else
                validate_shot_record(record, runtime, values);
        }
        ++index;
    }
    if (state.pending.empty()) {
        state.fire_snapshots.clear();
        finish();
        return;
    }
    const auto& queue = state.events.feedback;
    for (std::size_t event_index = 0; event_index < queue.size();) {
        const auto& event = queue[event_index];
        if (event.kind == events::ShotEventKind::death) {
            const auto victim = integer(event.payload[0]);
            if (victim == runtime.engine.local_player_index()) {
                for (auto& record : state.pending) {
                    ShotRecordView shot{record};
                    if (!(shot.flags() & 0x20U)) {
                        log_resolver_decision(state, runtime, shot, "skipped", "local_death_before_match");
                        notify_miss(state, shot, 3, runtime);
                        shot.flags() |= 0x20U;
                    }
                }
                state.pending.clear();
                state.deferred_aim_events.clear();
                state.resolver_feedback.clear();
                state.shot_log.clear();
                state.fire_snapshots.clear();
                finish();
                return;
            }
            for (auto& record : state.pending) {
                ShotRecordView shot{record};
                if (shot.target() == victim && !(shot.flags() & 0x20U)) {
                    log_resolver_decision(state, runtime, shot, "skipped", "target_death_before_match");
                    notify_miss(state, shot, 3, runtime);
                    shot.flags() |= 0x20U;
                }
            }
            ++event_index;
            continue;
        }
        if (event.kind != events::ShotEventKind::fire) {
            ++event_index;
            continue;
        }
        QueuedShotFireSnapshot snapshot;
        const bool has_snapshot = !state.fire_snapshots.empty();
        if (has_snapshot) {
            snapshot = state.fire_snapshots.front();
            state.fire_snapshots.pop_front();
        }
        ++event_index;
        if (state.pending.empty())
            continue;
        auto& record = state.pending.front();
        ShotRecordView shot{record};
        if (event.payload[0] != shot.fire_weapon())
            continue;
        const events::ShotEvent* first_impact = nullptr;
        const events::ShotEvent* last_impact = nullptr;
        const events::ShotEvent* hurt = nullptr;
        while (event_index < queue.size()) {
            const auto& following = queue[event_index];
            if (following.kind == events::ShotEventKind::impact) {
                if (!first_impact)
                    first_impact = &following;
                last_impact = &following;
            } else if (following.kind == events::ShotEventKind::hurt) {
                if (following.payload[3] == shot.hurt_weapon())
                    hurt = &following;
            } else if (isolated && following.kind == events::ShotEventKind::death &&
                       integer(following.payload[0]) != local_index &&
                       integer(following.payload[0]) != shot.target()) {
                ++event_index;
                continue;
            } else
                break;
            ++event_index;
        }
        const auto saved_origin = shot.origin();
        RageVector origin = saved_origin, direction{};
        bool packet_origin_used = false, impact_origin_used = false;
        const RageVector* origin_argument = &origin;
        const RageVector* direction_argument = nullptr;
        if (has_snapshot) {
            const auto quantized = quantize_shot_origin(origin);
            if (length(difference(quantized, snapshot.origin)) > rage::shot_origin_mismatch_threshold) {
                origin = snapshot.origin;
                packet_origin_used = true;
            }
            direction = snapshot.direction;
            direction_argument = &direction;
        }
        if (first_impact && last_impact) {
            const auto first = vector_words(first_impact->payload.data());
            const auto last = vector_words(last_impact->payload.data());
            if (first_impact != last_impact) {
                direction = normalized(difference(last, first));
                const RageVector backward{first[0] - direction[0] * 1000.0f,
                                          first[1] - direction[1] * 1000.0f,
                                          first[2] - direction[2] * 1000.0f};
                RageVector nearest;
                if (segment_distance(origin, first, backward, nearest) > 0.0f) {
                    origin = nearest;
                    impact_origin_used = true;
                }
            } else
                direction = normalized(difference(first, origin));
            direction_argument = &direction;
        }
        const bool belongs_to_batch = batch_key == key_of(record);
        const bool matched_packet = belongs_to_batch && has_snapshot && snapshot.matches_log_shot(
            record.words[3], {record.words[1], record.words[5]});
        if (state.shot_log.enabled()) {
            runtime.normal_log.console_format(
                "[resolver] cmd=%u id=%u target=%d event=fire packet_present=%d packet_match=%d "
                "isolated=%d hurt_target=%d first_impact=%d last_impact_distance=%.2f relevant_death=%d "
                "packet_origin_used=%d impact_origin_used=%d",
                record.words[1], record.words[5], shot.target(), int(has_snapshot), int(matched_packet),
                int(isolated), hurt ? integer(hurt->payload[0]) : -1, int(first_impact != nullptr),
                last_impact ? double(length(difference(vector_words(last_impact->payload.data()), origin))) : -1.0,
                int(relevant_death(shot)), int(packet_origin_used), int(impact_origin_used));
        }
        if (hurt && !(shot.flags() & 0x20U)) {
            if (integer(hurt->payload[0]) == shot.target() && belongs_to_batch &&
                count_events(events::ShotEventKind::hurt) == 1)
                notify_hit(state, shot, *hurt);
            else {
                rage::MissDiagnostics hurt_diag{};
                if (integer(hurt->payload[0]) != shot.target()) {
                    hurt_diag.stage = rage::MissDiagStage::hit_different_player;
                    hurt_diag.actual_hurt_victim = integer(hurt->payload[0]);
                } else if (count_events(events::ShotEventKind::hurt) != 1) {
                    hurt_diag.stage = rage::MissDiagStage::multi_hurt_batch;
                } else {
                    hurt_diag.stage = rage::MissDiagStage::unisolated_hurt_batch;
                }
                notify_miss(state, shot, 0, runtime, false, false, {}, hurt_diag);
            }
            ResolverCheck check;
            if (!matched_packet)
                check.rejection = "packet_mismatch";
            else if (integer(hurt->payload[0]) != shot.target())
                check.rejection = "different_victim";
            else if ((shot.flags() & 0x20U) || count_events(events::ShotEventKind::hurt) != 1)
                check.rejection = "ambiguous_hurt";
            else {
                log_hurt_paths(state, runtime, shot, *hurt, origin, direction, last_impact);
                if (record.state.words[12] != hurt->payload[1])
                    check.rejection = "hitgroup_mismatch";
                else
                    check = check_resolver_feedback(state, record, runtime, true);
            }
            if (!check.rejection) {
                auto& target = target_state(runtime, shot.target());
                account_pose_result(target, record.state.record.header, true, values.interval());
                if (!check.history_only) {
                    confirm_target_hit(target, record);
                    const auto& pose = record.state.record.header;
                    unsigned hit_valid_mask = 0u;
                    unsigned hit_matched_mask = 1u << (pose.resolver_mode % 3u);
                    if (pose.resolver_index >= 1u && pose.resolver_index <= 3u &&
                        (pose.flags & 0x80u) && last_impact) {
                        const auto hit_boxes = runtime.engine.hitboxes(shot.model(), shot.hitbox_set());
                        const float hit_range =
                            length(difference(vector_words(last_impact->payload.data()), origin));
                        if (!hit_boxes.empty() && hit_boxes.size() <= record.state.record.matrices.size() &&
                            std::isfinite(hit_range) && hit_range > 0.0f) {
                            const RageRay hit_ray{origin,
                                                  {direction[0] * hit_range,
                                                   direction[1] * hit_range,
                                                   direction[2] * hit_range}};
                            const int actual_group = integer(hurt->payload[1]);
                            for (unsigned candidate = 0; candidate < 3u; ++candidate) {
                                if (candidate == pose.resolver_mode % 3u)
                                    continue;
                                const int vidx = resolver_runtime::variant_index(pose, std::uint8_t(candidate));
                                if (vidx < 0)
                                    continue;
                                const auto& matrices = record.state.record.alternatives[vidx].matrices;
                                bool valid = true;
                                bool matched = false;
                                float nearest = std::numeric_limits<float>::infinity();
                                int nearest_group = -1;
                                for (std::size_t bi = 0; bi < hit_boxes.size(); ++bi) {
                                    const auto& box = hit_boxes[bi];
                                    auto matrix = matrices[bi];
                                    if (!(box.radius > 0.0f))
                                        matrix = compose(matrix, hitbox_rotation(box.rotation, runtime.trigonometry));
                                    if (!resolver_runtime::valid_hitbox_matrix(matrix)) {
                                        valid = false;
                                        break;
                                    }
                                    RageTrace trace{};
                                    if (runtime.engine.clip_hitbox(hit_ray, box, matrix, trace) < 0)
                                        continue;
                                    const float frac = trace.start_solid ? 0.0f : trace.fraction;
                                    if (std::isfinite(frac) && frac >= 0.0f && frac <= 1.0f && frac < nearest) {
                                        nearest = frac;
                                        nearest_group = box.hitgroup;
                                    }
                                }
                                if (valid) {
                                    hit_valid_mask |= 1u << candidate;
                                    matched = (nearest_group == actual_group);
                                    if (matched)
                                        hit_matched_mask |= 1u << candidate;
                                }
                            }
                        }
                    }
                    const auto shot_key =
                        rage::ResolverFeedbackGuard::key(record.words[1], record.words[5]);
                    const auto shot_identity = feedback_identity(target, record);
                    const ResolverPlayerId shot_player_id{
                        shot_identity.target, shot_identity.handle, shot_identity.generation};
                    const auto shot_phase = state.resolver_feedback.shot_phase(shot_key).value_or(
                        target.resolver_state.phase_for_tick(shot_player_id, pose.simulation_tick));
                    target.resolver_state.on_hit(
                        shot_player_id, pose.resolver_index, shot_phase, pose.resolver_mode,
                        hit_valid_mask, hit_matched_mask,
                        target.resolver_state.is_jittering(shot_player_id) ||
                            target.yaw_sequence.any_jitter());
                }
            }
            const auto decision = check.rejection ? "hurt_skipped" : check.history_only ? "hurt_recorded" : "hurt_applied";
            const auto reason = check.rejection ? check.rejection : check.history_only ? check.history_only : "ok";
            log_resolver_decision(state, runtime, shot, decision, reason, check.attempt, check.health);
        } else if (!(shot.flags() & 0x20U) && relevant_death(shot) && !last_impact) {
            rage::MissDiagnostics death_diag{};
            death_diag.stage = rage::MissDiagStage::death_before_impact;
            death_diag.target_died_same_tick = target_death(shot);
            log_resolver_decision(state, runtime, shot, "skipped", "death_without_impact",
                                  -1, -1, nullptr,
                                  death_diag.target_died_same_tick
                                      ? "target died before bullet_impact"
                                      : "local death before bullet_impact");
            notify_miss(state, shot, 0, runtime, false, false, {}, death_diag);
        } else if (!(shot.flags() & 0x20U)) {
            rage::ShotOriginLog origin_log;
            if (state.shot_log.enabled()) {
                origin_log = rage::measure_shot_origins(saved_origin,
                    matched_packet ? &snapshot.origin : nullptr, impact_origin_used ? &origin : nullptr,
                    packet_origin_used, has_snapshot && !matched_packet);
            }
            const bool valid_impacts = first_impact && last_impact &&
                (first_impact == last_impact ||
                 length(difference(origin, saved_origin)) <= rage::shot_origin_mismatch_threshold);
            float dir_delta_sq = std::numeric_limits<float>::infinity();
            float dir_delta_deg = -1.0f;
            if (direction_argument && has_snapshot) {
                dir_delta_sq = distance_squared_zyx(difference(direction, snapshot.direction));
                if (std::isfinite(dir_delta_sq) && dir_delta_sq >= 0.0f) {
                    const float chord = std::sqrt(dir_delta_sq);
                    dir_delta_deg = float(2.0 * std::asin(std::clamp(double(chord) * 0.5, 0.0, 1.0)) *
                                          57.29577951308232);
                }
            }
            const bool dir_matches = direction_argument && has_snapshot && dir_delta_sq < 0.0001f;
            rage::MissDiagnostics ray_diag{};
            ray_diag.stage = rage::MissDiagStage::classified_ray;
            ray_diag.confirmed_impact = first_impact && last_impact;
            ray_diag.batch_isolated = belongs_to_batch;
            ray_diag.has_fire_packet = has_snapshot;
            ray_diag.matched_packet = matched_packet;
            ray_diag.target_died_same_tick = target_death(shot);
            ray_diag.any_hurt_in_batch = count_events(events::ShotEventKind::hurt) > 0;
            ray_diag.valid_impacts = valid_impacts;
            ray_diag.packet_origin_used = packet_origin_used;
            ray_diag.direction_matches_packet = dir_matches;
            ray_diag.direction_delta_deg = dir_delta_deg;
            ray_diag.origin_shift_units = length(difference(origin, saved_origin));
            classify_shot_ray_body(state, record, origin_argument, direction_argument, runtime,
                                   values, first_impact && last_impact, origin_log,
                                   matched_packet && !ray_diag.target_died_same_tick &&
                                       !ray_diag.any_hurt_in_batch && valid_impacts &&
                                       !packet_origin_used && dir_matches,
                                   last_impact ? length(difference(
                                       vector_words(last_impact->payload.data()), origin)) : 0.0f,
                                   ray_diag);
        }
        erase_shot(state, 0);
    }
    if (state.pending.empty())
        state.fire_snapshots.clear();
    else if (state.recent_position_count == 1) {
        ShotFeedbackRecord* candidate = nullptr;
        unsigned count = 0;
        for (auto& record : state.pending)
            if (ShotRecordView{record}.command() == runtime.engine.current_command()) {
                if (++count == 2)
                    break;
                candidate = &record;
            }
        if (count == 1 && candidate) {
            ShotRecordView shot{*candidate};
            if (!(shot.flags() & 0x20U) &&
                distance_squared_yxz(difference(state.recent_positions[1], shot.target_point())) <
                    3600.0f) {
                const auto entity = runtime.engine.entity_by_index(shot.target());
                if (entity.exists && entity.health < shot.target_health()) {
                    const auto local = runtime.engine.local_player();
                    if (local.weapon_handle != 0xffffffffU) {
                        const auto weapon = runtime.engine.entity_by_handle(local.weapon_handle);
                        if (weapon.exists &&
                            lagcomp::time_to_tick(weapon.simulation_time, values.interval()) >=
                                shot.shot_tick() &&
                            lagcomp::time_to_tick(entity.last_shot_time, values.interval()) ==
                                shot.shot_tick()) {
                            // Health deltas alone cannot identify this shot or its pose.
                            shot.flags() |= 0x20U;
                        }
                    }
                }
            }
        }
    }
    finish();
}

bool shot_record_expired(const ShotRecordView& shot, const client::PlayerState& target,
                         ShotFeedbackRuntime& runtime) {
    SnapshotFeedbackValues values{runtime};
    return shot_record_expired_body(shot, target, runtime, values);
}
bool shot_record_expired(const ShotRecordView& shot, const client::PlayerState& target,
                         ShotFeedbackRuntime& runtime, const rage::FeedbackEntityBindings& values) {
    return shot_record_expired_body(shot, target, runtime, values);
}
void classify_shot_ray(ShotFeedbackState& state, ShotFeedbackRecord& record,
                       const RageVector* origin, const RageVector* direction,
                       ShotFeedbackRuntime& runtime) {
    SnapshotFeedbackValues values{runtime};
    classify_shot_ray_body(state, record, origin, direction, runtime, values);
}
void classify_shot_ray(ShotFeedbackState& state, ShotFeedbackRecord& record,
                       const RageVector* origin, const RageVector* direction,
                       ShotFeedbackRuntime& runtime, const rage::FeedbackEntityBindings& values) {
    classify_shot_ray_body(state, record, origin, direction, runtime, values);
}
void reconcile_shot_feedback(ShotFeedbackState& state, ShotFeedbackRuntime& runtime) {
    SnapshotFeedbackValues values{runtime};
    reconcile_shot_feedback_body(state, runtime, values);
}
void reconcile_shot_feedback(ShotFeedbackState& state, ShotFeedbackRuntime& runtime,
                             const rage::FeedbackEntityBindings& values) {
    reconcile_shot_feedback_body(state, runtime, values);
}
} // namespace skeet
