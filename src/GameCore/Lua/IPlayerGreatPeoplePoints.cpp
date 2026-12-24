#include "GameCore/Lua/IPlayerGreatPeoplePoints.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd62b0
const char * IPlayerGreatPeoplePoints::GetTypeName() { return "PlayerGreatPeoplePoints"; }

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
