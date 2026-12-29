#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::City { class BuildQueue; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class ICityBuildQueue : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue> {
public:
    // XP2 declaration 0x2773eb0
    static void Register(lua_State * L);
    // XP2 declaration 0x2773f30
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2773f20
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2773e30
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2774360
    static int32 lGetCity(lua_State * L);
    // XP2 declaration 0x2774390
    static int32 lGetProductionYield(lua_State * L);
    // XP2 declaration 0x27743c0
    static int32 lGetPreviousProductionTypeHash(lua_State * L);
    // XP2 declaration 0x27743f0
    static int32 lGetCurrentProductionTypeHash(lua_State * L);
    // XP2 declaration 0x2774420
    static int32 lCanProduce(lua_State * L);
    // XP2 declaration 0x27748d0
    static int32 lGetTurnsLeft(lua_State * L);
    // XP2 declaration 0x2774990
    static int32 lHasProductionProgress(lua_State * L);
    // XP2 declaration 0x27749f0
    static int32 lHasBeenPlaced(lua_State * L);
    // XP2 declaration 0x2774a50
    static int32 lGetConstructionsAtLocation(lua_State * L);
    // XP2 declaration 0x2774b40
    static int32 lGetConstructionPlot(lua_State * L);
    // XP2 declaration 0x2774ba0
    static int32 lGetNumEntriesOfProductionTypeHash(lua_State * L);
    // XP2 declaration 0x2774c00
    static int32 lGetUnitProgress(lua_State * L);
    // XP2 declaration 0x2774c50
    static int32 lGetBuildingProgress(lua_State * L);
    // XP2 declaration 0x2774ca0
    static int32 lGetDistrictProgress(lua_State * L);
    // XP2 declaration 0x2774cf0
    static int32 lGetProjectProgress(lua_State * L);
    // XP2 declaration 0x2774d40
    static int32 lGetUnitCost(lua_State * L);
    // XP2 declaration 0x2774d90
    static int32 lGetUnitCorpsCost(lua_State * L);
    // XP2 declaration 0x2774de0
    static int32 lGetUnitArmyCost(lua_State * L);
    // XP2 declaration 0x2774e30
    static int32 lGetBuildingCost(lua_State * L);
    // XP2 declaration 0x2774e80
    static int32 lGetDistrictCost(lua_State * L);
    // XP2 declaration 0x2774ed0
    static int32 lGetProjectCost(lua_State * L);
    // XP2 declaration 0x2774f20
    static int32 lGetCurrentProductionTypeModifier(lua_State * L);
    // XP2 declaration 0x2774f50
    static int32 lGetSize(lua_State * L);
    // XP2 declaration 0x2774f80
    static int32 lGetAt(lua_State * L);
};

inline const char * ICityBuildQueue::GetTypeName() { return "CacheCityBuildQueue"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
