#include "../../../headers/types.h"
namespace recovered {
// Offline evidence, not a network API. Zero is a count, never an address.
// FUN_415890c0 (orig @ 0x415890c0)
// FUN_415ecc45 (orig @ 0x415ecc45)
struct RouteEvidence { const char* path; int get_status; unsigned ws_hits; };
constexpr RouteEvidence observations[] = {
    {"/api/config", 404, 0},
    {"/api/getavatar", 200, 0},
    {"/api/sendlog", 404, 0},
};
static_assert(sizeof(observations) / sizeof(*observations) == 3);
}

// UNSURE: addresses below are string-record owners, not verified handlers.
// VA -> name -> status
// 0x415890c0 -> observations[1] -> partial
// 0x415ecc45 -> observations[2] -> partial
