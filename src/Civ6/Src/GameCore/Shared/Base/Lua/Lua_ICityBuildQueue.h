#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class BuildQueue; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class ICityBuildQueue : public GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildQueue, GameCore::City::BuildQueue> {
public:
    // XP2 declaration 0x2ca30c0
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2ca3c00
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2ca30a0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2ca3430
    static int32 lCanProduce(lua_State * L);
    // XP2 declaration 0x2ca3450
    static int32 lGetAvailableProductionTypes(lua_State * L);
    // XP2 declaration 0x2ca3410
    static int32 lGetTurnsLeft(lua_State * L);
    // XP2 declaration 0x2ca3470
    static int32 lHasProductionProgress(lua_State * L);
    // XP2 declaration 0x2ca3530
    static int32 lHasBuildingProductionProgress(lua_State * L);
    // XP2 declaration 0x2ca3580
    static int32 lHasDistrictProductionProgress(lua_State * L);
    // XP2 declaration 0x2ca35d0
    static int32 lHasBeenPlaced(lua_State * L);
    // XP2 declaration 0x2ca36b0
    static int32 lHasBuildingBeenPlaced(lua_State * L);
    // XP2 declaration 0x2ca3700
    static int32 lHasDistrictBeenPlaced(lua_State * L);
    // XP2 declaration 0x2ca3750
    static int32 lCreateBuilding(lua_State * L);
    // XP2 declaration 0x2ca37d0
    static int32 lCreateIncompleteBuilding(lua_State * L);
    // XP2 declaration 0x2ca3880
    static int32 lCreateDistrict(lua_State * L);
    // XP2 declaration 0x2ca3900
    static int32 lCreateIncompleteDistrict(lua_State * L);
    // XP2 declaration 0x2ca39f0
    static int32 lRemoveDistrict(lua_State * L);
    // XP2 declaration 0x2ca39b0
    static int32 lRemoveBuilding(lua_State * L);
    // XP2 declaration 0x2ca3a60
    static int32 lCurrentlyBuilding(lua_State * L);
    // XP2 declaration 0x2ca3b50
    static int32 lAddProgress(lua_State * L);
    // XP2 declaration 0x2ca3ba0
    static int32 lFinishProgress(lua_State * L);
    // XP2 declaration 0x2ca3bd0
    static int32 lCheckActiveProduction(lua_State * L);
};

} // namespace GameCore::Lua

namespace GameCore::Lua {
inline const char * ICityBuildQueue::GetTypeName() { return "CityBuildQueue"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline void ICityBuildQueue::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
