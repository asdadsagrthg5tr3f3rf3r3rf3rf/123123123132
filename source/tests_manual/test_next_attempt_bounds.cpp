#include "skeet/resolver_runtime/next_attempt.hpp"
#include <cassert>
#include <array>
using namespace skeet;
using namespace skeet::resolver_runtime;
struct Ctx { std::array<AttemptTarget, 65> targets{}; int calls=0; float hit_x=10000.f; const void* seen[80]{}; };
AttemptTarget* lookup(void* p, std::uint32_t id) { return id<65 ? &static_cast<Ctx*>(p)->targets[id] : nullptr; }
float convert(void*, const void*,std::uint32_t,float) { return 2.0f; }
int clip(void* p,const RageRay& ray, const RageScanHitbox& box,RageTrace&) { auto& c=*static_cast<Ctx*>(p); c.seen[c.calls++]=box.engine_hitbox; return box.transform.rows[1][3] < 2 && c.hit_x >= ray.start[0] && c.hit_x <= ray.start[0]+ray.delta[0] ? 0 : -1; }
int main(){
 Ctx ctx; float a=0,b=0; auto& A=ctx.targets[3];auto& B=ctx.targets[7];
 A.animation_adjustment=&a; B.animation_adjustment=&b; A.studio_model=&ctx; B.studio_model=&ctx;
 A.hitbox_set=B.hitbox_set=true; A.hitbox_count=2; B.hitbox_count=19;
 int descriptors[19]{};for(int i=0;i<19;++i) {A.hitboxes[i]=&descriptors[i];B.hitboxes[i]=&descriptors[i];}
 AttemptEngine engine{&ctx,lookup,convert,{&ctx,clip}}; lagcomp::LagRecord record{}; AttemptOwner owner{9.9f,9.9f};
 AttemptShot shot{record,0,0,3,100}; record.header.resolver_index=0;
 choose_next_resolver_attempt(owner,shot,10,true,nullptr,nullptr,engine);
 assert(a==2 && b==0); // Only player A's animation state changes.
 choose_next_resolver_attempt({0, 9.0f},shot,10,true,nullptr,nullptr,engine);
 assert(a==2 && b==0);
 record.header.flags = 0x80;
 for (auto& alternative : record.alternatives)
     for (auto& matrix : alternative.matrices)
         matrix.rows[0][0] = matrix.rows[1][1] = matrix.rows[2][2] = 1;
 record.header.resolver_index=1; RageVector origin{},direction{1,0,0}; ctx.calls=0;
 auto next=choose_next_resolver_attempt(owner,shot,10,true,&origin,&direction,engine);
 assert(next==1 && ctx.calls==4 && ctx.seen[0]==&descriptors[0] && ctx.seen[1]==&descriptors[1]);
 A.hitboxes[1]=nullptr;ctx.calls=0; choose_next_resolver_attempt(owner,shot,10,true,&origin,&direction,engine);assert(ctx.calls==0); A.hitboxes[1]=&descriptors[1];
 A.hitbox_count=0;ctx.calls=0; choose_next_resolver_attempt(owner,shot,10,true,&origin,&direction,engine);assert(ctx.calls==0);
 A.hitbox_count=100;ctx.calls=0; choose_next_resolver_attempt(owner,shot,10,true,&origin,&direction,engine);assert(ctx.calls==0);
 A.hitbox_count = 1;
 ctx.hit_x = 101;
 assert(choose_next_resolver_attempt(owner,shot,10,true,&origin,&direction,engine)==1);
 ctx.hit_x = 99;
 record.alternatives[0].matrices[0].rows[1][3] = 2;
 assert(choose_next_resolver_attempt(owner,shot,10,true,&origin,&direction,engine)==2);
 shot.head_index = 0;
 shot.shot_flags = 1;
 record.matrices = record.alternatives[1].matrices;
 assert(saved_head_displacement(shot, 1) == 0.f);
 assert(saved_head_displacement(shot, 2) == 2.f);
 assert(choose_next_resolver_attempt(owner,shot,10,true,&origin,&direction,engine)==2);
 record.alternatives[0].matrices[0].rows[1][3] = 0;
 assert(choose_next_resolver_attempt(owner,shot,10,true,&origin,&direction,engine)==0);
 record.alternatives[2].matrices[0].rows[1][3] = 3;
 record.alternatives[0].matrices[0].rows[1][3] = 4;
 shot.scores[2] = 2;
 assert(choose_next_resolver_attempt(owner,shot,10,true,&origin,&direction,engine)==2);
 record.header.resolver_mode = 255;
 assert(choose_next_resolver_attempt(owner,shot,10,true,&origin,&direction,engine)==2);
 record.alternatives[0].matrices[0] = {};
 assert(choose_next_resolver_attempt(owner,shot,10,true,&origin,&direction,engine)==1);
}
