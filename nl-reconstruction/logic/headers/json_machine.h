#pragma once
#include "types.h"
namespace recovered::json_machine {
enum Token : unsigned {
    True=1, False, Null, String, Unsigned, Signed, Real, OpenArray, OpenObject,
    CloseArray, CloseObject, Colon, Comma, Error, End, ExpectedValue
};
// Table index = current + 1 in unsigned 32-bit arithmetic.
// 0x41548fcc and 0x4157bd8c contain 127 entries each.
enum Action : unsigned { NumberStart=17, StringStart, MatchFalse, MatchNull, MatchTrue };
constexpr unsigned classify(uint32_t current) {
    switch (current) {
    case 0xffffffffu: case 0: return End;
    case '"': return StringStart;
    case ',': return Comma;
    case ':': return Colon;
    case '[': return OpenArray;
    case ']': return CloseArray;
    case '{': return OpenObject;
    case '}': return CloseObject;
    case 't': return MatchTrue;
    case 'f': return MatchFalse;
    case 'n': return MatchNull;
    case '-': return NumberStart;
    default:
        if (current >= '0' && current <= '9') return NumberStart;
        return Error;
    }
}
template<class Source>
unsigned scan(Source& s, uint32_t stringRoutine) {
    if (!s.bytesRead && !s.skipBom()) return s.fail(0x42178ab9u);
    for (;;) {
        s.skipWhitespace();
        if (!s.allowComments || s.current != '/') break;
        if (!s.skipComment()) return Error;
    }
    unsigned action = classify(s.current);
    switch (action) {
    case MatchTrue: return s.literal("true",4,True);
    case MatchFalse: return s.literal("false",5,False);
    case MatchNull: return s.literal("null",4,Null);
    case NumberStart: return s.number(); // 0x4154f590
    case StringStart: return s.string(stringRoutine);
    case Error: return s.fail(0x42178c58u);
    default: return action;
    }
}
// The original uses a packed stack. The adapter supplies the token source,
// storage and event sink. An array frame is true, an object frame false.
template<class State>
bool parse(State& s, bool filtered) {
    auto key = [&]() {
        if (s.token != String) return s.error(101,String);
        if (!s.key(filtered)) return false;
        s.token = s.next();
        if (s.token != Colon) return s.error(101,Colon);
        return true;
    };
    for (;;) {
        switch (s.token) {
        case True: case False: case Null: case String: case Unsigned: case Signed:
            if (!s.scalar(s.token,filtered)) return false;
            break;
        case Real:
            if (!s.finite()) return s.error(406,Real);
            if (!s.scalar(Real,filtered)) return false;
            break;
        case OpenArray: case OpenObject: {
            bool array = s.token == OpenArray;
            if (!s.begin(array,filtered)) return false;
            s.token = s.next();
            if (s.token == (array ? CloseArray : CloseObject)) {
                if (!s.finish(array,filtered)) return false;
                break;
            }
            if (!array) {
                if (!key()) return false;
                s.token = s.next();
            }
            s.push(array);
            continue;
        }
        case Error: return s.error(101,0);
        default: return s.error(101,ExpectedValue);
        }
        // One value is complete. Consume as many enclosing ends as possible.
        while (!s.empty()) {
            bool array = s.top();
            s.token = s.next();
            if (s.token == Comma) {
                s.token = s.next();
                if (!array) {
                    if (!key()) return false;
                    s.token = s.next();
                }
                break;
            }
            unsigned closing = array ? CloseArray : CloseObject;
            if (s.token != closing) return s.error(101,closing);
            if (!s.finish(array,filtered)) return false;
            s.pop();
        }
        if (s.empty()) return true;
    }
}
}
