#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP1::ICity
namespace GameCore::Cache::Lua::XP1 {
class ICity : public GameCore::Cache::Lua::ICity {
public:
    // XP2 declaration 0x280db30
    ICity();
    // XP2 declaration 0x280d800
    static void Register(lua_State * L);
    // XP2 declaration 0x280d870
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
protected:
    // XP2 declaration 0x280d940
    static int32 lGetCulturalIdentity(lua_State * L);
    // XP2 declaration 0x280d970
    static int32 lGetLoyaltyAdvice(lua_State * L);
    // XP2 declaration 0x280d9e0
    static int32 lGetAssignedGovernor(lua_State * L);
    // XP2 declaration 0x280da60
    static int32 lGetAllAssignedGovernors(lua_State * L);
};
}
#endif // XP2 scaffold
