#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerGreatPeoplePoints.h"
namespace GameCore::Lua {
inline const char * IPlayerGreatPeoplePoints::GetTypeName() { return "PlayerGreatPeoplePoints"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
namespace GameCore::Lua {
inline void IPlayerGreatPeoplePoints::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IPlayerGreatPeoplePoints::lCalculatePointsPerTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::GreatPeoplePoints::CalculatePointsPerTurn);
}
}
namespace GameCore::Lua {
inline int32 IPlayerGreatPeoplePoints::lGetPointsTotal(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::GreatPeoplePoints::GetPointsTotal);
}
}
