#pragma once
#include "types.h"
namespace recovered {
struct VmpContext; // UNSURE: unknown layout. No inferred slots.
constexpr VA32 g_vm_or_lua_ctx = 0x50fe2ac8; // UNSURE: outside the image
static_assert(g_vm_or_lua_ctx >= dump_base + dump_bytes);
}
