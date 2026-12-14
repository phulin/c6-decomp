#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class ICityBuildings : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings">> {
public:
    // XP2 declaration 0x2773e20
    static const char * GetTypeName();
    // XP2 declaration 0x2775ab0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2775b20
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2775b30
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2775e00
    // DWARF: static int32 lGetCity(lua_State * L);
    static int32_t lGetCity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2775e30
    // DWARF: static int32 lGetBuildingsAtLocation(lua_State * L);
    static int32_t lGetBuildingsAtLocation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2775f20
    // DWARF: static int32 lIsPillaged(lua_State * L);
    static int32_t lIsPillaged(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2775f70
    // DWARF: static int32 lGetBuildingMaintenance(lua_State * L);
    static int32_t lGetBuildingMaintenance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2775fc0
    // DWARF: static int32 lGetBuildingNameOverride(lua_State * L);
    static int32_t lGetBuildingNameOverride(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2776070
    ICityBuildings();
protected:
    // XP2 declaration 0x2776090
    // DWARF: static int32 lHasBuilding(lua_State * L);
    static int32_t lHasBuilding(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27760a0
    // DWARF: static int32 lGetNumGreatWorkSlots(lua_State * L);
    static int32_t lGetNumGreatWorkSlots(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27760b0
    // DWARF: static int32 lGetGreatWorkInSlot(lua_State * L);
    static int32_t lGetGreatWorkInSlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27760c0
    // DWARF: static int32 lGetGreatWorkSlotType(lua_State * L);
    static int32_t lGetGreatWorkSlotType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27760d0
    // DWARF: static int32 lGetGreatWorkTypeFromIndex(lua_State * L);
    static int32_t lGetGreatWorkTypeFromIndex(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27760e0
    // DWARF: static int32 lGetPlayerFromIndex(lua_State * L);
    static int32_t lGetPlayerFromIndex(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27760f0
    // DWARF: static int32 lGetTurnFromIndex(lua_State * L);
    static int32_t lGetTurnFromIndex(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2776100
    // DWARF: static int32 lGetCreatorNameFromIndex(lua_State * L);
    static int32_t lGetCreatorNameFromIndex(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2776110
    // DWARF: static int32 lIsBuildingThemedCorrectly(lua_State * L);
    static int32_t lIsBuildingThemedCorrectly(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2776120
    // DWARF: static int32 lGetBuildingYieldFromGreatWorks(lua_State * L);
    static int32_t lGetBuildingYieldFromGreatWorks(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2776130
    // DWARF: static int32 lGetBuildingTourismFromGreatWorks(lua_State * L);
    static int32_t lGetBuildingTourismFromGreatWorks(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua
