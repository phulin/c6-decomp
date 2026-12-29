#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Cities; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IPlayerCities : public GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerCities, GameCore::Player::Cities> {
public:
    // XP2 declaration 0x2cd62e0
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cd68d0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cd61f0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cd6530
    static int32 lMembers(lua_State * L);
    // XP2 declaration 0x2cd64a0
    static int32 lMembersAux(lua_State * L);
    // XP2 declaration 0x2cd6560
    static int32 lGetCount(lua_State * L);
    // XP2 declaration 0x2cd65a0
    static int32 lFindID(lua_State * L);
    // XP2 declaration 0x2cd65f0
    static int32 lGetCapitalCity(lua_State * L);
    // XP2 declaration 0x2cd6620
    static int32 lGetOriginalCapitalCity(lua_State * L);
    // XP2 declaration 0x2cd6650
    static int32 lFindClosest(lua_State * L);
    // XP2 declaration 0x2cd6700
    static int32 lCreate(lua_State * L);
    // XP2 declaration 0x2cd67f0
    static int32 lDestroy(lua_State * L);
    // XP2 declaration 0x2cd6840
    static int32 lIsValidFoundLocation(lua_State * L);
};

} // namespace GameCore::Lua

namespace GameCore::Lua {
inline const char * IPlayerCities::GetTypeName() { return "PlayerCities"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_InitializationParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICity.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
namespace GameCore::Lua {
inline void IPlayerCities::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IPlayerCities::lIsValidFoundLocation(lua_State* L) {
    auto* cities = GetInstance(L, 1, true);
    const int x = luaL_optinteger(L, 2, -1);
    const int y = luaL_optinteger(L, 3, -1);
    lua_pushboolean(L, x >= 0 && y >= 0 &&
        int(City::Placement::IsValidFoundLocation(cities->GetPlayer().GetID(), x, y)) == 1);
    return 1;
}
}
