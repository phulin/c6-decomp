#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Treasury; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IPlayerTreasury : public GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury> {
public:
    // XP2 declaration 0x2cddb50
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cddd90
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cd6250
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cddda0
    static int32 lGetGoldYield(lua_State * L);
    // XP2 declaration 0x2cdddb0
    static int32 lGetGoldBalance(lua_State * L);
    // XP2 declaration 0x2cdddc0
    static int32 lSetGoldBalance(lua_State * L);
    // XP2 declaration 0x2cdddd0
    static int32 lChangeGoldBalance(lua_State * L);
    // XP2 declaration 0x2cddd20
    static int32 lChangeGoldBalanceByPercentage(lua_State * L);
    // XP2 declaration 0x2cddde0
    static int32 lGetTotalMaintenance(lua_State * L);
    // XP2 declaration 0x2cdddf0
    static int32 lGetBuildingMaintenance(lua_State * L);
    // XP2 declaration 0x2cdde00
    static int32 lGetDistrictMaintenance(lua_State * L);
    // XP2 declaration 0x2cdde10
    static int32 lGetUnitMaintenance(lua_State * L);
    // XP2 declaration 0x2cdde20
    static int32 lGetWMDMaintenance(lua_State * L);
};

} // namespace GameCore::Lua
