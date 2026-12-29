#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerCities.h"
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
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.parts/ScopedInstance.inl"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.parts/ScopedVirtualInstance.inl"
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
