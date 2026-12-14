#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ICity.hpp"

namespace xp2::GameCore::Lua::XP1 {

class ICity : public GameCore::Lua::ICity {
public:
    // XP2 declaration 0x2ce9f60
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce9fd0
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2cea010
    // DWARF: static int32 lChangeLoyalty(lua_State * L);
    static int32_t lChangeLoyalty(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cea070
    ICity();
};

} // namespace xp2::GameCore::Lua::XP1
