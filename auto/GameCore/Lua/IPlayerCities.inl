#pragma once
#include "GameCore/Lua/IPlayerCities.hpp"
namespace GameCore::Lua {
inline const char * IPlayerCities::GetTypeName() { return "PlayerCities"; }
}
#include "lua_State.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/InitializationParameters.hpp"
#include "GameCore/Lua/ICity.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "RecycledIDContainer.inl"
#include "GameCore/City/Placement.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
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
