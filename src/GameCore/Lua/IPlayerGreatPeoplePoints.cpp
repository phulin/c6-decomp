#include "GameCore/GreatPersonClassTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Lua/IPlayerGreatPeoplePoints.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Lua/IPlayerGreatPeoplePoints.cpp.h"

namespace GameCore::Lua {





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





} // namespace GameCore::Lua

namespace GameCore::Lua {

} // namespace GameCore::Lua

namespace GameCore::Lua {

} // namespace GameCore::Lua

namespace GameCore::Lua {

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cda220
int32 IPlayerGreatPeoplePoints::lChangePointsTotal(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
#ifdef _MSC_VER
    const auto personClass = static_cast<GameCore::GreatPersonClassTypes>(lua_tointeger(L, 2));
    instance->ChangePointsTotal(personClass, FixedPointT<8u>(lua_tointeger(L, 3)));
#else
    instance->ChangePointsTotal(static_cast<GameCore::GreatPersonClassTypes>(lua_tointeger(L, 2)), FixedPointT<8u>(lua_tointeger(L, 3)));
#endif
    return 0;
}

// Linux XP2 RVA 0x2cda190
int32 IPlayerGreatPeoplePoints::lSetPointsTotal(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto value = lua_tointeger(L, 2);
    const auto value2 = lua_tointeger(L, 3);
    instance->ChangePointsTotal(static_cast<GameCore::GreatPersonClassTypes>(value), FixedPointT<8u>(value2) - instance->GetPointsTotal(static_cast<GameCore::GreatPersonClassTypes>(value)));
    return 0;
}

} // namespace GameCore::Lua
