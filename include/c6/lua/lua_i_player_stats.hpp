#pragma once

#if 0 // XP2 scaffold
// GameCore::Lua::IPlayerStats
namespace GameCore::Lua {
class IPlayerStats : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerStats, GameCore::Player::Stats> {
public:
    // XP2 declaration 0x2cdc9b0
    IPlayerStats();
    // XP2 declaration 0x2cdc5a0
    static void Register(lua_State * L);
    // XP2 declaration 0x2cdc620
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
    // XP2 declaration 0x2cdc610
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cd6240
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cdc820
    static int32 lGetNumCitiesFollowingReligion(lua_State * L);
    // XP2 declaration 0x2cdc9d0
    static int32 lGetNumMyCitiesFollowingSpecificReligion(lua_State * L);
    // XP2 declaration 0x2cdc860
    static int32 lGetNumFollowers(lua_State * L);
    // XP2 declaration 0x2cdc8a0
    static int32 lGetNumForeignCitiesFollowingReligion(lua_State * L);
    // XP2 declaration 0x2cdc8e0
    static int32 lGetNumForeignFollowers(lua_State * L);
    // XP2 declaration 0x2cdc9e0
    static int32 lGetNumBeliefsInReligion(lua_State * L);
    // XP2 declaration 0x2cdc920
    static int32 lGetNumDistrictsFollowingReligion(lua_State * L);
    // XP2 declaration 0x2cdc970
    static int32 lGetNumCitiesFollowingReligionWithWonder(lua_State * L);
    // XP2 declaration 0x2cdc9f0
    static int32 lUpdateMaxMeleeStrengthTrained(lua_State * L);
    // XP2 declaration 0x2cdca00
    static int32 lUpdateMaxRangedStrengthTrained(lua_State * L);
    // XP2 declaration 0x2cdca10
    static int32 lUpdateMaxBombardStrengthTrained(lua_State * L);
};
}
#endif // XP2 scaffold
