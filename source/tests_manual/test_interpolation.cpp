#include "skeet/lagcomp/matrix_interpolation.hpp"
#include <cassert>
#include <cmath>
#include <bit>
using namespace skeet; using namespace skeet::lagcomp;
float sn(float x){return std::sin(x);} float cs(float x){return std::cos(x);} float ac(float x){return std::acos(x);} double at(double y,double x){return std::atan2(y,x);}
int main(){
 LagRecord older{},newer{},out{}; newer.header.simulation_tick=10;older.header.simulation_tick=8;newer.header.flags=4|0x80;out=newer;std::uint32_t flags=0;HistoryMatrixScratch scratch{};RotationMath math{sn,cs,ac,at};
 interpolate_history_record(out,newer,older,9.0f,1.0f,scratch,flags,math);
 assert(!(out.header.flags&4));assert(!(out.header.flags&0x80));assert(flags&0x10);
 older.header.flags = newer.header.flags;
 for (unsigned i = 0; i < 3; ++i) {
     older.alternatives[i].state[0] = std::bit_cast<unsigned>(10.f);
     newer.alternatives[i].state[0] = std::bit_cast<unsigned>(30.f);
     older.alternatives[i].state[1] = std::bit_cast<unsigned>(-30.f);
     newer.alternatives[i].state[1] = std::bit_cast<unsigned>(30.f);
 }
 out = newer;
 interpolate_history_record(out,newer,older,9.f,1.f,scratch,flags,math);
 assert(std::fabs(std::bit_cast<float>(out.alternatives[1].state[0])-20.f)<0.001f);
 assert(std::bit_cast<float>(out.alternatives[1].state[1])==0.f);
 newer.matrices[0].rows[1][3]=123.f;
 interpolate_history_record(out,newer,older,10.f,1.f,scratch,flags,math);
 assert(out.matrices[0].rows[1][3]==123.f);
}
