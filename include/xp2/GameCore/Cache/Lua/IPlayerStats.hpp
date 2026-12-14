#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IPlayerStats : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats">> {
public:
    // XP2 declaration 0x279e9f0
    static const char * GetTypeName();
    // XP2 declaration 0x27a7c00
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a7c70
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a7c80
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
    // XP2 declaration 0x27a7e20
    IPlayerStats();
protected:
    // XP2 declaration 0x27a7e40
    // DWARF: static int32 lGetNumTechsResearched(lua_State * L);
    static int32_t lGetNumTechsResearched(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a7e50
    // DWARF: static int32 lGetNumCivicsCompleted(lua_State * L);
    static int32_t lGetNumCivicsCompleted(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a7e60
    // DWARF: static int32 lGetMilitaryStrength(lua_State * L);
    static int32_t lGetMilitaryStrength(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a7e70
    // DWARF: static int32 lGetMilitaryStrengthWithoutTreasury(lua_State * L);
    static int32_t lGetMilitaryStrengthWithoutTreasury(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a7e80
    // DWARF: static int32 lGetNumProjectsAdvanced(lua_State * L);
    static int32_t lGetNumProjectsAdvanced(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a7e90
    // DWARF: static int32 lGetNumCitiesFollowingReligion(lua_State * L);
    static int32_t lGetNumCitiesFollowingReligion(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a7ea0
    // DWARF: static int32 lGetTourism(lua_State * L);
    static int32_t lGetTourism(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a7eb0
    // DWARF: static int32 lGetTourismToolTip(lua_State * L);
    static int32_t lGetTourismToolTip(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a7ec0
    // DWARF: static int32 lGetNumBuildingsOfType(lua_State * L);
    static int32_t lGetNumBuildingsOfType(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua
