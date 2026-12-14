#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Lua {

class IPlayerStats : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerStats, GameCore::Player::Stats> {
public:
    // Linux XP2 RVA 0x2cd6240
    static const char* GetTypeName() { return "PlayerStats"; }
    // XP2 declaration 0x2cdc5a0
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x2cdc610
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x2cdc620
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cdc820
    static int32_t lGetNumCitiesFollowingReligion(lua_State * L);
    // XP2 declaration 0x2cdc860
    static int32_t lGetNumFollowers(lua_State * L);
    // XP2 declaration 0x2cdc8a0
    static int32_t lGetNumForeignCitiesFollowingReligion(lua_State * L);
    // XP2 declaration 0x2cdc8e0
    static int32_t lGetNumForeignFollowers(lua_State * L);
    // XP2 declaration 0x2cdc920
    static int32_t lGetNumDistrictsFollowingReligion(lua_State * L);
    // XP2 declaration 0x2cdc970
    static int32_t lGetNumCitiesFollowingReligionWithWonder(lua_State * L);
public:
    // XP2 declaration 0x2cdc9b0
    IPlayerStats();
protected:
    // XP2 declaration 0x2cdc9d0
    static int32_t lGetNumMyCitiesFollowingSpecificReligion(lua_State * L);
    // XP2 declaration 0x2cdc9e0
    static int32_t lGetNumBeliefsInReligion(lua_State * L);
    // XP2 declaration 0x2cdc9f0
    static int32_t lUpdateMaxMeleeStrengthTrained(lua_State * L);
    // XP2 declaration 0x2cdca00
    static int32_t lUpdateMaxRangedStrengthTrained(lua_State * L);
    // XP2 declaration 0x2cdca10
    static int32_t lUpdateMaxBombardStrengthTrained(lua_State * L);
};

} // namespace GameCore::Lua
