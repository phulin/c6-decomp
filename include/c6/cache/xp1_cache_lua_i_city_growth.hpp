#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP1::ICityGrowth
namespace GameCore::Cache::Lua::XP1 {
class ICityGrowth : public GameCore::Cache::Lua::ICityGrowth {
public:
    // XP2 declaration 0x280deb0
    ICityGrowth();
    // XP2 declaration 0x280ddd0
    static void Register(lua_State * L);
    // XP2 declaration 0x280de40
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
protected:
    // XP2 declaration 0x280ded0
    static int32 lGetLoyaltyGrowthModifier(lua_State * L);
    // XP2 declaration 0x280dee0
    static int32 lGetAmenitiesFromGovernors(lua_State * L);
};
}
#endif // XP2 scaffold
