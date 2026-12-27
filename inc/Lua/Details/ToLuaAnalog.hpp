#pragma once

#include "Libraries.hpp"

namespace Lua::Details {

template<class TLuaAnalog>
struct ToLuaAnalog {
    static TLuaAnalog Convert(char &);
    // XP2 declaration 0x2775860
    // XP2 declaration 0x2775970
    // XP2 declaration 0x2775aa0
    // XP2 declaration 0x2779c50
    // XP2 declaration 0x277ef50
    // XP2 declaration 0x27862b0
    // XP2 declaration 0x27865b0
    // XP2 declaration 0x27866b0
    // XP2 declaration 0x278b9e0
    // XP2 declaration 0x2796f10
    // XP2 declaration 0x27acd80
    // XP2 declaration 0x27babd0
    // XP2 declaration 0x27bacd0
    // XP2 declaration 0x2cbec70
    template<class MethodT0>
    static MethodT0 & Convert(MethodT0 & arg);
};

} // namespace Lua::Details
