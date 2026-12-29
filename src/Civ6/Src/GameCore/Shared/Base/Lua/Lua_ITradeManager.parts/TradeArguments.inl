#pragma once

#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce0e40
static bool GetOriginAndDestination(lua_State* L, int first, Player::CityID& origin, Player::CityID& destination) {
    // Even routes without a resource need a slot after the four city fields.
    if (lua_gettop(L) >= first + 4) {
        const auto owner = PlayerTypes(lua_tointeger(L, first));
        origin.ComponentID::Set(owner, lua_tointeger(L, first + 1));
        const auto other = PlayerTypes(lua_tointeger(L, first + 2));
        destination.ComponentID::Set(other, lua_tointeger(L, first + 3));
        return true;
    }
    return false;
}

} // namespace GameCore::Lua
