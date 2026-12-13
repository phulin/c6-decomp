#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP1::IGameDiplomacy
namespace GameCore::Cache::Lua::XP1 {
class IGameDiplomacy : public GameCore::Cache::Lua::IGameDiplomacy {
public:
    // XP2 declaration 0x280e950
    IGameDiplomacy();
    // XP2 declaration 0x280e7d0
    static void Register(lua_State * L);
    // XP2 declaration 0x280e840
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
protected:
    // XP2 declaration 0x280e880
    static int32 lGetAllianceBenefitsString(lua_State * L);
};
}
#endif // XP2 scaffold
