#pragma once

#include "Libraries.hpp"

struct lua_State;

#include "GameCore/Cache/Lua/IUnit.hpp"
#include "int32.hpp"

namespace GameCore::Cache::Lua::XP2 {

class IUnit : public GameCore::Cache::Lua::IUnit {
public:
    // XP2 declaration 0x2814590
    static void Register(lua_State * L);
    // XP2 declaration 0x2814600
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2814670
    static int32 lGetRockBand(lua_State * L);
    // XP2 declaration 0x28146a0
    static int32 lGetUpgradeResourceCost(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP2
