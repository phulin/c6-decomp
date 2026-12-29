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

namespace GameCore::Lua {
inline const char * IPlayerTreasury::GetTypeName() { return "PlayerTreasury"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
namespace GameCore::Lua {
inline void IPlayerTreasury::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IPlayerTreasury::lGetGoldBalance(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Treasury::GetGoldBalance);
}
}
namespace GameCore::Lua {
inline int32 IPlayerTreasury::lSetGoldBalance(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Treasury::SetGoldBalance);
}
}
namespace GameCore::Lua {
inline int32 IPlayerTreasury::lChangeGoldBalance(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Treasury::ChangeGoldBalance);
}
}
namespace GameCore::Lua {
inline int32 IPlayerTreasury::lGetGoldYield(lua_State* L) {
    return BasicLuaMethod(L, &Player::Treasury::GetGoldYield);
}
}
namespace GameCore::Lua {
inline int32 IPlayerTreasury::lGetTotalMaintenance(lua_State* L) {
    return BasicLuaMethod(L, &Player::Treasury::GetTotalMaintenance);
}
}
namespace GameCore::Lua {
inline int32 IPlayerTreasury::lGetUnitMaintenance(lua_State* L) {
    return BasicLuaMethod(L, &Player::Treasury::GetUnitMaintenance);
}
}
namespace GameCore::Lua {
inline int32 IPlayerTreasury::lGetWMDMaintenance(lua_State* L) {
    return BasicLuaMethod(L, &Player::Treasury::GetWMDMaintenance);
}
}
namespace GameCore::Lua {
inline int32 IPlayerTreasury::lGetBuildingMaintenance(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Treasury::GetBuildingMaintenance);
}
}
namespace GameCore::Lua {
inline int32 IPlayerTreasury::lGetDistrictMaintenance(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Treasury::GetDistrictMaintenance);
}
}
