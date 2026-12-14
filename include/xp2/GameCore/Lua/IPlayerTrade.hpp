#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Lua {

class IPlayerTrade : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Lua::IPlayerTrade, GameCore::Player::Trade">> {
public:
    // XP2 declaration 0x2cd6230
    static const char * GetTypeName();
    // XP2 declaration 0x2cdd8f0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdd960
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdd970
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
    // XP2 declaration 0x2cdd9e0
    IPlayerTrade();
protected:
    // XP2 declaration 0x2cdda00
    // DWARF: static int32 lCountOutgoingRoutes(lua_State * L);
    static int32_t lCountOutgoingRoutes(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdda10
    // DWARF: static int32 lGetOutgoingRouteCapacity(lua_State * L);
    static int32_t lGetOutgoingRouteCapacity(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
