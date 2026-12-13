#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP2::IPlayerCulture
namespace GameCore::Cache::Lua::XP2 {
class IPlayerCulture : public GameCore::Cache::Lua::XP1::IPlayerCulture {
public:
    // XP2 declaration 0x28137f0
    IPlayerCulture();
    // XP2 declaration 0x28134d0
    static void Register(lua_State * L);
    // XP2 declaration 0x2813540
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
protected:
    // XP2 declaration 0x2813660
    static int32 lGetTurnsUntilDominant(lua_State * L);
    // XP2 declaration 0x28136b0
    static int32 lGetTurnsUntilVictory(lua_State * L);
    // XP2 declaration 0x28136e0
    static int32 lCanPolicyBeSlotted(lua_State * L);
    // XP2 declaration 0x2813740
    static int32 lIsPolicyBanned(lua_State * L);
    // XP2 declaration 0x2813810
    static int32 lIsEverAutoThemable(lua_State * L);
    // XP2 declaration 0x28137a0
    static int32 lIsAutoThemedEligible(lua_State * L);
};
}
#endif // XP2 scaffold
