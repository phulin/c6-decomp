#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IUnitManager : public GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager> {
public:
    // XP2 declaration 0x27b1210
    static void Register(lua_State * L);
    // XP2 declaration 0x27b1280
    static GameCore::Cache::Unit::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x27b1290
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x27b1530
    static int32_t lCanStartOperation(lua_State * L);
    // XP2 declaration 0x27b1790
    static int32_t lGetOperationTargets(lua_State * L);
    // XP2 declaration 0x27b18e0
    static int32_t lRequestOperation(lua_State * L);
    // XP2 declaration 0x27b1980
    static int32_t lCanStartCommand(lua_State * L);
    // XP2 declaration 0x27b1b50
    static int32_t lGetCommandResults(lua_State * L);
    // XP2 declaration 0x27b1d20
    static int32_t lGetCommandTargets(lua_State * L);
    // XP2 declaration 0x27b1e40
    static int32_t lGetCommandHelpText(lua_State * L);
    // XP2 declaration 0x27b1ee0
    static int32_t lRequestCommand(lua_State * L);
    // XP2 declaration 0x27b1f90
    static int32_t lRequestCommandImmediate(lua_State * L);
    // XP2 declaration 0x27b2040
    static int32_t lGetAbilitySummaries(lua_State * L);
    // XP2 declaration 0x27b2140
    static int32_t lGetTypeName(lua_State * L);
    // XP2 declaration 0x27b21c0
    static int32_t lGetUnit(lua_State * L);
    // XP2 declaration 0x27b2270
    static int32_t lGetActivityType(lua_State * L);
    // XP2 declaration 0x27b22b0
    static int32_t lGetUnitMaintenance(lua_State * L);
    // XP2 declaration 0x27b2300
    static int32_t lGetUnitCorpsMaintenance(lua_State * L);
    // XP2 declaration 0x27b23a0
    static int32_t lGetUnitArmyMaintenance(lua_State * L);
    // XP2 declaration 0x27b2440
    static int32_t lGetQueuedDestination(lua_State * L);
    // XP2 declaration 0x27b24a0
    static int32_t lGetMoveToPath(lua_State * L);
    // XP2 declaration 0x27b26d0
    static int32_t lGetMoveToPathEx(lua_State * L);
    // XP2 declaration 0x27b2df0
    static int32_t lGetReachableZonesOfControl(lua_State * L);
    // XP2 declaration 0x27b2f20
    static int32_t lGetReachableMovement(lua_State * L);
    // XP2 declaration 0x27b3060
    static int32_t lGetReachableTargets(lua_State * L);
    // XP2 declaration 0x27b3320
    static int32_t lGetResultProbability(lua_State * L);
    // XP2 declaration 0x27b34f0
    static int32_t lGetTimeToComplete(lua_State * L);
    // XP2 declaration 0x27b3550
    static int32_t lGetOperationConfirmationText(lua_State * L);
    // XP2 declaration 0x27b35e0
    static int32_t lGetOperationDetailText(lua_State * L);
    // XP2 declaration 0x27b36b0
    static int32_t lGetTravelTime(lua_State * L);
    // XP2 declaration 0x27b3710
    static int32_t lGetEstablishInCityTime(lua_State * L);
    // XP2 declaration 0x27b3770
    static int32_t lIsUnit(lua_State * L);
    // XP2 declaration 0x27b37b0
    static int32_t lGetUnitTypeBaseLifespan(lua_State * L);
public:
    // XP2 declaration 0x27b3a00
    IUnitManager();
    // Linux XP2 RVA 0x27b41b0
    static const char* GetInstanceName() { return "UnitManager"; }
};

} // namespace GameCore::Cache::Lua
