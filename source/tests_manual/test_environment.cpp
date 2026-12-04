#include "skeet/resolver_runtime/environment_score.hpp"
#include <cassert>
#include <bit>
#include <limits>
using namespace skeet; using namespace skeet::resolver_runtime;
int main() {
 lagcomp::LagRecord r{}; r.header.flags=0x80;
 for (auto& v : r.alternatives) {
  for (auto& m : v.matrices) { m.rows[0][0]=1; m.rows[1][1]=1; m.rows[2][2]=1; }
 }
 std::array<EnvironmentCapsule,2> boxes{{{0,{0,0,0},{0,0,1},1}, {1,{0,0,0},{0,0,1},1}}};
 RageVector d{1,0,0}, origin{0,0,0};
 assert(!score_pose_candidates_against_environment(r,boxes,d,origin,true).valid());
 r.alternatives[2].matrices[0].rows[1][3]=100;
 r.alternatives[2].matrices[1].rows[1][3]=100;
 r.alternatives[0].state[1]=std::bit_cast<unsigned>(-60.f);
 r.alternatives[2].state[1]=std::bit_cast<unsigned>(60.f);
 auto selected = score_pose_candidates_against_environment(r,boxes,d,origin,true);
 assert(selected.valid());
 auto scaled = score_pose_candidates_against_environment(r,boxes,{10,0,0},origin,true);
 assert(scaled.valid()); assert(scaled.pose_yaw == selected.pose_yaw && scaled.attempt == selected.attempt);
 assert(!score_pose_candidates_against_environment(r,boxes,{0,0,1},origin,true).valid());
 auto saved = boxes[0].maximum[0]; boxes[0].maximum[0]=std::numeric_limits<float>::quiet_NaN();
 assert(!score_pose_candidates_against_environment(r,boxes,d,origin,true).valid()); boxes[0].maximum[0]=saved;
 auto orig = r.alternatives[2].matrices[0].rows[2][3];
 r.alternatives[2].matrices[0].rows[2][3]=std::numeric_limits<float>::quiet_NaN();
 assert(!score_pose_candidates_against_environment(r,boxes,d,origin,true).valid());
 r.alternatives[2].matrices[0].rows[2][3]=orig;
 assert(!score_pose_candidates_against_environment(r,boxes,{0,0,0},origin,true).valid());
 r.alternatives[2].state[1] = std::bit_cast<unsigned>(std::numeric_limits<float>::quiet_NaN());
 assert(!score_pose_candidates_against_environment(r,boxes,d,origin,true).valid());
 boxes[0].matrix_index=19;
 assert(!score_pose_candidates_against_environment(r,boxes,d,origin,true).valid());
}
