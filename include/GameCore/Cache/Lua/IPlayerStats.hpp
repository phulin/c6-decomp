#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IPlayerStats : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats> {
public:
    // Linux XP2 RVA 0x279e9f0
    static const char* GetTypeName() { return "CachePlayerStats"; }
    // XP2 declaration 0x27a7c00
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x27a7c70
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x27a7c80
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27a7e20
    IPlayerStats();
protected:
    // XP2 declaration 0x27a7e40
    static int32_t lGetNumTechsResearched(lua_State * L);
    // XP2 declaration 0x27a7e50
    static int32_t lGetNumCivicsCompleted(lua_State * L);
    // XP2 declaration 0x27a7e60
    static int32_t lGetMilitaryStrength(lua_State * L);
    // XP2 declaration 0x27a7e70
    static int32_t lGetMilitaryStrengthWithoutTreasury(lua_State * L);
    // XP2 declaration 0x27a7e80
    static int32_t lGetNumProjectsAdvanced(lua_State * L);
    // XP2 declaration 0x27a7e90
    static int32_t lGetNumCitiesFollowingReligion(lua_State * L);
    // XP2 declaration 0x27a7ea0
    static int32_t lGetTourism(lua_State * L);
    // XP2 declaration 0x27a7eb0
    static int32_t lGetTourismToolTip(lua_State * L);
    // XP2 declaration 0x27a7ec0
    static int32_t lGetNumBuildingsOfType(lua_State * L);
};

} // namespace GameCore::Cache::Lua
