#include "GameCore/GreatPersonClassTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Lua/IPlayerGreatPeoplePoints.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Lua/IPlayerGreatPeoplePoints.cpp.h"

namespace GameCore::Lua {



// Linux XP2 RVA 0x2cda280
void IPlayerGreatPeoplePoints::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cda0d0
void IPlayerGreatPeoplePoints::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetPointsTotal, 0, "lGetPointsTotal", 0);
    lua_setfield(L, t, "GetPointsTotal");
    hks_pushnamedcclosure(L, lSetPointsTotal, 0, "lSetPointsTotal", 0);
    lua_setfield(L, t, "SetPointsTotal");
    hks_pushnamedcclosure(L, lChangePointsTotal, 0, "lChangePointsTotal", 0);
    lua_setfield(L, t, "ChangePointsTotal");
    hks_pushnamedcclosure(L, lCalculatePointsPerTurn, 0, "lCalculatePointsPerTurn", 0);
    lua_setfield(L, t, "CalculatePointsPerTurn");
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cda2a0
int32 IPlayerGreatPeoplePoints::lCalculatePointsPerTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::GreatPeoplePoints::CalculatePointsPerTurn);
}

// Linux XP2 RVA 0x2cda290
int32 IPlayerGreatPeoplePoints::lGetPointsTotal(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::GreatPeoplePoints::GetPointsTotal);
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

} // namespace GameCore::Lua

namespace GameCore::Lua {

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cda220
int32 IPlayerGreatPeoplePoints::lChangePointsTotal(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    instance->ChangePointsTotal(static_cast<GameCore::GreatPersonClassTypes>(lua_tointeger(L, 2)), FixedPointT<8u>(lua_tointeger(L, 3)));
    return 0;
}

} // namespace GameCore::Lua
