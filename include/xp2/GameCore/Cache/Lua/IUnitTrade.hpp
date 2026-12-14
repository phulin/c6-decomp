#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IUnitTrade : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade">> {
public:
    // XP2 declaration 0x27af6d0
    static const char * GetTypeName();
    // XP2 declaration 0x27b4900
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b4970
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b4980
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x27b49f0
    // DWARF: static int32 lGetLastOriginTradeCityComponentID(lua_State * L);
    static int32_t lGetLastOriginTradeCityComponentID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b4a30
    // DWARF: static int32 lGetLastDestinationTradeCityComponentID(lua_State * L);
    static int32_t lGetLastDestinationTradeCityComponentID(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27b4a70
    IUnitTrade();
};

} // namespace xp2::GameCore::Cache::Lua
