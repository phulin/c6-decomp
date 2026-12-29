#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Unit { class Manager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IUnitManager : public GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager> {
public:
    // XP2 declaration 0x27b1210
    static void Register(lua_State * L);
    // XP2 declaration 0x27b41b0
    static const char * GetInstanceName();
    // XP2 declaration 0x27b1280
    static GameCore::Cache::Unit::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x27b1290
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x27b1530
    static int32 lCanStartOperation(lua_State * L);
    // XP2 declaration 0x27b18e0
    static int32 lRequestOperation(lua_State * L);
    // XP2 declaration 0x27b1790
    static int32 lGetOperationTargets(lua_State * L);
    // XP2 declaration 0x27b1980
    static int32 lCanStartCommand(lua_State * L);
    // XP2 declaration 0x27b1b50
    static int32 lGetCommandResults(lua_State * L);
    // XP2 declaration 0x27b1ee0
    static int32 lRequestCommand(lua_State * L);
    // XP2 declaration 0x27b1f90
    static int32 lRequestCommandImmediate(lua_State * L);
    // XP2 declaration 0x27b1d20
    static int32 lGetCommandTargets(lua_State * L);
    // XP2 declaration 0x27b1e40
    static int32 lGetCommandHelpText(lua_State * L);
    // XP2 declaration 0x27b2040
    static int32 lGetAbilitySummaries(lua_State * L);
    // XP2 declaration 0x27b2140
    static int32 lGetTypeName(lua_State * L);
    // XP2 declaration 0x27b21c0
    static int32 lGetUnit(lua_State * L);
    // XP2 declaration 0x27b2270
    static int32 lGetActivityType(lua_State * L);
    // XP2 declaration 0x27b22b0
    static int32 lGetUnitMaintenance(lua_State * L);
    // XP2 declaration 0x27b2300
    static int32 lGetUnitCorpsMaintenance(lua_State * L);
    // XP2 declaration 0x27b23a0
    static int32 lGetUnitArmyMaintenance(lua_State * L);
    // XP2 declaration 0x27b2440
    static int32 lGetQueuedDestination(lua_State * L);
    // XP2 declaration 0x27b24a0
    static int32 lGetMoveToPath(lua_State * L);
    // XP2 declaration 0x27b26d0
    static int32 lGetMoveToPathEx(lua_State * L);
    // XP2 declaration 0x27b2df0
    static int32 lGetReachableZonesOfControl(lua_State * L);
    // XP2 declaration 0x27b2f20
    static int32 lGetReachableMovement(lua_State * L);
    // XP2 declaration 0x27b3060
    static int32 lGetReachableTargets(lua_State * L);
    // XP2 declaration 0x27b3320
    static int32 lGetResultProbability(lua_State * L);
    // XP2 declaration 0x27b34f0
    static int32 lGetTimeToComplete(lua_State * L);
    // XP2 declaration 0x27b3550
    static int32 lGetOperationConfirmationText(lua_State * L);
    // XP2 declaration 0x27b35e0
    static int32 lGetOperationDetailText(lua_State * L);
    // XP2 declaration 0x27b36b0
    static int32 lGetTravelTime(lua_State * L);
    // XP2 declaration 0x27b3710
    static int32 lGetEstablishInCityTime(lua_State * L);
    // XP2 declaration 0x27b3770
    static int32 lIsUnit(lua_State * L);
    // XP2 declaration 0x27b37b0
    static int32 lGetUnitTypeBaseLifespan(lua_State * L);
};

inline const char * IUnitManager::GetInstanceName() { return "UnitManager"; }
}
