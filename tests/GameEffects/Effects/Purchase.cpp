#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameEffects/Effects/Purchase.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/FoundCity/CityConstruction.hpp"
#include "GameCore/City/Founding.hpp"
#include "AmountEffectFixture.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "Simulation/Modifiers/AmountEffects.hpp"

#include <array>
#include <iostream>
#include <memory>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::PurchaseEffects;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct Fixture {
    GameCore::Game::Techs techs;
    GameCore::Game::Culture culture;
    Policies::Rules policies;
    Initialization::GrantPlayer owner{GameCore::Player::Treasury{1}, GameCore::Player::Religion{1}, GameCore::Player::Techs{techs},
        GameCore::Player::Culture{culture}, Policies::PlayerPolicies{policies}};
    GameCore::City::Instance city{{1, 17}, owner.religion};
    GameCore::City::Gold& gold = city.gold;

    Fixture() { gold.Initialize(city, {4, 3, 2, 5}); }
};

bool detached(const GameCore::City::Gold& g) {
    return !g.record && g.unit_discount.empty() && g.building_discount.empty() &&
           g.unit_faith.empty() && g.building_faith.empty() && g.district_discount.empty() &&
           g.terrain_modifiers.empty();
}

void gold_lifetime() {
    Test::ConstructionFixture f;
    f.gameplay.Initialize(341);
    auto g = GameCore::City::Gold::Construct();
    check(detached(g), "construction supplies a null parent and six empty vectors");
    bool rejected = false;
    try { (void)g.GetCity(); }
    catch (const std::logic_error&) { rejected = true; }
    check(rejected && detached(g), "uninitialized parent access rejected");
    auto& live = f.city.EditGold();
    live.ChangeGoldFromCitizens(7);
    g.Initialize(f.city, {4, 3, 2, 1});
    g.ChangeGoldFromCitizens(-3);
    std::destroy_at(&g);
    std::construct_at(&g);
    check(detached(g) && &live == &f.city.GetGold() && &live.GetCity() == &f.city &&
          live.gold_per_citizen == 7 && f.gameplay.seed == 341 && !f.gameplay.calls,
          "destroying populated vectors leaves the borrowed city and its own gold intact");
}

void gold_assignment() {
    Test::ConstructionFixture f;
    f.gameplay.Initialize(762);
    auto& source = f.city.EditGold();
    source.Initialize(f.city, {2, 1, 2, 3});
    source.unit_discount = {-9, 6};
    source.building_discount = {12};
    source.unit_faith = {2, -1};
    source.building_faith = {1};
    source.district_discount = {4, 14};
    source.terrain_modifiers = {2, 1, -3};
    source.plot_cost_modifier = -10;
    source.siphoned_gold = 26;
    source.purchase_districts = true;
    source.gold_per_citizen = 3;

    GameCore::City::Instance other{{1, 23}, f.grants.State(1).religion,
                             FoundCity::CityConstruction{&f.cities, &f.yields, {2, 1, 0, 0, 0}}};
    auto& target = other.EditGold();
    const Int costs[]{12, 7};
    target.building_costs = costs;
    target.yield_q8 = 471;
    target.park_tourism = 4;
    check(target.rates == &*other.yields && other.yields->gold == &target &&
          &(target = source) == &target && &target.GetCity() == &f.city,
          "assignment returns the receiver and copies the borrowed parent");
    check(target.unit_discount == source.unit_discount && target.building_discount == source.building_discount &&
          target.unit_faith == source.unit_faith && target.building_faith == source.building_faith &&
          target.district_discount == source.district_discount && target.terrain_modifiers == source.terrain_modifiers &&
          target.plot_cost_modifier == -10 && target.siphoned_gold == 26 && target.purchase_districts &&
          target.gold_per_citizen == 3, "all six signed vectors and four scalar values copied");
    source.ChangeUnitCostModifier(0, 12);
    source.SetBuildingFaithPurchaseEnabled(0, false);
    const auto& alias = target;
    check(&(target = alias) == &target && target.unit_discount[0] == -9 && target.building_faith[0] == 1 &&
          target.rates == &*other.yields && target.building_costs.data() == costs &&
          target.yield_q8 == 471 && target.park_tourism == 4, "independent storage and receiver-local inputs");

    target.Reset({-5, 99, true, -8});
    check(detached(target) && target.plot_cost_modifier == -5 && target.siphoned_gold == 99 &&
          target.purchase_districts && target.gold_per_citizen == -8,
          "assignment copies all supplied scalar values from the temporary");
    target = source;
    auto& field = other.archive.variables.at(48);
    field.dirty = false;
    check(!other.ResetArchiveVariable("m_kGrowth") && !other.ResetArchiveVariable("missing") &&
          !detached(target) && other.ResetArchiveVariable("m_kGold") && !field.dirty &&
          !target.plot_cost_modifier && !target.siphoned_gold && !target.purchase_districts &&
          !target.gold_per_citizen, "reset dispatch uses the registered field without an edit or an RNG draw");
    check(detached(target) && target.rates == &*other.yields && other.yields->gold == &target &&
          target.building_costs.data() == costs && target.yield_q8 == 471 && target.park_tourism == 4,
          "archive reset discards the parent and vectors without replacing the receiver's views");
    target.Initialize(other, {1, 2, 0, 2});
    check(&target.GetCity() == &other && !target.plot_cost_modifier && !target.siphoned_gold &&
          !target.purchase_districts && !target.gold_per_citizen && target.building_discount.size() == 2 &&
          target.district_discount.empty() && f.gameplay.seed == 762 && !f.gameplay.calls,
          "initialization supplies scalar state and new definition counts after reset");
}

void gold_founding() {
    Test::ConstructionFixture f;
    f.gameplay.Initialize(81);
    auto& g = f.city.EditGold();
    g.Initialize(f.city, {1, 1, 1, 1});
    g.ChangeUnitCostModifier(0, -8);
    g.ChangeBuildingCostModifier(0, 3);
    g.SetUnitFaithPurchaseEnabled(0, true);
    g.SetBuildingFaithPurchaseEnabled(0, true);
    g.ChangeDistrictCostModifier(0, 5);
    g.terrain_modifiers[0] = -17;
    g.plot_cost_modifier = 4;
    g.ChangeSiphonedGold(7);
    g.purchase_districts = true;
    g.ChangeGoldFromCitizens(2);
    g.DoFoundCity();
    check(&g.GetCity() == &f.city && g.unit_discount[0] == -8 && g.building_discount[0] == 3 &&
          g.unit_faith[0] == 1 && g.building_faith[0] == 1 && g.district_discount[0] == 5 &&
          g.terrain_modifiers[0] == -17 && g.plot_cost_modifier == 4 && g.siphoned_gold == 7 &&
          g.purchase_districts && g.gold_per_citizen == 2 && f.gameplay.seed == 81 && !f.gameplay.calls,
          "the standalone founding hook returns without touching gold or RNG");
}

void gold_state() {
    Fixture f;
    auto& g = f.gold;
    g.ChangeUnitCostModifier(2, INT32_MAX);
    g.ChangeUnitCostModifier(2, 1);
    g.ChangeDistrictCostModifier(1, 12);
    g.ChangeBuildingCostModifier(0, -1);
    g.ChangeGoldFromCitizens(-2);
    check(g.unit_discount[2] == INT32_MIN && g.district_discount[1] == 12 &&
          g.building_discount[0] == -1 && g.gold_per_citizen == -2, "signed cost and citizen changes");
    g.purchase_districts = true;
    g.plot_cost_modifier = 10;
    g.terrain_modifiers[0] = 5;
    g.siphoned_gold = 7;
    g.unit_faith[0] = 2;
    g.building_faith[1] = -1;
    GameCore::City::Instance other{{1, 18}, f.owner.religion};
    g.Initialize(other, {3, 4, 2, 1});
    check(&g.GetCity() == &other && !g.gold_per_citizen && !g.siphoned_gold &&
          !g.purchase_districts && !g.plot_cost_modifier, "rebound and reset gold scalars");
    check(g.unit_discount == std::vector<Int>(3) && g.unit_faith == g.unit_discount &&
          g.building_discount == std::vector<Int>(4) && g.building_faith == g.building_discount &&
          g.district_discount == std::vector<Int>(2) && g.terrain_modifiers == std::vector<Int>(1),
          "resize and clear all six definition lists");
}

struct PurchaseFixture : Test::CityProductionFixture {
    PlayerBuildingProduction replacements;
    GameCore::City::Gold& gold = city.EditGold();

    PurchaseFixture() {
        using namespace GameCore::Definition;
        using namespace GameCore::Definitions;
        gold.Initialize(city, {4, 3, 2, 5});
        auto& units = const_cast<UnitCollection&>(GetUnitDefinitions());
        for (int index : {2, 0, 1}) {
            auto row = std::make_unique<Unit>();
            row->SetCollectionIndex(index);
            row->SetUnitType(index == 0 ? "UNIT_WARRIOR" : index == 1 ? "UNIT_GALLEY" : "UNIT_BUILDER");
            row->SetDomain(index == 1 ? "DOMAIN_SEA" : "DOMAIN_LAND");
            row->SetFormationClass(index == 2 ? "FORMATION_CLASS_CIVILIAN" : "FORMATION_CLASS_LAND_COMBAT");
            units.push_back(std::move(row));
        }
        auto& districts = const_cast<DistrictCollection&>(GetDistrictDefinitions());
        auto center = std::make_unique<District>();
        center->SetDistrictType("DISTRICT_CITY_CENTER");
        center->SetCollectionIndex(1);
        auto& buildings = const_cast<BuildingCollection&>(GetBuildingDefinitions());
        for (int index : {2, 0, 1}) {
            auto row = std::make_unique<Building>();
            row->SetCollectionIndex(index);
            row->SetBuildingType(index == 0 ? "BUILDING_WALLS" : index == 1 ? "BUILDING_BARRACKS" : "BUILDING_CASTLE");
            if (index != 1) row->SetPrereqDistrictReference(center.get());
            buildings.push_back(std::move(row));
        }
        districts.push_back(std::move(center));
        replacements.build_buildings = {1, 1, -1};
        cities.players.at(0).production = &replacements;
    }
};

void faith() {
    PurchaseFixture f;
    auto& g = f.gold;
    using Tags = GameCore::Tag::Repository;
    const Tags::TypeRow types[] = {{"UNIT_BUILDER", GameCore::Utilities::MakeHash("UNIT_BUILDER"), "KIND_UNIT"},
                                   {"UNIT_WARRIOR", GameCore::Utilities::MakeHash("UNIT_WARRIOR"), "KIND_UNIT"}};
    const std::string vocabulary[] = {"ABILITY_CLASS"};
    const Tags::TagRow tags[] = {{"CLASS_MELEE", "ABILITY_CLASS"}};
    const Tags::Link links[] = {{"UNIT_WARRIOR", "CLASS_MELEE"}, {"UNIT_BUILDER", "CLASS_MELEE"}};
    f.catalog.context.m_pkTags = std::make_unique<Tags>(Tags::Construct(types, vocabulary, tags, links));
    Identity::Context context;
    GameCore::Game::HeroesManager heroes(context);
    f.game.grants = &f.grants;
    f.grants.hero_manager = &heroes;
    heroes.enabled = true;
    auto& classes = const_cast<GameCore::Definition::HeroClassCollection&>(
        GameCore::Definitions::GetHeroClassDefinitions());
    const auto* builder = GameCore::Definitions::GetUnitDefinitions().At(0);
    for (int index : {0, 1, 2}) {
        auto row = std::make_unique<GameCore::Definition::HeroClass>();
        row->SetCollectionIndex(index);
        row->SetHeroClassType(index == 0 ? "HEROCLASS_EMPTY" : index == 1 ? "HEROCLASS_FIRST" : "HEROCLASS_SECOND");
        row->SetUnitReference(index ? builder : nullptr);
        classes.push_back(std::move(row));
    }
    check(heroes.GetUnitHeroClassType(2) == 1 && heroes.GetUnitHeroClassType(0) == -1 &&
          heroes.GetHeroClassUnitType(1) == 2 && heroes.GetHeroClassUnitType(3) == -1,
          "hero lookup skips unresolved references and uses the first matching collection index");
    auto tag = Test::CreateAmount<GameEffects::Effects::EnableUnitFaithPurchase>(f, "CLASS_MELEE", "Tag");
    check(Test::ApplyAmount(f, tag, "m_kGold") && g.unit_faith == std::vector<Int>{1, 0, 0, 0} &&
          g.IsUnitFaithPurchaseEnabled(GameCore::HashID{types[1].hash}) && !g.IsUnitFaithPurchaseEnabled(-1),
          "tag lookup skips active heroes and uses collection indices");
    heroes.enabled = false;
    check(tag->Apply(f.subject, 0) && g.unit_faith == std::vector<Int>{2, 0, 1, 0}, "stacked tag with heroes disabled");
    check(Test::RemoveAmount(f, tag, "m_kGold") && tag->Remove(f.subject, 0) &&
          g.unit_faith == std::vector<Int>{0, 0, -1, 0} && !g.IsUnitFaithPurchaseEnabled(2),
          "removing twice retains negative grants");
    f.definition->arguments.clear();
    check(tag->Initialize(f.params) && tag->Apply(f.subject, 0) && g.unit_faith[2] == -1, "missing tag clears old value");

    auto district = Test::CreateAmount<GameEffects::Effects::EnableBuildingFaithPurchase>(
        f, "DISTRICT_CITY_CENTER", "DistrictType");
    g.SetBuildingFaithPurchaseEnabled(-1, true);
    check(Test::ApplyAmount(f, district, "m_kGold") && g.building_faith == std::vector<Int>{1, 0, 1} &&
          !g.IsBuildingFaithPurchaseEnabled(-1) && g.IsBuildingFaithPurchaseEnabled(0),
          "Valletta district grant skips buildings without a prerequisite");
    auto single = Test::CreateAmount<GameEffects::Effects::EnableSpecificBuildingFaithPurchase>(
        f, "BUILDING_CASTLE", "BuildingType");
    check(Test::ApplyAmount(f, single, "m_kGold") && g.building_faith == std::vector<Int>{1, 0, 2},
          "multiple building sources");
    check(Test::RemoveAmount(f, district, "m_kGold") && g.IsBuildingFaithPurchaseEnabled(2) &&
          Test::RemoveAmount(f, single, "m_kGold") && !g.IsBuildingFaithPurchaseEnabled(2), "independent removal");
    f.definition->arguments.clear();
    check(district->Initialize(f.params) && district->Apply(f.subject, 0) && g.building_faith == std::vector<Int>(3) &&
          single->Initialize(f.params) && single->Apply(f.subject, 0) && g.building_faith == std::vector<Int>(3), "missing definition defaults");
}

void unit_purchase_cost() {
    using Effect = GameEffects::Effects::AdjustUnitPurchaseCost;
    static_assert(sizeof(Effect) == 56 && std::is_base_of_v<GameEffects::Effects::CityEffect, Effect>);
    Effect fresh;
    check(!fresh.Apply(nullptr) && !fresh.Remove(nullptr), "empty amounts fail before city lookup");
    Test::CityProductionFixture f;
    auto& rows = const_cast<GameCore::Definition::UnitCollection&>(GameCore::Definitions::GetUnitDefinitions());
    for (int index : {2, 0, 3, 1}) {
        auto row = std::make_unique<GameCore::Definition::Unit>();
        row->SetUnitType(("U" + std::to_string(index)).c_str());
        row->SetCollectionIndex(index);
        rows.push_back(std::move(row));
    }
    auto& g = f.city.EditGold();
    g.Initialize(f.city, {4, 3, 2, 5});
    f.roster.grants.build_units = {1, -1, 3, 1};
    f.definition->arguments = {{"UnitType", "U0, U1, unknown, U2, U3"}, {"Amount", "2.5, invalid, 7, -0.25"}};
    GameEffects::Factories::EffectFactory<Effect> factory;
    auto effect = factory.Create(f.params);
    check(effect && f.owner.use_count() == 2 && f.ref.use_count() == 2 && !effect->Remove(f.owner, 0),
          "unit effect borrows arguments and rejects a non-city");
    check(effect->Apply(f.subject, 0) && g.unit_discount == std::vector<Int>{0, 4, 0, -1},
          "duplicate replacements use the first amount as fallback and skip unavailable units");
    f.roster.grants.build_units[3] = 0;
    check(effect->Remove(f.subject, 0) && g.unit_discount == std::vector<Int>{-2, 2, 0, 0},
          "removal resolves the current unit replacements");
    auto copy = dynamic_cast<const Effect&>(*effect);
    f.definition->arguments = {{"Amount", "5"}};
    check(effect->Initialize(f.params) && effect->Apply(f.subject, 0) && effect->Remove(f.subject, 0),
          "empty unit list succeeds with amounts");
    std::string units = "U0", amounts = "1";
    for (int i = 1; i < 35; ++i) { units += ",U0"; amounts += ",1"; }
    f.definition->arguments = {{"UnitType", units}, {"Amount", amounts}};
    check(effect->Initialize(f.params) && effect->Apply(f.subject, 0) &&
          g.unit_discount == std::vector<Int>{-2, 34, 0, 0} && effect->Remove(f.subject, 0),
          "bounded argument arrays");
    f.definition->arguments.clear();
    check(effect->Initialize(f.params) && !effect->Apply(f.subject, 0) && !effect->Remove(f.subject, 0),
          "reinitialization clears amount storage");
    std::weak_ptr<GameEffects::IModifierEffect> weak = effect;
    effect.reset();
    check(weak.expired() && copy.Apply(&f.city) && g.unit_discount == std::vector<Int>{0, 4, 0, -1} &&
          copy.Remove(&f.city), "independent unit and amount storage outlives factory product");
}

void units() {
    PurchaseFixture f;
    auto& g = f.gold;
    auto all = Test::CreateAmount<GameEffects::Effects::AdjustAllUnitsPurchaseCost>(f, "20");
    f.definition->arguments.push_back({"UnitDomain", "DOMAIN_LAND"});
    check(all->Initialize(f.params) && Test::ApplyAmount(f, all, "m_kGold") && all->Apply(f.subject, 0) &&
          g.unit_discount == std::vector<Int>{40, 0, 0, 0} && Test::RemoveAmount(f, all, "m_kGold") &&
          all->Remove(f.subject, 0), "Ngazargamu discounts stack on land combat units");
    f.definition->arguments = {{"Amount", "-100"}, {"UnitDomain", "DOMAIN_ALL"}, {"IncludeCivilian", "1"}};
    check(all->Initialize(f.params) && all->Apply(f.subject, 0) &&
          g.unit_discount == std::vector<Int>{-100, -100, -100, 0} && all->Remove(f.subject, 0),
          "explicit wildcard includes civilians and leaves unrepresented indices alone");
    f.definition->arguments = {{"Amount", "-1.00390625"}};
    check(all->Initialize(f.params) && all->Apply(f.subject, 0) &&
          g.unit_discount == std::vector<Int>{-2, -2, 0, 0}, "empty domain wildcard and civilian default");
}

void buildings() {
    PurchaseFixture f;
    auto& g = f.gold;
    auto one = Test::CreateAmount<GameEffects::Effects::AdjustBuildingPurchaseCost>(f, "50");
    f.definition->arguments.push_back({"BuildingType", "BUILDING_WALLS"});
    check(one->Initialize(f.params) && Test::ApplyAmount(f, one, "m_kGold") && g.building_discount[1] == 50,
          "Valletta wall discount resolves the owner's replacement");
    auto all = Test::CreateAmount<GameEffects::Effects::AdjustAllBuildingsPurchaseCost>(f, "20");
    check(Test::ApplyAmount(f, all, "m_kGold") && g.building_discount == std::vector<Int>{20, 70, 20} &&
          Test::RemoveAmount(f, all, "m_kGold"), "Suguba targets every building definition once");
    f.replacements.build_buildings[0] = 2;
    check(Test::RemoveAmount(f, one, "m_kGold") && g.building_discount == std::vector<Int>{0, 50, -50},
          "removal resolves current replacements");
    auto& dirty = Test::ComponentDirty(f, "m_kGold");
    dirty = false;
    f.replacements.build_buildings[0] = -1;
    check(one->Apply(f.subject, 0) && one->Remove(f.subject, 0) && !dirty, "missing replacement");
    f.replacements.build_buildings[0] = 1;
    f.city.key.owner = -1;
    auto& concrete = dynamic_cast<GameEffects::Effects::AdjustBuildingPurchaseCost&>(*one);
    check(concrete.Apply(&f.city) && concrete.Remove(&f.city) && !dirty, "unowned city ignored");
    f.city.key.owner = 0;
    auto districts = Test::CreateAmount<GameEffects::Effects::AdjustAllDistrictsPurchaseCost>(f, "20");
    check(Test::ApplyAmount(f, districts, "m_kGold") && g.district_discount == std::vector<Int>{0, 20} &&
          Test::RemoveAmount(f, districts, "m_kGold") && g.district_discount == std::vector<Int>(2),
          "district discount uses the collection index");
}

void registrations() {
    PurchaseFixture f;
    const std::array names{
        "EFFECT_ADJUST_BUILDING_PURCHASE_COST", "EFFECT_ADJUST_UNIT_PURCHASE_COST",
        "EFFECT_ENABLE_BUILDING_FAITH_PURCHASE", "EFFECT_ENABLE_UNIT_FAITH_PURCHASE",
        "EFFECT_ADJUST_ALL_BUILDINGS_PURCHASE_COST", "EFFECT_ADJUST_ALL_DISTRICTS_PURCHASE_COST",
        "EFFECT_ADJUST_ALL_UNITS_PURCHASE_COST", "EFFECT_ADJUST_PLOT_PURCHASE_COST_TERRAIN"};
    Modifiers::ModifierRegistry registry;
    for (const char* name : names)
        registry.rows.insert(registry.rows.begin(), {0, GameCore::Utilities::MakeHash(name), 1});
    Modifiers::RegisterEffects(registry, f.effects);
    Modifiers::RegisterEffects(registry, f.effects);
    check(registry.effects.size() == names.size(), "one purchase factory per type");
    for (unsigned i = 0; i < names.size(); ++i)
        check(registry.effects[i]->type == GameCore::Utilities::MakeHash(names[i]), "native purchase registration order");
    f.definition->arguments = {{"Amount", "20"}, {"UnitDomain", "DOMAIN_LAND"}};
    auto effect = registry.effects[6]->create(f.definition, f.owner);
    const auto city = f.objects.MakeObject(&f.city);
    check(effect && !effect->apply(f.owner, 0) && effect->apply(city, 0) &&
          f.gold.unit_discount == std::vector<Int>{20, 0, 0, 0} && effect->remove(city, 0) &&
          f.gold.unit_discount == std::vector<Int>(4), "registered Ngazargamu city effect");
}

void citizen_yield() {
    Test::CityProductionFixture f;
    f.city.city.population = 3;
    CityYields rates{f.city.city, f.city.citizens, f.city.queue, f.yields, f.city.plot_state};
    rates.gold = &f.city.gold;
    auto effect = Test::CreateAmount<GameEffects::Effects::AdjustCityGoldFromCitizens>(f, "2.734375");
    check(Test::ApplyAmount(f, effect, "m_kGold") && rates.GetGoldFromCitizens() == 6 * 256 &&
          Test::RemoveAmount(f, effect, "m_kGold") && !rates.GetGoldFromCitizens(), "live gold grant and reversal");
    f.definition->arguments = {{"Amount", "-0.00390625"}};
    check(effect->Initialize(f.params) && effect->Apply(f.subject, 0) && f.city.gold.gold_per_citizen == -1 &&
          !rates.GetGoldFromCitizens(), "negative stored rate yields zero");
}
} // namespace

int main() {
    try {
        gold_lifetime();
        gold_assignment();
        gold_founding();
        gold_state();
        faith();
        unit_purchase_cost();
        units();
        buildings();
        registrations();
        citizen_yield();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
