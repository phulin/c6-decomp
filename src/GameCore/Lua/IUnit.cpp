#include "Simulation/Stats/Units.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Lua/IUnit.hpp"
#include "GameCore/Lua/IUnitAbility.hpp"
#include "GameCore/Lua/IUnitExperience.hpp"
#include "GameCore/Lua/IUnitGreatPerson.hpp"
#include "GameCore/Lua/IUnitReligion.hpp"
#include "GameCore/Lua/ScriptUnits.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Unit/Rebase.hpp"
#include "GameCore/Unit/Operations/ReligiousActions.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::Lua {

namespace {
int operationHash(lua_State* L, int index) {
    if (!Context::Globals::GetContext() || !Context::Globals::GetDefinitions())
        return luaL_error(L, "Unit operation definitions are unavailable.");
    return int(Types::GetHash(UnitOperationTypes(index)));
}

auto& movement(lua_State* L, const Unit::Instance& unit) {
    return unitGrants(L).players.at(unit.owner).movement;
}

const auto* formation(lua_State* L, const Unit::Instance& unit) {
    return movement(L, unit).GetFormation(unit.id);
}

Simulation::Stats::Unit combatView(lua_State* L, const Unit::Instance& unit) {
    const auto& moving = movement(L, unit).units.at(unit.id);
    return {unit.health, unit.type, moving.domain, moving.ranged_combat, moving.bombard_combat,
            unit.health.ranged_modifier, unit.health.GetBombardStrengthModifier(), unit.levied, unit.military_formation == -1};
}

const GameCore::Unit::Operations::Manager& orders(lua_State* L, const Unit::Instance& unit) {
    auto& services = ScriptMapBindings::Get(L).rebases;
    const auto it = services.find(unit.owner);
    auto* member = it != services.end() && it->second
        ? it->second->Find(Simulation::UnitLifetime::GetComponentID(unit)) : nullptr;
    if (!member || !member->manager || &member->manager->operations != &unit.operations)
        luaL_error(L, "Unit operations are not bound to this unit.");
    return *member->manager;
}
} // namespace

// Linux XP2 RVA 0x2ce1050
void IUnit::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetID", lGetID);
    GameCore::Lua::detail::setMethod(L, t, "GetX", lGetX);
    GameCore::Lua::detail::setMethod(L, t, "GetY", lGetY);
    GameCore::Lua::detail::setMethod(L, t, "GetType", lGetType);
    GameCore::Lua::detail::setMethod(L, t, "GetTypeHash", lGetTypeHash);
    GameCore::Lua::detail::setMethod(L, t, "GetLocation", lGetLocation);
    GameCore::Lua::detail::setMethod(L, t, "GetOwner", lGetOwner);
    GameCore::Lua::detail::setMethod(L, t, "GetOriginalOwner", lGetOriginalOwner);
    GameCore::Lua::detail::setMethod(L, t, "GetDamage", lGetDamage);
    GameCore::Lua::detail::setMethod(L, t, "ChangeDamage", lChangeDamage);
    GameCore::Lua::detail::setMethod(L, t, "SetDamage", lSetDamage);
    GameCore::Lua::detail::setMethod(L, t, "GetMaxDamage", lGetMaxDamage);
    GameCore::Lua::detail::setMethod(L, t, "GetMaxMoves", lGetMaxMoves);
    GameCore::Lua::detail::setMethod(L, t, "GetComponentID", lGetComponentID);
    GameCore::Lua::detail::setMethod(L, t, "GetExtraMoves", lGetExtraMoves);
    GameCore::Lua::detail::setMethod(L, t, "ChangeExtraMoves", lChangeExtraMoves);
    GameCore::Lua::detail::setMethod(L, t, "GetMovesRemaining", lGetMovesRemaining);
    GameCore::Lua::detail::setMethod(L, t, "ChangeMovesRemaining", lChangeMovesRemaining);
    GameCore::Lua::detail::setMethod(L, t, "GetName", lGetName);
    GameCore::Lua::detail::setMethod(L, t, "GetDomain", lGetDomain);
    GameCore::Lua::detail::setMethod(L, t, "GetExperience", lGetExperience);
    GameCore::Lua::detail::setMethod(L, t, "SetFortifyTurns", lSetFortifyTurns);
    GameCore::Lua::detail::setMethod(L, t, "GetFortifyTurns", lGetFortifyTurns);
    GameCore::Lua::detail::setMethod(L, t, "GetUpgradeCost", lGetUpgradeCost);
    GameCore::Lua::detail::setMethod(L, t, "IsGreatPerson", lIsGreatPerson);
    GameCore::Lua::detail::setMethod(L, t, "IsDelayedDeath", lIsDelayedDeath);
    GameCore::Lua::detail::setMethod(L, t, "IsDead", lIsDead);
    GameCore::Lua::detail::setMethod(L, t, "IsReadyToAutomate", lIsReadyToAutomate);
    GameCore::Lua::detail::setMethod(L, t, "IsReadyToSelect", lIsReadyToSelect);
    GameCore::Lua::detail::setMethod(L, t, "IsReadyToMove", lIsReadyToMove);
    GameCore::Lua::detail::setMethod(L, t, "IsEmbarked", lIsEmbarked);
    GameCore::Lua::detail::setMethod(L, t, "IsHuman", lIsHuman);
    GameCore::Lua::detail::setMethod(L, t, "HasPendingOperations", lHasPendingOperations);
    GameCore::Lua::detail::setMethod(L, t, "HasMovedIntoZOC", lHasMovedIntoZOC);
    GameCore::Lua::detail::setMethod(L, t, "HasHiddenVisibility", lHasHiddenVisibility);
    GameCore::Lua::detail::setMethod(L, t, "IgnoresZOC", lIgnoresZOC);
    GameCore::Lua::detail::setMethod(L, t, "GetCombat", lGetCombat);
    GameCore::Lua::detail::setMethod(L, t, "GetRangedCombat", lGetRangedCombat);
    GameCore::Lua::detail::setMethod(L, t, "GetBombardCombat", lGetBombardCombat);
    GameCore::Lua::detail::setMethod(L, t, "GetAntiAirCombat", lGetAntiAirCombat);
    GameCore::Lua::detail::setMethod(L, t, "GetRange", lGetRange);
    GameCore::Lua::detail::setMethod(L, t, "GetMovementMovesRemaining", lGetMovementMovesRemaining);
    GameCore::Lua::detail::setMethod(L, t, "GetFormationMovesRemaining", lGetFormationMovesRemaining);
    GameCore::Lua::detail::setMethod(L, t, "GetAttacksRemaining", lGetAttacksRemaining);
    GameCore::Lua::detail::setMethod(L, t, "GetFormationMaxMoves", lGetFormationMaxMoves);
    GameCore::Lua::detail::setMethod(L, t, "GetBuildCharges", lGetBuildCharges);
    GameCore::Lua::detail::setMethod(L, t, "GetDisasterCharges", lGetDisasterCharges);
    GameCore::Lua::detail::setMethod(L, t, "GetParkCharges", lGetParkCharges);
    GameCore::Lua::detail::setMethod(L, t, "GetActionCharges", lGetActionCharges);
    GameCore::Lua::detail::setMethod(L, t, "SetActionCharges", lSetActionCharges);
    GameCore::Lua::detail::setMethod(L, t, "ChangeActionCharges", lChangeActionCharges);
    GameCore::Lua::detail::setMethod(L, t, "IsHero", lIsHero);
    GameCore::Lua::detail::setMethod(L, t, "GetHeroClassType", lGetHeroClassType);
    GameCore::Lua::detail::setMethod(L, t, "GetMilitaryFormation", lGetMilitaryFormation);
    GameCore::Lua::detail::setMethod(L, t, "SetMilitaryFormation", lSetMilitaryFormation);
    GameCore::Lua::detail::setMethod(L, t, "GetFormationClass", lGetFormationClass);
    GameCore::Lua::detail::setMethod(L, t, "GetFormationUnitCount", lGetFormationUnitCount);
    GameCore::Lua::detail::setMethod(L, t, "GetFormationID", lGetFormationID);
    GameCore::Lua::detail::setMethod(L, t, "GetFormationUnits", lGetFormationUnits);
    GameCore::Lua::detail::setMethod(L, t, "GetFormationUnitIDs", lGetFormationUnitIDs);
    GameCore::Lua::detail::setMethod(L, t, "GetReligion", lGetReligion);
    GameCore::Lua::detail::setMethod(L, t, "GetAbility", lGetAbility);
    GameCore::Lua::detail::setMethod(L, t, "GetGreatPerson", lGetGreatPerson);
    GameCore::Lua::detail::setMethod(L, t, "GetProperty", lGetProperty);
    GameCore::Lua::detail::setMethod(L, t, "GetProperties", lGetProperties);
    GameCore::Lua::detail::setMethod(L, t, "SetProperty", lSetProperty);
    GameCore::Lua::detail::setMethod(L, t, "GetOperationType", lGetOperationType);
    GameCore::Lua::detail::setMethod(L, t, "GetOperationParameter", lGetOperationParameter);
    GameCore::Lua::detail::setMethod(L, t, "GetParentID", lGetParentID);
    GameCore::Lua::detail::setMethod(L, t, "GetChildIDs", lGetChildIDs);
}

// Linux XP2 RVA 0x2ce1c70
int32_t IUnit::lGetID(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    lua_pushinteger(L, int(unit->GetID()));
    return 1;
}

// Linux XP2 RVA 0x2ce1ca0
int32_t IUnit::lGetX(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    lua_pushinteger(L, int(unit->GetX()));
    return 1;
}

// Linux XP2 RVA 0x2ce1cd0
int32_t IUnit::lGetY(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    lua_pushinteger(L, int(unit->GetY()));
    return 1;
}

// Linux XP2 RVA 0x2ce1d00
int32_t IUnit::lGetType(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    lua_pushinteger(L, int(unit->GetType()));
    return 1;
}

// Linux XP2 RVA 0x2ce1d30
int32_t IUnit::lGetTypeHash(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    lua_pushinteger(L, int(unit->GetDefinition(unitGrants(L))->hash));
    return 1;
}

// Linux XP2 RVA 0x2ce1d90
int32_t IUnit::lGetLocation(lua_State* L) {
    ::Lua::Details::Push(L, GetInstance(L, 1)->GetLocation());
    return 1;
}

// Linux XP2 RVA 0x2ce1dc0
int32_t IUnit::lGetOwner(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    lua_pushinteger(L, int(unit->GetOwner()));
    return 1;
}

// Linux XP2 RVA 0x2ce1df0
int32_t IUnit::lGetOriginalOwner(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    lua_pushinteger(L, movement(L, *unit).units.at(unit->id).GetOriginalOwner());
    return 1;
}

// Linux XP2 RVA 0x2ce1e20
int32_t IUnit::lGetDamage(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    lua_pushinteger(L, int(unit->health.damage));
    return 1;
}

// Linux XP2 RVA 0x2ce1e50
int32_t IUnit::lChangeDamage(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    const int amount = int(lua_tointeger(L, 2));
    unit->health.ChangeDamage(amount, unitServices(L, *unit).health);
    return 0;
}

// Linux XP2 RVA 0x2ce1e90
int32_t IUnit::lSetDamage(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    const int amount = int(lua_tointeger(L, 2));
    unit->health.SetDamage(amount, unitServices(L, *unit).health);
    return 0;
}

// Linux XP2 RVA 0x2ce1ed0
int32_t IUnit::lGetMaxDamage(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    lua_pushinteger(L, int(unit->health.max_damage));
    return 1;
}

// Linux XP2 RVA 0x2ce1f00
int32_t IUnit::lGetMaxMoves(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    const auto& moving = unitGrants(L).players.at(unit->owner).movement.units.at(unit->id);
    lua_pushinteger(L, moving.GetMaxMoves());
    return 1;
}

// Linux XP2 RVA 0x2ce1f30
int32_t IUnit::lGetComponentID(lua_State* L) {
    ::Lua::Details::Push(L, Simulation::UnitLifetime::GetComponentID(*GetInstance(L, 1)));
    return 1;
}

// Linux XP2 RVA 0x2ce1f70
int32_t IUnit::lGetExtraMoves(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    const auto& moving = unitGrants(L).players.at(unit->owner).movement.units.at(unit->id);
    lua_pushinteger(L, moving.GetMovementModifiers().GetExtraMoves());
    return 1;
}

// Linux XP2 RVA 0x2ce1fb0
int32_t IUnit::lChangeExtraMoves(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    const int delta = int(lua_tointeger(L, 2));
    unit->EditMovementModifiers().ChangeExtraMoves(delta);
    return 1; // No push. XP2 returns the current top of the stack.
}

// Linux XP2 RVA 0x2ce2000
int32_t IUnit::lGetMovesRemaining(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    const auto& moving = unitGrants(L).players.at(unit->owner).movement.units.at(unit->id);
    lua_pushinteger(L, FixedPointT<8>::AsInt(moving.GetMovesRemaining()));
    return 1;
}

// Linux XP2 RVA 0x2ce2050
int32_t IUnit::lGetName(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    if (!Context::Globals::GetContext() || !Context::Globals::GetDefinitions())
        return luaL_error(L, "Unit definitions are unavailable.");
    lua_pushstring(L, unit->GetName());
    return 1;
}

// Linux XP2 RVA 0x2ce2080
int32_t IUnit::lGetDomain(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    lua_pushinteger(L, movement(L, *unit).units.at(unit->id).GetDomain());
    return 1;
}

// Linux XP2 RVA 0x2ce20b0
int32_t IUnit::lGetExperience(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    auto& grants = unitGrants(L);
    if (!grants.experience) return luaL_error(L, "Unit experience is not bound.");
    IUnitExperience::Push(L, &grants.GetExperience(*unit));
    return 1;
}

// Linux XP2 RVA 0x2ce20e0
int32_t IUnit::lSetFortifyTurns(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    Simulation::Fortify::SetFortifyTurns(unit->operations, int(lua_tointeger(L, 2)));
    return 0;
}

// Linux XP2 RVA 0x2ce2120
int32_t IUnit::lGetFortifyTurns(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    lua_pushinteger(L, Simulation::Fortify::GetFortifyTurns(unit->operations));
    return 1;
}

// Linux XP2 RVA 0x2ce2150
int32_t IUnit::lGetUpgradeCost(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    lua_pushinteger(L, unitServices(L, *unit).GetUpgradeCost(unit));
    return 1;
}

// Linux XP2 RVA 0x2ce2190
int32_t IUnit::lIsGreatPerson(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    lua_pushboolean(L, unit->IsGreatPerson());
    return 1;
}

// Linux XP2 RVA 0x2ce21c0
int32_t IUnit::lIsDelayedDeath(lua_State* L) {
    lua_pushboolean(L, GetInstance(L, 1)->operations.IsDelayedDeath());
    return 1;
}

// Linux XP2 RVA 0x2ce21f0
int32_t IUnit::lIsDead(lua_State* L) {
    lua_pushboolean(L, GetInstance(L, 1)->health.IsDead());
    return 1;
}

// Linux XP2 RVA 0x2ce2220
int32_t IUnit::lIsReadyToAutomate(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    lua_pushboolean(L, Simulation::UnitState::IsReadyToAutomate(orders(L, *unit)));
    return 1;
}

// Linux XP2 RVA 0x2ce2250
int32_t IUnit::lIsReadyToSelect(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    lua_pushboolean(L, Simulation::UnitState::IsReadyToSelect(orders(L, *unit)));
    return 1;
}

// Linux XP2 RVA 0x2ce2280
int32_t IUnit::lIsReadyToMove(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    lua_pushboolean(L, orders(L, *unit).IsReadyToMove());
    return 1;
}

// Linux XP2 RVA 0x2ce22b0
int32_t IUnit::lIsEmbarked(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    lua_pushboolean(L, movement(L, *unit).units.at(unit->id).IsEmbarked());
    return 1;
}

// Linux XP2 RVA 0x2ce22e0
int32_t IUnit::lIsHuman(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    lua_pushboolean(L, unit->IsHuman(unitGrants(L).game));
    return 1;
}

// Linux XP2 RVA 0x2ce2310
int32_t IUnit::lHasPendingOperations(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    lua_pushboolean(L, unit->operations.HasPendingOperations());
    return 1;
}

// Linux XP2 RVA 0x2ce2340
int32_t IUnit::lHasMovedIntoZOC(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    const auto* group = formation(L, *unit);
    lua_pushboolean(L, group && group->HasMovedIntoZOC());
    return 1;
}

// Linux XP2 RVA 0x2ce2370
int32_t IUnit::lHasHiddenVisibility(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    const auto& moving = movement(L, *unit).units.at(unit->id);
    lua_pushboolean(L, moving.hidden_visibility && !unit->hidden_visibility_forfeited);
    return 1;
}

// Linux XP2 RVA 0x2ce23a0
int32_t IUnit::lIgnoresZOC(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    lua_pushboolean(L, movement(L, *unit).units.at(unit->id).IgnoresZOC());
    return 1;
}

// Linux XP2 RVA 0x2ce23d0
int32_t IUnit::lGetCombat(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    const bool ignoreEmbarkation = lua_gettop(L) >= 2 && lua_toboolean(L, 2);
    lua_pushinteger(L, unit->health.GetCombat(ignoreEmbarkation));
    return 1;
}

// Linux XP2 RVA 0x2ce2430
int32_t IUnit::lGetRangedCombat(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    lua_pushinteger(L, combatView(L, *unit).GetRangedCombat());
    return 1;
}

// Linux XP2 RVA 0x2ce2460
int32_t IUnit::lGetBombardCombat(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    lua_pushinteger(L, combatView(L, *unit).GetBombardCombat());
    return 1;
}

// Linux XP2 RVA 0x2ce2490
int32_t IUnit::lGetAntiAirCombat(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    for (const auto* actor : ScriptMapBindings::Get(L).rangedActors) {
        if (actor && &actor->maintenance.unit.health == &unit->health) {
            lua_pushinteger(L, actor->GetAntiAirCombat());
            return 1;
        }
    }
    return luaL_error(L, "Ranged combat is not bound to this unit.");
}

// Linux XP2 RVA 0x2ce24c0
int32_t IUnit::lGetRange(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    lua_pushinteger(L, unit->range);
    return 1;
}

// Linux XP2 RVA 0x2ce24f0
int32_t IUnit::lGetMovementMovesRemaining(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    const auto& player = unitGrants(L).players.at(unit->owner).movement;
    Args::pushValue(L, FixedPointT<8>::FromRaw(player.units.at(unit->id).GetMovementMovesRemaining()));
    return 1;
}

// Linux XP2 RVA 0x2ce2540
int32_t IUnit::lGetFormationMovesRemaining(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    const auto& player = unitGrants(L).players.at(unit->owner).movement;
    Args::pushValue(L, FixedPointT<8>::FromRaw(player.GetFormationMovesRemaining(unit->id)));
    return 1;
}

// Linux XP2 RVA 0x2ce2590
int32_t IUnit::lGetAttacksRemaining(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    const auto& player = unitGrants(L).players.at(unit->owner).movement;
    lua_pushinteger(L, player.units.at(unit->id).GetAttacksRemaining());
    return 1;
}

// Linux XP2 RVA 0x2ce25c0
int32_t IUnit::lGetFormationMaxMoves(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    const auto& player = unitGrants(L).players.at(unit->owner).movement;
    lua_pushinteger(L, player.GetFormationMaxMoves(unit->id));
    return 1;
}

// Linux XP2 RVA 0x2ce25f0
int32_t IUnit::lGetBuildCharges(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    lua_pushinteger(L, Simulation::Builder::GetBuildCharges(*unit));
    return 1;
}

// Linux XP2 RVA 0x2ce2620
int32_t IUnit::lGetDisasterCharges(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    lua_pushinteger(L, unit->GetDisasterCharges());
    return 1;
}

// Linux XP2 RVA 0x2ce2650
int32_t IUnit::lGetParkCharges(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    lua_pushinteger(L, Simulation::FormationCommands::GetParkCharges(*unit));
    return 1;
}

// Linux XP2 RVA 0x2ce2680
int32_t IUnit::lGetActionCharges(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    lua_pushinteger(L, int(unit->GetActionCharges()));
    return 1;
}

// Linux XP2 RVA 0x2ce26b0
int32_t IUnit::lGetHeroClassType(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    lua_pushinteger(L, GameCore::Unit::Hero(unit).GetClass());
    return 1;
}

// Linux XP2 RVA 0x2ce26f0
int32_t IUnit::lGetMilitaryFormation(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    lua_pushinteger(L, int(unit->military_formation));
    return 1;
}

// Linux XP2 RVA 0x2ce2720
int32_t IUnit::lSetMilitaryFormation(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    const int formation = int(lua_tointeger(L, 2));
    unitServices(L, *unit).RequireExecution(unit->GetOwner()).live.SetMilitaryFormation(*unit, formation);
    return 0;
}

// Linux XP2 RVA 0x2ce2760
int32_t IUnit::lGetFormationClass(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    lua_pushinteger(L, Simulation::Harvest::GetFormationClass(unitGrants(L), *unit));
    return 1;
}

// Linux XP2 RVA 0x2ce2790
int32_t IUnit::lGetFormationUnitCount(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    const auto* group = formation(L, *unit);
    lua_pushinteger(L, group ? int(Simulation::FormationCommands::GetUnitCount(*group)) : -1);
    return 1;
}

// Linux XP2 RVA 0x2ce27c0
int32_t IUnit::lGetFormationID(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    lua_pushinteger(L, unit->GetFormationID(unitGrants(L)));
    return 1;
}

// Linux XP2 RVA 0x2ce27f0
int32_t IUnit::lGetFormationUnits(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    const auto* group = formation(L, *unit);
    if (!group) return 0;
    const auto& members = group->GetUnits();
    lua_createtable(L, int(members.size()), 0);
    int index = 1;
    for (const auto id : members) {
        auto* member = unitManager(L).EditUnit({GameCore::PlayerTypes(group->GetOwner()), id, GameCore::Player::ComponentID::UNIT});
        if (!member) continue;
        Push(L, member);
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x2ce2910
int32_t IUnit::lGetFormationUnitIDs(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    const auto* group = formation(L, *unit);
    if (!group) return 0;
    const auto& members = group->GetUnits();
    lua_createtable(L, int(members.size()), 0);
    int index = 1;
    for (const auto id : members) {
        ::Lua::Details::Push(L, GameCore::Player::ComponentID{GameCore::PlayerTypes(group->GetOwner()), id, GameCore::Player::ComponentID::UNIT});
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x2ce2a10
int32_t IUnit::lGetReligion(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    IUnitReligion::Push(L, &unit->religion);
    return 1;
}

// Linux XP2 RVA 0x2ce2a40
int32_t IUnit::lGetAbility(lua_State* L) {
    IUnitAbility::Push(L, GetInstance(L, 1));
    return 1;
}

// Linux XP2 RVA 0x2ce2a70
int32_t IUnit::lGetGreatPerson(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    IUnitGreatPerson::Push(L, unit);
    return 1;
}

// Linux XP2 RVA 0x2ce2aa0
int32_t IUnit::lGetProperty(lua_State* L) {
    auto* owner = GetInstance(L, 1);
    return Utility::GetProperty(L, 2, owner->GetDynamicProperties());
}

// Linux XP2 RVA 0x2ce2ad0
int32_t IUnit::lGetProperties(lua_State* L) {
    Utility::PushProperties(L, GetInstance(L, 1)->EditDynamicProperties());
    return 1;
}

// Linux XP2 RVA 0x2ce2b20
int32_t IUnit::lSetProperty(lua_State* L) {
    auto* owner = GetInstance(L, 1);
    unsigned key;
    const auto result = Utility::SetProperty(L, 2, owner->EditDynamicProperties(), &key);
    if (result == Utility::PropertyResult::Updated || result == Utility::PropertyResult::Removed) {
        Reporting::Event::Send(Reporting::Event::Type(0xbba42db5), Simulation::UnitLifetime::GetComponentID(*owner), int(key));
    }
    return 0;
}

// Linux XP2 RVA 0x2ce2ba0
int32_t IUnit::lGetOperationType(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    const auto& queue = unit->GetOperationQueue();
    lua_pushinteger(L, queue.empty() ? -1 : operationHash(L, queue.front().runtime_id));
    return 1;
}

// Linux XP2 RVA 0x2ce2c00
int32_t IUnit::lGetOperationParameter(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    if (lua_gettop(L) < 2) return 0;
    const auto key = std::uint32_t(Utility::GetNumberOrHash(L, 2));
    const auto& queue = unit->GetOperationQueue();
    if (queue.empty()) return 0;
    const auto& node = queue.front();
    const auto& actor = orders(L, *unit);
    const auto* handler = actor.FindHandler(node.runtime_id);
    if (!handler) return 0;
    switch (key) {
    case 0x2e3e9c6c: {
        const auto* plot = handler->GetTargetPlot(actor, node);
        if (!plot) return 0;
        lua_pushinteger(L, plot->GetX());
        lua_pushinteger(L, plot->GetY());
        return 2;
    }
    case 0x513d5f37:
    case 0x0b7da8da:
        lua_pushinteger(L, operationHash(L, node.runtime_id));
        break;
    case 0x7d835547:
        lua_pushinteger(L, node.directive);
        break;
    case 0xa783eab4:
        lua_pushinteger(L, node.push_turn);
        break;
    default:
        return 0;
    }
    return 1;
}

// Linux XP2 RVA 0x2ce2d70
int32_t IUnit::lGetParentID(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    const auto parent = unitManager(L).GetPairings().GetParent(Simulation::UnitLifetime::GetComponentID(*unit));
    if (!parent.IsValid()) return 0;
    ::Lua::Details::Push(L, parent);
    return 1;
}

// Linux XP2 RVA 0x2ce2e00
int32_t IUnit::lGetChildIDs(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    const auto& children = unitManager(L).GetPairings().GetChildren(Simulation::UnitLifetime::GetComponentID(*unit));
    if (children.empty()) return 0;
    lua_createtable(L, int(children.size()), 0);
    int index = 1;
    for (const auto& child : children) {
        ::Lua::Details::Push(L, child);
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x2ce2ef0
int32_t IUnit::lChangeMovesRemaining(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    const auto delta = Args::toValue<FixedPointT<8>>(L, 2);
    auto& grants = unitGrants(L);
    auto& player = grants.players.at(unit->owner).movement;
    lua_pushboolean(L, player.ChangeUnitMovesRemaining(unit->id, delta.raw, grants.reports));
    return 1;
}

// Linux XP2 RVA 0x2ce2f00
int32_t IUnit::lSetActionCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::SetActionCharges);
}

// Linux XP2 RVA 0x2ce2f10
int32_t IUnit::lChangeActionCharges(lua_State* L) {
    auto* unit = GetInstance(L, 1);
    const int delta = Args::toValue<int>(L, GetStartingArgIndex());
    Simulation::ReligiousActions::ChangeActionCharges(*unit, delta, unitServices(L, *unit).effects);
    return 0;
}

// Linux XP2 RVA 0x2ce2f20
int32_t IUnit::lIsHero(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::IsHero);
}

// Linux XP2 RVA 0x2cb5600
const char* IUnit::GetTypeName() { return "Unit"; }

// Linux XP2 RVA 0x2ce2ee0
void IUnit::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
