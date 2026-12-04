#include "skeet/resolver_runtime/build.hpp"
#include "skeet/resolver_runtime/build_validation.hpp"
#include "skeet/lagcomp/extrapolated_record.hpp"
#include <cassert>
#include <cmath>
#include <limits>
using namespace skeet;
static int calls=0, fail_at=-1, selected=19;
namespace skeet::resolver_runtime {
std::array<SolvedPoseCandidate,3> calculate_pose_candidates(const PoseCandidateInputs&) noexcept {
 return {{{0,0,.1f,.2f},{1,1,.3f,.4f},{2,2,.5f,.6f}}};
}}
namespace skeet::animation {
std::int32_t build_resolver_hitbox_matrices(BoneBuildEntityState&,const BoneModelDescription&,const RageVector&,float,std::span<Matrix3x4> out,const BoneBuildEngineCallbacks&,const RageTrigonometry&) {
 int current=calls++; if(current==fail_at)return 0;
 for (auto& m:out){m={};for(int i=0;i<3;++i)m.rows[i][i]=1;} return 19;
}
bool build_bone_matrices(BoneBuildEntityState&,const BoneModelDescription&,const BoneMatrixBuildRequest&,std::span<Matrix3x4>,const BoneBuildEngineCallbacks&,const RageTrigonometry&) {return true;}
std::int32_t select_hitbox_bone_matrices(const BoneModelDescription&,std::span<const Matrix3x4>,std::span<Matrix3x4> out) noexcept {
 for(int i=0;i<selected && i<19;++i) {out[i]={}; for(int j=0;j<3;++j)out[i].rows[j][j]=1;}
 return selected;
}}
int main() {
 animation::BoneBuildEntityState entity{}; animation::BoneModelDescription model{};
 std::array<std::uint32_t,19> model_boxes{}; model.hitbox_bones=model_boxes;
 RageVector origin{}; std::array<float,24> poses{}; poses[7]=.7f;poses[11]=.8f;
 animation::BoneBuildEngineCallbacks cb{}; RageTrigonometry trig{};
 resolver_runtime::PoseCandidateBuildContext ctx{entity,model,origin,poses,cb,trig,false};
 resolver_runtime::PoseCandidateInputs in{}; lagcomp::LagRecord record{};
 for(int f=0;f<3;++f){calls=0;fail_at=f;record.header.flags=0x80; auto count=resolver_runtime::build_pose_candidate_matrices(record,in,ctx);assert(count==unsigned(f));assert(!(record.header.flags&0x80));assert(poses[7]==.7f&&poses[11]==.8f);}
 calls=0;fail_at=-1;record.header.flags=0; assert(resolver_runtime::build_pose_candidate_matrices(record,in,ctx)==3); assert(record.header.flags&0x80);
 std::array<Matrix3x4,256> scratch{};
 for(int count: {0,5,18}) {selected=count;record.header.flags=4|0x20;lagcomp::build_extrapolated_record_matrices(record,ctx,scratch);assert(!(record.header.flags&4));assert(record.header.flags&0x20);}
 selected=19;record.header.flags=0x20;lagcomp::build_extrapolated_record_matrices(record,ctx,scratch);assert(record.header.flags&4);assert(!(record.header.flags&0x20));
 record.matrices[0].rows[0][0]=std::numeric_limits<float>::quiet_NaN();assert(!resolver_runtime::complete_hitbox_matrices(19,record.matrices));
}
