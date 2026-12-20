#include "GameCore/City/Instance.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/Game/Instance/ComponentEntry.hpp"
#include "DistrictAmountEffectFixture.hpp"
#include "GameCore/City/Combat.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameEffects/Effects/CityCombat.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "AmountEffectFixture.hpp"

#include <cstdint>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
using namespace Simulation;
using namespace Simulation::CityCombat;

void check(bool value, const char* label) {
    if (!value) throw std::runtime_error(label);
}

void numeric_effects() {
    Test::CityProductionFixture f;
    const auto& c = f.city.GetCombat();
    const auto test = [&]<class Effect>(Effect, auto get) {
        auto effect = Test::CreateAmount<Effect>(f, "-1.00390625");
        check(effect->Apply(f.subject, 0) && (c.*get)() == -2, "arithmetic Q8 shift");
        check(effect->Apply(f.subject, 0) && (c.*get)() == -4, "stack signed amount");
        check(effect->Remove(f.subject, 0) && (c.*get)() == -2 && effect->Remove(f.subject, 0) && !(c.*get)(),
              "remove each grant independently");
        f.definition->arguments.clear();
        check(effect->Initialize(f.params) && effect->Apply(f.subject, 0) && !(c.*get)(),
              "missing amount resets to zero");
    };
    test(GameEffects::Effects::AdjustCityHitPoints{}, &GameCore::City::Combat::GetHitPointsModifier);
    test(GameEffects::Effects::AdjustCityInnerDefense{}, &GameCore::City::Combat::GetInnerDefenseStrengthModifier);
    test(GameEffects::Effects::AdjustCityOuterDefense{}, &GameCore::City::Combat::GetOuterDefenseStrengthModifier);
    test(GameEffects::Effects::AdjustCityRangedStrike{}, &GameCore::City::Combat::GetRangedStrikeStrengthModifier);
    test(GameEffects::Effects::AdjustCityAirDefenseBonus{}, &GameCore::City::Combat::GetAntiAirDefenseBonus);
    test(GameEffects::Effects::AdjustCityCombatBonus{}, &GameCore::City::Combat::GetCityCombatBonus);
    test(GameEffects::Effects::AdjustCityFriendlyCombatBonus{}, &GameCore::City::Combat::GetCityFriendlyCombatBonus);
}

void walls() {
    Test::CityProductionFixture f;
    RangedOperations::CityWalls walls{f.city};
    auto bypass = Test::CreateAmount<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses>(f, nullptr);
    auto melee = Test::CreateAmount<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses>(f, "0");
    constexpr auto bypassField = "m_iPreventBypassOuterDefenses";
    constexpr auto meleeField = "m_iPreventMeleeAttackOuterDefenses";
    Test::ComponentDirty(f, meleeField) = false;
    check(Test::ApplyAmount(f, bypass, bypassField) && !Test::ComponentDirty(f, meleeField) &&
          Test::ApplyAmount(f, bypass, bypassField) && Test::ApplyAmount(f, melee, meleeField) &&
          Test::RemoveAmount(f, bypass, bypassField) && walls.GetPreventBypassOuterDefenses() &&
          walls.GetPreventMeleeAttackOuterDefenses(), "independent archive edits and stacked protections");
    check(Test::RemoveAmount(f, bypass, bypassField) && !walls.GetPreventBypassOuterDefenses() &&
          walls.GetPreventMeleeAttackOuterDefenses(), "last bypass protection removed");
    check(Test::RemoveAmount(f, melee, meleeField) && Test::RemoveAmount(f, melee, meleeField) &&
          f.city.prevent_melee == -1 && !walls.GetPreventMeleeAttackOuterDefenses(), "signed count below zero");
}

void urban() {
    Test::CityProductionFixture f;
    auto& player = f.cities.players.at(0);
    player.owner->id = 0;
    auto subject = f.objects.MakeObject(player.owner);
    PlayerBuildingProduction buildings;
    auto& rules = f.transfers.city_rules.at(0);
    player.production = &buildings;
    BuildingProduction production{};
    production.player = &buildings;
    f.queue.effects.buildings = &production;
    std::optional<Int> hp[] = {100};
    f.city.buildings.SetBuildingLocation(0, f.p->index);
    CityDefenses defenses{.urban_defenses = 999, .building_hit_points = hp};
    const auto outer = [&] { return f.city.GetCombat().GetOuterDefenseHitPoints(defenses, f.city.buildings); };
    std::vector<Int> reports;
    rules.report = [&](auto event, auto owner, auto value) {
        check(event == 0x93556d2d && owner == 0 && buildings.GetCityUrbanDefenses() == value,
              "urban write before report");
        reports.push_back(value);
    };
    auto hit = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustCityHitPoints>(f, "2");
    check(hit->Apply(f.subject, 0) && outer() == 102, "building plus city modifier");
    auto effect = Test::CreateAmount<GameEffects::Effects::AdjustCitiesUrbanDefenses>(
        f, "400.99609375", "DefenseValue");
    f.definition->arguments.clear();
    check(effect->Apply(subject, 1) && outer() == 402, "urban defenses replace building sum");
    defenses.free_cities = true;
    defenses.free_city_defenses = 30;
    check(outer() == 32, "free cities use local defenses");
    defenses.free_cities = false;
    check(effect->Remove(subject, 1) && outer() == 102 &&
          effect->Initialize(f.params) && effect->Apply(subject, 2) && effect->Remove(subject, 2) &&
          outer() == 3, "missing DefenseValue resets to zero and removing zero gives one");
    f.definition->arguments = {{"DefenseValue", "-0.00390625"}};
    check(effect->Initialize(f.params) && effect->Apply(subject, 3) && outer() == 102 &&
          effect->Remove(subject, 3) && reports == std::vector<Int>{400, 0, 0, 1, -1, 0},
          "negative urban defense falls back to buildings and clears on removal");
}

void attacks() {
    Test::CityProductionFixture f;
    GameCore::District::Combat first{200}, second{100};
    const std::uint32_t ids[] = {2, 4};
    CityDefenses defs{.urban_defenses = 30, .max_ranged_strength_trained = 10, .districts = ids,
        .find_district = [&](auto id) { return id == 2 ? &first : &second; }};
    CityRangeAttack::District center{{0, 2}, f.city.GetLocation(), f.city, first, defs, 2, true};
    CityRangeAttack::District other{{0, 4}, f.p->location, f.city, second, defs, 3, true};
    const auto& c = f.city.GetCombat();
    Test::DistrictAmountFixture district{f};
    GameCore::Player::Districts owner{};
    GameCore::City::Districts production{owner, f.yields, {}};
    f.queue.effects.districts = &production;
    auto count = Test::CreateAmount<GameEffects::Effects::AdjustCityAttacksPerTurn>(f, "2.00390625");
    check(!count->Apply(f.subject, 0) && c.GetAttacksPerTurn() == 1, "missing center");
    PlotYield::DistrictState state{0, true};
    DistrictWork work{state, f.map.GetPlotIndex(f.city.GetLocation())};
    work.defenses = &first;
    production.districts.push_back(&work);
    check(count->Apply(f.subject, 0) && c.GetAttacksPerTurn() == 3 &&
          first.attacks_remaining == 2 && !second.attacks_remaining, "immediate change only at center");
    c.Restore(defs, f.city.buildings);
    check(first.attacks_remaining == 3 && second.attacks_remaining == 3, "allowance on next restoration");
    center.ChangeRemainingAttackCount(-2);
    check(count->Remove(f.subject, 0) && !first.attacks_remaining && second.attacks_remaining == 3 &&
          c.GetAttacksPerTurn() == 1, "center count floors after expenditure");
    f.definition->arguments = {{"Amount", "-1.00390625"}};
    check(count->Initialize(f.params) && count->Apply(f.subject, 0) && c.GetAttacksPerTurn() == -1 &&
          !first.attacks_remaining && count->Remove(f.subject, 0) && first.attacks_remaining == 2,
          "allowance is signed but remaining count clamps");
    auto range = Test::CreateAmount<GameEffects::Effects::AdjustDistrictAttackRange>(district, "1.99609375");
    district.site.work.SetCityID(999);
    check(!range->Apply(district.subject, 0) && !range->Remove(district.subject, 0) &&
          !c.GetAttackRangeModifier(), "missing district city rejects effect");
    district.site.work.SetCity(f.city);
    check(range->Apply(district.subject, 0) && center.GetAttackRange() == 3 && other.GetAttackRange() == 4,
          "one city range shared by both districts");
    auto strength = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustCityRangedStrike>(f, "-10");
    check(strength->Apply(f.subject, 0) && !center.Strength() &&
          !center.GetAttackRange() && !other.GetAttackRange(), "strength gates modified range");
    check(strength->Remove(f.subject, 0) && range->Remove(district.subject, 0) && center.Strength() == 10 * 256 &&
          center.GetAttackRange() == 2 && other.GetAttackRange() == 3, "restored definition ranges");
}

void siege() {
    Test::CityProductionFixture f;
    Int inner = 0, outer = 0, queries = 0;
    TurnDistrict state{3, inner, outer};
    Components::Context context;
    Components::Game game{context, {}};
    GameCore::Unit::Manager::RegisterComponent(game, "UnitManager", [&] {
        return GameCore::Unit::Manager::CreateComponent(f.cities).release();
    });
    game.AddComponent(game.m_kComponentRegistry.front().m_kCreator(), "UnitManager");
    f.game.components = &game;
    f.city.EditDistricts().Initialize(f.city, f.cities);
    auto& manager = *GameCore::Unit::Manager::Edit(game);
    auto& c = f.city.EditCombat();
    const auto location = f.city.GetLocation();
    manager.districts.emplace(f.map.GetPlotIndex(location), UnitLifetime::District{f.city.key, state});
    std::vector<bool> reports;
    manager.report_siege = [&](WorkerCityID key, bool value) {
        check(key == f.city.key && state.besieged == value && c.HasSiegeProtection() != value,
              "protection committed before recomputation and siege report");
        reports.push_back(value);
    };
    manager.best_defender = [&](Int owner, PlotCoord at) {
        check(!c.HasSiegeProtection() && owner == 0 && at == location, "query follows unprotection");
        ++queries;
        return true;
    };
    c.SetSiegeProtection(false);
    c.SetSiegeProtection(false);
    check(queries == 2 && reports == std::vector<bool>{true}, "equal protection still recomputes");
    auto& districts = Test::ComponentDirty(f, "m_kDistricts");
    districts = false;
    Simulation::Test::CheckBoolean<GameEffects::Effects::AdjustCitySiegeProtection>(
        f, f.subject, "Protected", false, [&] { return c.HasSiegeProtection(); }, &Simulation::Test::ComponentDirty(f, "m_kCombat"));
    check(districts && state.besieged && queries == 5 &&
          reports == std::vector<bool>{true, false, true, false, true},
          "each write recomputes siege and only state changes report");
    f.game.components = nullptr;
}

} // namespace

int main() {
    try {
        numeric_effects();
        walls();
        urban();
        attacks();
        siege();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
