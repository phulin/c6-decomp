#include "GameCore/Lua/IPlayerUnits.hpp"
#include "GameCore/Lua/IUnit.hpp"
#include "GameCore/Player/Units.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd6210
const char * IPlayerUnits::GetTypeName() { return "PlayerUnits"; }

// Linux XP2 RVA 0x2cde490
void IPlayerUnits::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cde050
void IPlayerUnits::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lMembersAux, 0, "lMembersAux", 0);
    hks_pushnamedcclosure(L, lMembers, 1, "lMembers", 0);
    lua_setfield(L, t, "Members");
    hks_pushnamedcclosure(L, lGetCount, 0, "lGetCount", 0);
    lua_setfield(L, t, "GetCount");
    hks_pushnamedcclosure(L, lFindID, 0, "lFindID", 0);
    lua_setfield(L, t, "FindID");
    hks_pushnamedcclosure(L, lCreate, 0, "lCreate", 0);
    lua_setfield(L, t, "Create");
    hks_pushnamedcclosure(L, lDestroy, 0, "lDestroy", 0);
    lua_setfield(L, t, "Destroy");
    hks_pushnamedcclosure(L, lIsBuildDisabled, 0, "lIsBuildDisabled", 0);
    lua_setfield(L, t, "IsBuildDisabled");
    hks_pushnamedcclosure(L, lSetBuildDisabled, 0, "lSetBuildDisabled", 0);
    lua_setfield(L, t, "SetBuildDisabled");
    hks_pushnamedcclosure(L, lRecomputeCost, 0, "lRecomputeCost", 0);
    lua_setfield(L, t, "RecomputeCost");
    hks_pushnamedcclosure(L, lRecomputeAllCosts, 0, "lRecomputeAllCosts", 0);
    lua_setfield(L, t, "RecomputeAllCosts");
}

// Linux XP2 RVA 0x2cde2a0
int32 IPlayerUnits::lMembers(lua_State* L) {
    lua_pushvalue(L, -10003);
    lua_pushvalue(L, 1);
    lua_pushinteger(L, 0);
    return 3;
}

} // namespace GameCore::Lua
