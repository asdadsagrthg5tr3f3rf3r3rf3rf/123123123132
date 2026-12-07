#include "skeet/rage/shot_feedback.hpp"
#include "skeet/rage/settings.hpp"
#include "skeet/misc/logs.hpp"
#include <cassert>
#include <bit>
#include <cmath>
#include <cstdlib>
#include <cstdio>
using namespace skeet;
namespace skeet::script {
int dispatch_aim_hit(Bridge&,const AimShot&,std::int32_t,std::int32_t,std::int32_t){return 0;}
int dispatch_aim_miss(Bridge&,const AimShot&,std::uint32_t){return 0;}
}
namespace skeet::rage { void log_spread_miss(const ShotLogSettings&,misc::NormalLog&){} }
static std::string resolver_line, ray_line, damage_line, selection_line;
namespace skeet::misc {
void NormalLog::console_format(const char* fmt, ...) {
    char text[1024];
    std::va_list args;
    va_start(args, fmt);
    std::vsnprintf(text, sizeof text, fmt, args);
    va_end(args);
    resolver_line = text;
    if (resolver_line.find("event=pose_selection") != std::string::npos) selection_line = text;
    if (resolver_line.find("event=damage_paths") != std::string::npos) damage_line = text;
    if (resolver_line.find("event=hitgroup_rays") != std::string::npos) ray_line = text;
}
}


namespace skeet::misc {void NormalLog::write(std::string_view) {}}
bool blocked = false;
namespace skeet {
std::int32_t trace_ballistic_bullet(BallisticEngine&,BallisticEntity,const BallisticVector&,const BallisticVector& end,const BallisticFilter&,BallisticQuery& q){q.trace.end=end;q.damage=blocked ? 0.f : 20.f;return blocked ? 0 : 20;}
}
struct Ball: BallisticEngine {
 int filter_type(const BallisticFilter&)override{return 0;} void bind_source(const BallisticFilter&,BallisticEntity)override{} void bind_last_hit(const BallisticFilter&,BallisticEntity)override{}
 bool accepts(const BallisticFilter&,BallisticEntity,std::uint32_t)override{return false;} std::uint32_t point_contents(const BallisticVector&,std::uint32_t,bool)override{return 0;}
 void trace_ray(const BallisticTraceRequest&,BallisticTrace&)override{} void clip_ray_to_entity(const BallisticRay&,std::uint32_t,BallisticEntity,BallisticTrace&)override{}
 PenetrationSurface surface(std::int16_t)override{return {};} BallisticEntity entity(int)override{return 0;} int maximum_clients()override{return 64;}
 BallisticEntityInfo entity_info(BallisticEntity)override{return {};} BallisticEntityInfo clip_entity_info(BallisticEntity)override{return {};}
 BallisticBreakableInfo breakable_info(BallisticEntity)override{return {};} BallisticModelInfo model_info(int)override{return {};}
 std::uint8_t damage_mode(BallisticEntity)override{return 0;} void set_damage_mode(BallisticEntity,std::uint8_t)override{}
 bool has_engine_breakable_callback()override{return false;} bool engine_breakable(BallisticEntity)override{return false;} BallisticRules rules()override{return {};}
};
struct Engine: ShotFeedbackEngine {
 int player_health = 100;
 unsigned player_handle = 22;
 int current_command()override{return 100;} int local_player_index()override{return 1;} float engine_time()override{return 10;}
 ShotFeedbackEntity local_player()override{return {};} ShotFeedbackEntity entity_by_index(int)override{ShotFeedbackEntity e; e.exists=true;e.health=player_health;e.player_handle=player_handle;return e;}
 ShotFeedbackEntity entity_by_handle(std::uint32_t id)override{ShotFeedbackEntity r;r.exists=true;if(id==99)r.life_id=8;r.hidden=false;return r;}
 std::span<const RageLocalHitbox> hitboxes(int,int)override{
     static RageLocalHitbox boxes[]{{1,{},{},{},1,nullptr}, {2,{},{},{},1,nullptr}};
     return boxes;
 }
 int clip_hitbox(const RageRay& ray,const RageLocalHitbox& box,const Matrix3x4&,RageTrace& trace)override{
     const bool closest = (ray.delta[1] > 0 && ray.start[0] < 5) == (box.hitgroup == 1);
     trace.fraction = closest ? 0.25f : 0.75f;
     return 0;
 }
};
void* alloc(void*,std::uint32_t,std::size_t n){return std::calloc(1,n+32768);} unsigned char dealloc(void*,std::uint32_t,void*p){std::free(p);return 1;}
ShotFeedbackRecord shot(int target,int id){ ShotFeedbackRecord r{}; r.words[0]=0x100; r.words[3]=20; r.words[4]=std::bit_cast<unsigned>(10.f);r.words[5]=id;r.words[7]=0xffffffff; r.words[8]=0xffffffff; r.words[14]=11;r.words[15]=22;r.state.words[1]=target;r.state.record.header.resolver_index=1;r.state.record.header.resolver_mode=1; return r;}
events::ShotEvent fire(unsigned w=11){events::ShotEvent e{};e.kind=events::ShotEventKind::fire;e.payload[0]=w;return e;}
events::ShotEvent hurt(unsigned t){events::ShotEvent e{};e.kind=events::ShotEventKind::hurt;e.payload[0]=t;e.payload[1]=1;e.payload[2]=42;e.payload[3]=22;return e;}
events::ShotEvent death(unsigned t){events::ShotEvent e{};e.kind=events::ShotEventKind::death;e.payload[0]=t;return e;}
events::ShotEvent impact(){events::ShotEvent e{};e.kind=events::ShotEventKind::impact;e.payload[0]=std::bit_cast<unsigned>(100.f);return e;}
int main(){
 events::StandaloneEventNameStorage names;script::Bridge bridge(names.storage()); ShotFeedbackState s(bridge); Ball b;Engine e;
 engine::JobMemory mem{alloc,dealloc,reinterpret_cast<void*>(1),nullptr};client::PlayerStateCache cache(mem);players::State players{};misc::NormalLog log{};RageTrigonometry trig{std::sin,std::cos};resolver_runtime::AttemptEngine ae{};
 ShotFeedbackRuntime rt{b,e,ae,trig,cache,players,log};rt.now=10;rt.interval=1.f/64;rt.receive_interval=1.f/64;rt.update_rate=64;rt.interpolation_ratio=1;s.events.enabled=true;
 auto* a = cache.get(2);
 a->history_continuity.observe(1000, 22, 100, 100, rt.interval, {});
 auto begin = [&](int id) {
     rt.now = 10;
     s.notices.clear();
     a->native.resolver_index = 1;
     a->native.resolver_slots[1].attempt = 1;
     players.records[2].adjustments.correction_active = 0;
     auto r = shot(2,id);
     r.words[1] = r.words[3];
     r.words[29] = std::bit_cast<unsigned>(200.f);
     r.state.words[12] = 1;
     r.state.record.header.flags = 4;
     s.pending = {r};
     QueuedShotFireSnapshot packet{};
     packet.marker = 20;
     packet.direction = {1,0,0};
     packet.log_key = FireSnapshotLogKey{20,unsigned(id)};
     s.fire_snapshots = {packet};
     s.resolver_feedback.capture(rage::ResolverFeedbackGuard::key(20,id),
         {2,22,a->history_continuity.generation,0,1,1});
     s.events.feedback = {fire()};
 };
 auto run = [&] { reconcile_shot_feedback(s,rt); };
 auto unchanged = [&] {
     assert(!players.records[2].adjustments.correction_active);
     assert(a->native.resolver_slots[1].attempt == 1);
 };
 for (int id=1; id<=4; ++id) {
     begin(id);
     run();
     assert(s.notices.empty() && s.pending.size()==1);
     rt.now=10.1f;
     s.events.feedback.push_back(impact());
     run();
     unchanged();
     if (id==2) s.events.feedback.push_back(hurt(3));
     if (id==3) s.events.feedback.push_back(impact());
     blocked = id==4;
     rt.now=10.5f;
     run();
     assert(s.pending.empty() && s.notices.size()==1);
     if (id==1) {
         assert(players.records[2].adjustments.correction_active);
         assert(a->native.resolver_slots[1].attempt==2);
     } else unchanged();
 }
 blocked = false;
 begin(5);
 s.pending.push_back(shot(3,6));
 s.events.feedback = {fire(),impact(),fire(),impact()};
 run();
 unchanged();
 assert(s.pending.empty());
 begin(7);
 run();
 s.events.feedback.push_back(hurt(2));
 run();
 assert(s.notices.size()==1 && s.notices.front().kind==ShotFeedbackNoticeKind::hit);
 begin(8);
 s.events.feedback = {fire(99)};
 run();
 s.events.feedback = {fire(),impact()};
 run();
 rt.now=11;
 run();
 unchanged();
 begin(9);
 s.events.feedback.push_back(impact());
 run();
 auto second = shot(3,10);
 second.words[1] = second.words[3] = 21;
 s.pending.push_back(second);
 QueuedShotFireSnapshot packet{};
 packet.marker = 21;
 packet.log_key = FireSnapshotLogKey{21,10};
 s.fire_snapshots.push_back(packet);
 run();
 assert(s.notices.empty() && s.pending.size()==2);
 s.events.feedback.push_back(hurt(2));
 run();
 assert(s.notices.size()==1 && s.notices.front().kind==ShotFeedbackNoticeKind::hit);
 assert(s.pending.size()==1 && s.pending.front().words[5]==10);
 assert(s.fire_snapshots.size()==1 && s.fire_snapshots.front().marker==21);
 for (int victim : {1, 2}) {
     begin(11 + victim);
     s.events.feedback = {fire(), impact(), death(victim)};
     run();
     assert(s.notices.empty());
     rt.now = 10.5f;
     run();
     assert(s.notices.size() == 1 && s.notices.front().reason != 3);
     unchanged();
 }
 begin(15);
 s.events.feedback = {fire(), death(2)};
 run();
 assert(s.notices.empty());
 s.events.feedback.push_back(hurt(2));
 run();
 assert(s.notices.size() == 1 && s.notices.front().kind == ShotFeedbackNoticeKind::hit);
 begin(16);
 s.events.feedback = {fire(), death(3)};
 run();
 assert(s.notices.empty());
 begin(17);
 s.pending.front().words[0] = 0;
 s.pending.front().words[7] = 99;
 s.pending.front().words[8] = 7;
 s.events.feedback = {fire(),hurt(2),death(2)};
 run();
 assert(s.notices.size()==1 && s.notices.front().kind==ShotFeedbackNoticeKind::hit);
 begin(18);
 s.pending.front().words[0] = 0;
 s.pending.front().words[7] = 99;
 s.pending.front().words[8] = 7;
 s.events.feedback.clear();
 run();
 assert(s.notices.size()==1 && s.notices.front().reason==4);
 begin(19);
 s.events.feedback = {death(1)};
 run();
 assert(s.notices.empty());
 rt.now=10.5f;
 run();
 assert(s.notices.size()==1 && s.notices.front().reason==3);
 begin(20);
 s.events.feedback = {fire(), death(1)};
 run();
 assert(s.notices.empty());
 rt.now = 10.5f;
 run();
 assert(s.notices.size()==1 && s.notices.front().reason==0);
 unchanged();
 assert(resolver_line.empty());
 StandaloneConfigRegistries config;
 BooleanConfig damage_log{};
 initialize_boolean_config(config.descriptors, damage_log, 0x0CE14F5Au);
 damage_log.value = 1;
 s.shot_log.configuration = &config;
 begin(21);
 e.player_health = 38;
 s.events.feedback = {fire(), hurt(2)};
 run();
 assert(s.notices.size()==1 && s.notices.front().kind==ShotFeedbackNoticeKind::hit);
 assert(resolver_line.find("decision=hurt_applied guard=ok guard_hp=38 index_hp=38") != std::string::npos);
 begin(22);
 e.player_health = 100;
 s.events.feedback = {fire(), impact()};
 run();
 rt.now = 10.5f;
 run();
 assert(resolver_line.find("decision=miss_applied") != std::string::npos);
 assert(resolver_line.find("shot_attempt=1 current_attempt=2") != std::string::npos);
 begin(23);
 e.player_handle = 24;
 s.events.feedback = {fire(), hurt(2)};
 run();
 assert(resolver_line.find("guard=player_handle_changed") != std::string::npos);
 begin(24);
 e.player_handle = 22;
 s.events.feedback = {death(1)};
 run();
 assert(s.notices.empty());
 rt.now = 10.1f;
 s.begin_incoming_tick();
 assert(s.events.feedback.size() == 1);
 s.events.feedback.push_back(fire());
 s.events.feedback.push_back(impact());
 run();
 assert(s.notices.empty());
 s.begin_incoming_tick();
 assert(s.events.feedback.size() == 3);
 s.events.feedback.push_back(hurt(2));
 run();
 assert(s.notices.size()==1 && s.notices.front().kind==ShotFeedbackNoticeKind::hit);
 assert(rage::format_missed_shot({}, 3, 0, false).starts_with("Shot outcome unknown"));
 begin(25);
 e.player_health = 27;
 s.pending.front().state.words[4] = std::bit_cast<unsigned>(100.f);
 s.events.feedback = {fire(), impact(), hurt(2)};
 s.events.feedback.back().payload[1] = 2;
 run();
 assert(s.notices.size()==1 && s.notices.front().kind==ShotFeedbackNoticeKind::hit);
 assert(s.notices.front().hitgroup==2);
 assert(resolver_line.find("decision=hurt_skipped guard=hitgroup_mismatch") != std::string::npos);
 unchanged();
 assert(ray_line.find("aim=hit aim_box=0 aim_group=1 aim_dist=25.00") != std::string::npos);
 assert(ray_line.find("impact=hit impact_box=1 impact_group=2 impact_dist=25.00") != std::string::npos);
 assert(ray_line.find("saved_origin_group=2 origin_shift=0.000 angle_deg=90.000") != std::string::npos);
 begin(26);
 ray_line.clear();
 s.events.feedback = {fire(), hurt(2)};
 s.events.feedback.back().payload[1] = 2;
 run();
 assert(ray_line.find("impact=unavailable") != std::string::npos);
 assert(ray_line.find("angle_deg=-1.000") != std::string::npos);
 begin(27);
 auto& record = s.pending.front();
 record.state.words[4] = std::bit_cast<unsigned>(100.f);
 record.state.words[10] = 147;
 record.words[30] = std::bit_cast<unsigned>(0.98f);
 record.words[31] = std::bit_cast<unsigned>(1.f);
 record.words[32] = std::bit_cast<unsigned>(80.f);
 record.words[33] = 1;
 rage::ShotLogSnapshot logged{};
 logged.command = 20;
 logged.id = 27;
 logged.target = 2;
 logged.target_armor = 100;
 logged.target_helmet = 1;
 s.shot_log.add(logged);
 s.events.feedback = {fire(), impact(), hurt(2)};
 s.events.feedback[1].payload = {0, std::bit_cast<unsigned>(100.f), 0};
 run();
 assert(damage_line.find("predicted=147 hurt_damage=42 group=1") != std::string::npos);
 assert(damage_line.find("impact_replay=reached impact_surfaces=0 impact_raw=20.00") != std::string::npos);
 assert(damage_line.find("saved_armor=100 saved_helmet=1 aim_per_pellet=40 impact_per_pellet=40") != std::string::npos);
 assert(resolver_line.find("decision=hurt_applied") != std::string::npos);
 assert(damage_line.find("comparison=impact_damage_differs") != std::string::npos);
 begin(28);
 s.pending.front().state.words[4] = std::bit_cast<unsigned>(100.f);
 s.events.feedback = {fire(), impact(), impact(), hurt(2)};
 s.events.feedback[1].payload = {std::bit_cast<unsigned>(10.f), std::bit_cast<unsigned>(20.f), 0};
 s.events.feedback[2].payload = {std::bit_cast<unsigned>(10.f), std::bit_cast<unsigned>(100.f), 0};
 s.events.feedback.back().payload[1] = 2;
 run();
 assert(ray_line.find("saved_origin_group=1 origin_shift=10.000 angle_deg=0.000 comparison=origin_shift_required") != std::string::npos);
 begin(29);
 a->native.resolver_slots[1].attempt = 2;
 const auto before = a->attempt_confidence.outcomes[1][1];
 s.events.feedback = {fire(), impact()};
 run();
 rt.now = 10.5f;
 run();
 assert(resolver_line.find("decision=miss_recorded guard=active_attempt_changed") != std::string::npos);
 assert(a->native.resolver_slots[1].attempt == 2);
 assert(!players.records[2].adjustments.correction_active);
 assert(a->attempt_confidence.outcomes[1][1].misses == before.misses + 1);
 run();
 assert(a->attempt_confidence.outcomes[1][1].misses == before.misses + 1);
 begin(30);
 a->native.resolver_slots[1].attempt = 2;
 s.events.feedback = {fire(), hurt(2)};
 run();
 assert(resolver_line.find("decision=hurt_recorded guard=active_attempt_changed") != std::string::npos);
 assert(a->native.resolver_slots[1].attempt == 2);
 assert(a->attempt_confidence.outcomes[1][1].hits == before.hits + 1);
 begin(31);
 a->native.resolver_index = 2;
 s.events.feedback = {fire(), hurt(2)};
 run();
 assert(resolver_line.find("decision=hurt_recorded guard=active_mode_changed") != std::string::npos);
 begin(32);
 const auto key = rage::ResolverFeedbackGuard::key(20,33);
 rage::ResolverShotIdentity newer{2,22,a->history_continuity.generation,0,1,1};
 s.resolver_feedback.capture(key, newer);
 assert(s.resolver_feedback.consume(key, newer));
 s.events.feedback = {fire(), impact()};
 run();
 rt.now = 10.5f;
 run();
 assert(resolver_line.find("decision=miss_recorded guard=superseded") != std::string::npos);
 unchanged();
 begin(34);
 auto& pose = s.pending.front().state.record;
 pose.header.flags |= 0x80;
 for (auto& matrix : pose.matrices)
     matrix.rows[0][0] = matrix.rows[1][1] = matrix.rows[2][2] = 1.f;
 for (auto& variant : pose.alternatives) variant.matrices = pose.matrices;
 pose.alternatives[1].matrices[0].rows[2][3] = 3.f;
 auto historical = pose;
 a->history.records[0] = &historical;
 a->history.count = 1;
 ae.lookup_handle = [](void*, std::uint32_t) -> resolver_runtime::AttemptTarget* { return nullptr; };
 assert(s.resolver_feedback.replace(rage::ResolverFeedbackGuard::key(20,34), newer, 0));
 s.events.feedback = {fire(), impact()};
 run();
 rt.now = 10.5f;
 run();
 assert(a->native.resolver_slots[1].attempt == 0);
 assert(historical.header.resolver_mode == 0 && historical.matrices[0].rows[2][3] == 3.f);
 assert(selection_line.find("old_attempt=1 new_attempt=0 old_variant=2 new_variant=1 "
                            "saved_head_delta=3.000 history_updated=1") != std::string::npos);
 begin(35);
 auto& follow = s.pending.front().state.record;
 follow = historical;
 follow.alternatives[2].matrices[0].rows[2][3] = 4.f;
 historical = follow;
 a->native.resolver_slots[1].attempt = 0;
 auto next_identity = newer;
 next_identity.attempt = 0;
 assert(s.resolver_feedback.replace(rage::ResolverFeedbackGuard::key(20,35), next_identity, 0));
 s.events.feedback = {fire(), impact()};
 run();
 rt.now = 10.5f;
 run();
 assert(a->native.resolver_slots[1].attempt != 0);
 assert(historical.header.resolver_mode == a->native.resolver_slots[1].attempt);
 assert(historical.matrices[0].rows[2][3] != 3.f);
 a->history = {};
 puts("real_queue PASS");
}
