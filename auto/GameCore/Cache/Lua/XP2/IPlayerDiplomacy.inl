#pragma once
#include "GameCore/Cache/Lua/XP2/IPlayerDiplomacy.hpp"
#include "GameCore/Cache/Player/Diplomacy.hpp"
namespace GameCore::Cache::Lua::XP2 {
inline int32 IPlayerDiplomacy::lCalcFavorPerTurnFromAlliances(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::CalcFavorPerTurnFromAlliances);
}
}
