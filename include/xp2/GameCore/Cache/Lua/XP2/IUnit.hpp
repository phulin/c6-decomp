#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/Lua/IUnit.hpp"

namespace xp2::GameCore::Cache::Lua::XP2 {

class IUnit : public GameCore::Cache::Lua::IUnit {
public:
    // XP2 declaration 0x2814590
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2814600
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2814670
    // DWARF: static int32 lGetRockBand(lua_State * L);
    static int32_t lGetRockBand(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x28146a0
    // DWARF: static int32 lGetUpgradeResourceCost(lua_State * L);
    static int32_t lGetUpgradeResourceCost(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x28146f0
    IUnit();
};

} // namespace xp2::GameCore::Cache::Lua::XP2
