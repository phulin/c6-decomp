#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class ICityBuildings : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings> {
public:
    // Linux XP2 RVA 0x2773e20
    static const char* GetTypeName() { return "CacheCityBuildings"; }
    // XP2 declaration 0x2775ab0
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x2775b20
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x2775b30
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2775e00
    static int32_t lGetCity(lua_State * L);
    // XP2 declaration 0x2775e30
    static int32_t lGetBuildingsAtLocation(lua_State * L);
    // XP2 declaration 0x2775f20
    static int32_t lIsPillaged(lua_State * L);
    // XP2 declaration 0x2775f70
    static int32_t lGetBuildingMaintenance(lua_State * L);
    // XP2 declaration 0x2775fc0
    static int32_t lGetBuildingNameOverride(lua_State * L);
public:
    // XP2 declaration 0x2776070
    ICityBuildings();
protected:
    // XP2 declaration 0x2776090
    static int32_t lHasBuilding(lua_State * L);
    // XP2 declaration 0x27760a0
    static int32_t lGetNumGreatWorkSlots(lua_State * L);
    // XP2 declaration 0x27760b0
    static int32_t lGetGreatWorkInSlot(lua_State * L);
    // XP2 declaration 0x27760c0
    static int32_t lGetGreatWorkSlotType(lua_State * L);
    // XP2 declaration 0x27760d0
    static int32_t lGetGreatWorkTypeFromIndex(lua_State * L);
    // XP2 declaration 0x27760e0
    static int32_t lGetPlayerFromIndex(lua_State * L);
    // XP2 declaration 0x27760f0
    static int32_t lGetTurnFromIndex(lua_State * L);
    // XP2 declaration 0x2776100
    static int32_t lGetCreatorNameFromIndex(lua_State * L);
    // XP2 declaration 0x2776110
    static int32_t lIsBuildingThemedCorrectly(lua_State * L);
    // XP2 declaration 0x2776120
    static int32_t lGetBuildingYieldFromGreatWorks(lua_State * L);
    // XP2 declaration 0x2776130
    static int32_t lGetBuildingTourismFromGreatWorks(lua_State * L);
};

} // namespace GameCore::Cache::Lua
