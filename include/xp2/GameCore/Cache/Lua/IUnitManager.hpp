#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IUnitManager : public GameCore::Lua::StaticVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager">> {
public:
    // XP2 declaration 0x27b1210
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b1280
    // DWARF: static GameCore::Cache::Unit::Manager * GetInstance(lua_State *, int);
    static GameCore::Cache::Unit::Manager * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x27b1290
    // DWARF: virtual void RegisterMembers(lua_State * L);
    virtual void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x27b1530
    // DWARF: static int32 lCanStartOperation(lua_State * L);
    static int32_t lCanStartOperation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b1790
    // DWARF: static int32 lGetOperationTargets(lua_State * L);
    static int32_t lGetOperationTargets(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b18e0
    // DWARF: static int32 lRequestOperation(lua_State * L);
    static int32_t lRequestOperation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b1980
    // DWARF: static int32 lCanStartCommand(lua_State * L);
    static int32_t lCanStartCommand(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b1b50
    // DWARF: static int32 lGetCommandResults(lua_State * L);
    static int32_t lGetCommandResults(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b1d20
    // DWARF: static int32 lGetCommandTargets(lua_State * L);
    static int32_t lGetCommandTargets(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b1e40
    // DWARF: static int32 lGetCommandHelpText(lua_State * L);
    static int32_t lGetCommandHelpText(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b1ee0
    // DWARF: static int32 lRequestCommand(lua_State * L);
    static int32_t lRequestCommand(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b1f90
    // DWARF: static int32 lRequestCommandImmediate(lua_State * L);
    static int32_t lRequestCommandImmediate(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b2040
    // DWARF: static int32 lGetAbilitySummaries(lua_State * L);
    static int32_t lGetAbilitySummaries(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b2140
    // DWARF: static int32 lGetTypeName(lua_State * L);
    static int32_t lGetTypeName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b21c0
    // DWARF: static int32 lGetUnit(lua_State * L);
    static int32_t lGetUnit(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b2270
    // DWARF: static int32 lGetActivityType(lua_State * L);
    static int32_t lGetActivityType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b22b0
    // DWARF: static int32 lGetUnitMaintenance(lua_State * L);
    static int32_t lGetUnitMaintenance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b2300
    // DWARF: static int32 lGetUnitCorpsMaintenance(lua_State * L);
    static int32_t lGetUnitCorpsMaintenance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b23a0
    // DWARF: static int32 lGetUnitArmyMaintenance(lua_State * L);
    static int32_t lGetUnitArmyMaintenance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b2440
    // DWARF: static int32 lGetQueuedDestination(lua_State * L);
    static int32_t lGetQueuedDestination(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b24a0
    // DWARF: static int32 lGetMoveToPath(lua_State * L);
    static int32_t lGetMoveToPath(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b26d0
    // DWARF: static int32 lGetMoveToPathEx(lua_State * L);
    static int32_t lGetMoveToPathEx(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b2df0
    // DWARF: static int32 lGetReachableZonesOfControl(lua_State * L);
    static int32_t lGetReachableZonesOfControl(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b2f20
    // DWARF: static int32 lGetReachableMovement(lua_State * L);
    static int32_t lGetReachableMovement(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b3060
    // DWARF: static int32 lGetReachableTargets(lua_State * L);
    static int32_t lGetReachableTargets(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b3320
    // DWARF: static int32 lGetResultProbability(lua_State * L);
    static int32_t lGetResultProbability(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b34f0
    // DWARF: static int32 lGetTimeToComplete(lua_State * L);
    static int32_t lGetTimeToComplete(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b3550
    // DWARF: static int32 lGetOperationConfirmationText(lua_State * L);
    static int32_t lGetOperationConfirmationText(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b35e0
    // DWARF: static int32 lGetOperationDetailText(lua_State * L);
    static int32_t lGetOperationDetailText(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b36b0
    // DWARF: static int32 lGetTravelTime(lua_State * L);
    static int32_t lGetTravelTime(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b3710
    // DWARF: static int32 lGetEstablishInCityTime(lua_State * L);
    static int32_t lGetEstablishInCityTime(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b3770
    // DWARF: static int32 lIsUnit(lua_State * L);
    static int32_t lIsUnit(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b37b0
    // DWARF: static int32 lGetUnitTypeBaseLifespan(lua_State * L);
    static int32_t lGetUnitTypeBaseLifespan(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27b3a00
    IUnitManager();
    // XP2 declaration 0x27b41b0
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Cache::Lua
