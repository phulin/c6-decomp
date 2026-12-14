#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/IPlayerResources.hpp"

namespace xp2::GameCore::Lua::XP2 {

class IPlayerResources : public GameCore::Lua::IPlayerResources {
public:
    // XP2 declaration 0x2ceb9f0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ceba60
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2cebaa0
    // DWARF: static int32 lChangeResourceAmount(lua_State * L);
    static int32_t lChangeResourceAmount(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cebaf0
    IPlayerResources();
};

} // namespace xp2::GameCore::Lua::XP2
