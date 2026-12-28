#pragma once
#include "GameCore/Lua/XP2/IPlayerDiplomacy.hpp"
#include "GameCore/Player/Diplomacy.hpp"
namespace GameCore::Lua::XP2 {
inline int32 IPlayerDiplomacy::lCalcFavorPerTurnFromAlliances(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Diplomacy::CalcFavorPerTurnFromAlliances);
}
}
