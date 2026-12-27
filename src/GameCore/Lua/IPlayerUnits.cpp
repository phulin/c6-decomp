#include "GameCore/Lua/IPlayerUnits.hpp"
#include "GameCore/Lua/IUnit.hpp"
#include "GameCore/Player/Units.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "RecycledIDContainer.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/InitializationParameters.hpp"

namespace GameCore::Lua {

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

// Linux XP2 RVA 0x2cde4a0
int32 IPlayerUnits::lIsBuildDisabled(lua_State* L) {
    return BasicLuaMethod(L, &Player::Units::IsBuildDisabled);
}

// Linux XP2 RVA 0x2cde4b0
int32 IPlayerUnits::lSetBuildDisabled(lua_State* L) {
    return BasicLuaMethod(L, &Player::Units::SetBuildDisabled);
}

// Linux XP2 RVA 0x2cde4c0
int32 IPlayerUnits::lRecomputeCost(lua_State* L) {
    return BasicLuaMethod(L, &Player::Units::RecomputeCost);
}

// Linux XP2 RVA 0x2cde4d0
int32 IPlayerUnits::lRecomputeAllCosts(lua_State* L) {
    return BasicLuaMethod(L, &Player::Units::RecomputeAllCosts);
}

// Linux XP2 RVA 0x2cde210
int32 IPlayerUnits::lMembersAux(lua_State* L) {
    auto* collection = GetInstance(L, 1, true);
    int index = lua_tointeger(L, 2);
    const auto& list = collection->GetList();
    const auto* member = index ? list.NextIndex(&index) : list.BeginIndex(&index);
    if (!member) return 0;
    lua_pushinteger(L, index);
    IUnit::Push(L, const_cast<Unit::Instance*>(member));
    return 2;
}

// Linux XP2 RVA 0x2cde2d0
int32 IPlayerUnits::lGetCount(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetList().Size());
    return 1;
}

// Linux XP2 RVA 0x2cde310
int32 IPlayerUnits::lFindID(lua_State* L) {
    IUnit::Push(L, GetInstance(L, 1, true)->Find(uint(lua_tointeger(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x2cde360
int32 IPlayerUnits::lCreate(lua_State* L) {
    auto* pkInstance = GetInstance(L, 1, true);
    const UnitTypes eUnitType = static_cast<UnitTypes>(lua_tointeger(L, 2));
    const int iPlotX = luaL_optinteger(L, 3, -1);
    const int iPlotY = luaL_optinteger(L, 4, -1);
    if (eUnitType == UnitTypes(-1) ||
        static_cast<uint32>(eUnitType) >= Definitions::GetUnitDefinitions().GetCount()) {
        IUnit::Push(L, nullptr);
        return 1;
    }

    Unit::InitializationParameters kParameters;
    kParameters.m_eUnitTypeHash =
        Definitions::GetUnitDefinitions().At(static_cast<uint32>(eUnitType))->GetTypeHash();
    Unit::Instance* pkUnit;
    if (iPlotX >= 0 && iPlotY >= 0)
        pkUnit = pkInstance->Create(kParameters, iPlotX, iPlotY, nullptr);
    else
        pkUnit = pkInstance->Create(kParameters);
    IUnit::Push(L, pkUnit);
    return 1;
}

// Linux XP2 RVA 0x2cde440
int32 IPlayerUnits::lDestroy(lua_State* L) {
    auto* collection = GetInstance(L, 1, true);
    if (auto* member = IUnit::GetInstance(L, 2, true))
        collection->Destroy(member);
    return 0;
}

} // namespace GameCore::Lua
