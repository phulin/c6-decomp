#pragma once

#include "Civ6/Src/GameCore/Shared/XP2/Lua/XP2_Lua_IPlayerDiplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
namespace GameCore::Lua::XP2 {
inline int32 IPlayerDiplomacy::lCalcFavorPerTurnFromAlliances(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Diplomacy::CalcFavorPerTurnFromAlliances);
}
}
