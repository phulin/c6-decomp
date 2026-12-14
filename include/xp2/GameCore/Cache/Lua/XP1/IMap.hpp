#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/Lua/IMap.hpp"

namespace xp2::GameCore::Cache::Lua::XP1 {

class IMap : public GameCore::Cache::Lua::IMap {
public:
    // XP2 declaration 0x280e970
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x280e9e0
    // DWARF: virtual void RegisterMembers(lua_State * L);
    virtual void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x280ea00
    // DWARF: static int32 lGetContinentPlotsLoyalty(lua_State * L);
    static int32_t lGetContinentPlotsLoyalty(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x280ebf0
    IMap();
};

} // namespace xp2::GameCore::Cache::Lua::XP1
