#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP2::IPlayerDiplomacy
namespace GameCore::Cache::Lua::XP2 {
class IPlayerDiplomacy : public GameCore::Cache::Lua::XP1::IPlayerDiplomacy {
public:
    // XP2 declaration 0x28139c0
    IPlayerDiplomacy();
    // XP2 declaration 0x2813890
    static void Register(lua_State * L);
    // XP2 declaration 0x2813900
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
protected:
    // XP2 declaration 0x28139e0
    static int32 lCalcFavorPerTurnFromAlliances(lua_State * L);
    // XP2 declaration 0x2813970
    static int32 lGetGrievancesAgainst(lua_State * L);
};
}
#endif // XP2 scaffold
