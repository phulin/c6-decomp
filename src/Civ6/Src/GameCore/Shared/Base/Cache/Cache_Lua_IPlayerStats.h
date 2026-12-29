#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Stats; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IPlayerStats : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats> {
public:
    // XP2 declaration 0x27a7c00
    static void Register(lua_State * L);
    // XP2 declaration 0x27a7c80
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27a7c70
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x279e9f0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27a7e40
    static int32 lGetNumTechsResearched(lua_State * L);
    // XP2 declaration 0x27a7e50
    static int32 lGetNumCivicsCompleted(lua_State * L);
    // XP2 declaration 0x27a7e60
    static int32 lGetMilitaryStrength(lua_State * L);
    // XP2 declaration 0x27a7e70
    static int32 lGetMilitaryStrengthWithoutTreasury(lua_State * L);
    // XP2 declaration 0x27a7e80
    static int32 lGetNumProjectsAdvanced(lua_State * L);
    // XP2 declaration 0x27a7e90
    static int32 lGetNumCitiesFollowingReligion(lua_State * L);
    // XP2 declaration 0x27a7ea0
    static int32 lGetTourism(lua_State * L);
    // XP2 declaration 0x27a7eb0
    static int32 lGetTourismToolTip(lua_State * L);
    // XP2 declaration 0x27a7ec0
    static int32 lGetNumBuildingsOfType(lua_State * L);
};

} // namespace GameCore::Cache::Lua
