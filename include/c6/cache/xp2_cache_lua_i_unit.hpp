#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP2::IUnit
namespace GameCore::Cache::Lua::XP2 {
class IUnit : public GameCore::Cache::Lua::IUnit {
public:
    // XP2 declaration 0x28146f0
    IUnit();
    // XP2 declaration 0x2814590
    static void Register(lua_State * L);
    // XP2 declaration 0x2814600
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
protected:
    // XP2 declaration 0x2814670
    static int32 lGetRockBand(lua_State * L);
    // XP2 declaration 0x28146a0
    static int32 lGetUpgradeResourceCost(lua_State * L);
};
}
#endif // XP2 scaffold
