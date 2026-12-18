#pragma once
#include "structs.h"
#if defined(_WIN32) && (defined(_M_IX86) || defined(__i386__))
#define SDK_CALL __thiscall
#else
#define SDK_CALL /* analysis host only */
#endif
// No verified PE export names, ordinals or prototypes.
// UNSURE: SDK method signatures projected onto the dumped x86 image.
// Instantiate with std::string, std::string_view and nlohmann::json from
// the matching MSVC build only. This template declares no PE exports.
namespace recovered {
template<class String, class View, class Json>
class Requestor {
public:
    virtual void SDK_CALL MakeRequest(String&, View, int, int) = 0; // UNSURE
    virtual void SDK_CALL GetSerial(String&, Json&) = 0; // UNSURE
    virtual void SDK_CALL fn2() = 0; // UNSURE
    virtual void SDK_CALL fn3() = 0; // UNSURE
    virtual void SDK_CALL QueryLuaLibrary(String&, View) = 0; // UNSURE
};
}

#undef SDK_CALL
