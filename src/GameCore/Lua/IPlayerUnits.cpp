#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Lua/IPlayerUnits.hpp"
#include "GameCore/Lua/IUnit.hpp"
#include "GameCore/Lua/ScriptUnits.hpp"
#include "GameCore/Unit/Promotions.hpp"

namespace GameCore::Lua {

namespace {
Simulation::UnitTraining& rosterTraining(lua_State* L) {
    auto* player = IPlayerUnits::GetInstance(L, 1);
    if (player->unit_manager) return player->unit_manager->training;
    const auto& services = ScriptMapBindings::Get(L).upgrades;
    auto it = services.find(player->treasury.GetPlayer());
    if (it == services.end() || !it->second || &it->second->grants != &unitGrants(L))
        luaL_error(L, "Unit training is not bound to this owner.");
    return it->second->RequireExecution(player->treasury.GetPlayer()).training;
}
} // namespace

// Linux XP2 RVA 0x2cde050
void IPlayerUnits::PushMethods(lua_State* L, int t) {
    lua_pushcclosure(L, lMembersAux, 0);
    GameCore::Lua::detail::setMethod(L, t, "Members", lMembers, 1);
    GameCore::Lua::detail::setMethod(L, t, "GetCount", lGetCount);
    GameCore::Lua::detail::setMethod(L, t, "FindID", lFindID);
    GameCore::Lua::detail::setMethod(L, t, "Create", lCreate);
    GameCore::Lua::detail::setMethod(L, t, "Destroy", lDestroy);
    GameCore::Lua::detail::setMethod(L, t, "IsBuildDisabled", lIsBuildDisabled);
    GameCore::Lua::detail::setMethod(L, t, "SetBuildDisabled", lSetBuildDisabled);
    GameCore::Lua::detail::setMethod(L, t, "RecomputeCost", lRecomputeCost);
    GameCore::Lua::detail::setMethod(L, t, "RecomputeAllCosts", lRecomputeAllCosts);
}

// Linux XP2 RVA 0x2cde210
int32_t IPlayerUnits::lMembersAux(lua_State* L) {
    auto& units = GetInstance(L, 1)->GetList();
    const auto cursor = int(lua_tointeger(L, 2));
    if (cursor > 0xffff) return 0;
    auto it = cursor <= 0 ? units.begin() : units.lower_bound(cursor);
    if (it == units.end()) return 0;
    lua_pushinteger(L, (it->first & 0xffffu) + 1);
    IUnit::Push(L, const_cast<Unit::Instance*>(&it->second));
    return 2;
}

// Linux XP2 RVA 0x2cde2a0
int32_t IPlayerUnits::lMembers(lua_State* L) {
    lua_pushvalue(L, detail::globals - 1);
    lua_pushvalue(L, 1);
    lua_pushinteger(L, 0);
    return 3;
}

// Linux XP2 RVA 0x2cde2d0
int32_t IPlayerUnits::lGetCount(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1)->GetList().size());
    return 1;
}

// Linux XP2 RVA 0x2cde310
int32_t IPlayerUnits::lFindID(lua_State* L) {
    auto* player = GetInstance(L, 1);
    IUnit::Push(L, player->FindByID(lua_tointeger(L, 2)));
    return 1;
}

// Linux XP2 RVA 0x2cde360
int32_t IPlayerUnits::lCreate(lua_State* L) {
    auto* player = GetInstance(L, 1);
    const auto type = uint32_t(lua_tointeger(L, 2));
    const int x = luaL_optinteger(L, 3, -1);
    const int y = luaL_optinteger(L, 4, -1);
    auto& grants = unitGrants(L);
    Unit::Instance* unit = nullptr;
    if (type != UINT32_MAX && type < grants.GetCount()) {
        const auto hash = grants.At(type)->hash;
        const auto owner = player->treasury.GetPlayer();
        unit = x < 0 || y < 0 ? grants.Create(owner, hash)
                              : unitManager(L).Create(owner, hash, x, y);
    }
    IUnit::Push(L, unit);
    return 1;
}

// Linux XP2 RVA 0x2cde440
int32_t IPlayerUnits::lDestroy(lua_State* L) {
    auto* player = GetInstance(L, 1);
    auto* unit = IUnit::GetInstance(L, 2);
    if (unit && std::ranges::any_of(player->units, [unit](const auto& row) { return &row.second == unit; }))
        unitManager(L).world.Destroy(unit);
    return 0;
}

// Linux XP2 RVA 0x2cde4a0
int32_t IPlayerUnits::lIsBuildDisabled(lua_State* L) {
    auto& costs = rosterTraining(L).player;
    lua_pushboolean(L, costs.IsBuildDisabled(Args::toValue<int>(L, 2)));
    return 1;
}

// Linux XP2 RVA 0x2cde4b0
int32_t IPlayerUnits::lSetBuildDisabled(lua_State* L) {
    auto& costs = rosterTraining(L).player;
    const int type = Args::toValue<int>(L, 2);
    const bool disabled = Args::toValue<bool>(L, 3);
    if (uint32_t(type) >= costs.build_disabled.size()) return luaL_error(L, "Invalid unit index.");
    costs.SetBuildDisabled(type, disabled);
    return 0;
}

// Linux XP2 RVA 0x2cde4c0
int32_t IPlayerUnits::lRecomputeCost(lua_State* L) {
    auto& training = rosterTraining(L);
    const int type = Args::toValue<int>(L, 2);
    if (!training.creation || uint32_t(type) >= training.definitions.size())
        return luaL_error(L, "Missing unit cost inputs.");
    lua_pushinteger(L, training.creation->RecomputeCost(training, type));
    return 1;
}

// Linux XP2 RVA 0x2cde4d0
int32_t IPlayerUnits::lRecomputeAllCosts(lua_State* L) {
    auto* manager = GetInstance(L, 1)->unit_manager;
    if (!manager || (!manager->training.definitions.empty() && !manager->training.creation))
        return luaL_error(L, "Missing unit cost inputs.");
    manager->RecomputeAllCosts();
    return 0;
}

// Linux XP2 RVA 0x2cd6210
const char* IPlayerUnits::GetTypeName() { return "PlayerUnits"; }

// Linux XP2 RVA 0x2cde490
void IPlayerUnits::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
