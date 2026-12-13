#pragma once

#if 0 // XP2 scaffold
// GameCore::Lua::XP2::IPlayerStats
namespace GameCore::Lua::XP2 {
class IPlayerStats : public GameCore::Lua::IPlayerStats {
public:
    // XP2 declaration 0x2cebbc0
    IPlayerStats();
    // XP2 declaration 0x2cebb10
    static void Register(lua_State * L);
    // XP2 declaration 0x2cebb80
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
protected:
    // XP2 declaration 0x2cebbe0
    static int32 lChangeScienceVictoryPoints(lua_State * L);
};
}
#endif // XP2 scaffold
