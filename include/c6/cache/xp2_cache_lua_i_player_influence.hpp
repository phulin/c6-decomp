#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP2::IPlayerInfluence
namespace GameCore::Cache::Lua::XP2 {
class IPlayerInfluence : public GameCore::Cache::Lua::IPlayerInfluence {
public:
    // XP2 declaration 0x2813aa0
    IPlayerInfluence();
    // XP2 declaration 0x28139f0
    static void Register(lua_State * L);
    // XP2 declaration 0x2813a60
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
protected:
    // XP2 declaration 0x2813ac0
    static int32 lIsSuzerainUniqueBonusDisabled(lua_State * L);
};
}
#endif // XP2 scaffold
