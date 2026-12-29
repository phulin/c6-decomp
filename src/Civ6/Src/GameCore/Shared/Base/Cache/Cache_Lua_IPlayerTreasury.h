#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Treasury; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IPlayerTreasury : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury> {
public:
    // XP2 declaration 0x27a9300
    static void Register(lua_State * L);
    // XP2 declaration 0x27a9380
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27a9370
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x279e970
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27a9630
    static int32 lGetGoldYield(lua_State * L);
    // XP2 declaration 0x27a9640
    static int32 lGetGoldYieldToolTip(lua_State * L);
    // XP2 declaration 0x27a9650
    static int32 lGetGoldBalance(lua_State * L);
    // XP2 declaration 0x27a9660
    static int32 lGetTotalMaintenance(lua_State * L);
    // XP2 declaration 0x27a9670
    static int32 lGetTotalMaintenanceToolTip(lua_State * L);
    // XP2 declaration 0x27a9680
    static int32 lGetBuildingMaintenance(lua_State * L);
    // XP2 declaration 0x27a9690
    static int32 lGetDistrictMaintenance(lua_State * L);
    // XP2 declaration 0x27a96a0
    static int32 lGetUnitMaintenance(lua_State * L);
    // XP2 declaration 0x27a96b0
    static int32 lGetMaintDiscountPerUnit(lua_State * L);
    // XP2 declaration 0x27a96c0
    static int32 lGetWMDMaintenance(lua_State * L);
    // XP2 declaration 0x27a9580
    static int32 lCanAfford(lua_State * L);
};

} // namespace GameCore::Cache::Lua
