#pragma once
#include "GameCore/Lua/IPlayerUnits.hpp"
#include "GameCore/Player/Units.hpp"
#include "lua_State.hpp"
namespace GameCore::Lua {
inline int32 IPlayerUnits::lRecomputeCost(lua_State* L) {
    return BasicLuaMethod(L, &Player::Units::RecomputeCost);
}
}
namespace GameCore::Lua {
inline int32 IPlayerUnits::lRecomputeAllCosts(lua_State* L) {
    return BasicLuaMethod(L, &Player::Units::RecomputeAllCosts);
}
}
namespace GameCore::Lua {
inline const char * IPlayerUnits::GetTypeName() { return "PlayerUnits"; }
}
