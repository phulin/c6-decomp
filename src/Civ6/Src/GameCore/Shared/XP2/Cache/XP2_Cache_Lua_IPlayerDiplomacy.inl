#pragma once

#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IPlayerDiplomacy.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy.h"
namespace GameCore::Cache::Lua::XP2 {
inline int32 IPlayerDiplomacy::lCalcFavorPerTurnFromAlliances(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::CalcFavorPerTurnFromAlliances);
}
}
