#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Lua/IUnit.hpp"

namespace GameCore::Cache::Lua::XP2 {

class IUnit : public GameCore::Cache::Lua::IUnit {
public:
    // XP2 declaration 0x2814590
    static void Register(lua_State * L);
    // XP2 declaration 0x2814600
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2814670
    static int32_t lGetRockBand(lua_State * L);
    // XP2 declaration 0x28146a0
    static int32_t lGetUpgradeResourceCost(lua_State * L);
public:
    // XP2 declaration 0x28146f0
    IUnit();
};

} // namespace GameCore::Cache::Lua::XP2
