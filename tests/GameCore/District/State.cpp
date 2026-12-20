#include "Simulation/PlotYield/DistrictState.hpp"
#include "Simulation/Stats/Units.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "ConstructionFixture.hpp"
#include "GameCore/Unit/Functions.hpp"
#include "GameCore/Unit/Rebase.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Training.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"

#include <algorithm>
#include <array>
#include <string_view>
#include <iostream>
#include <stdexcept>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {
using namespace Simulation;
namespace dp = DistrictConstruction;
using Hash = std::uint32_t;
constexpr Hash base = 0x80001001, campus = 0x80001002, person = 0x80002001, scout = 0x80002002;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct Fixture : Test::ConstructionFixture, Combat::HealthEffects {
    std::array<ZoningDefinition, 2> types{};
    GameCore::Player::Districts player{types, {10, 20}};
    GameCore::City::Districts districts{player, yields, {}, yields.cities.front().center};
    dp::World sites{world, types};
    dp::Construction build{sites, city};
    Initialization::GrantPlayer& owner = grants.State(0);
    UnitPillage::World pillage{builder, *this};
    ResourceClimate climate;
    GameCore::Map::Route::Builder routes{pillage, climate};
    const std::array<Hash, 3> classes{100, person, person};

    Fixture() {
        types[1] = {.hash = campus, .cost = 20, .hit_points = 100, .replaces_hash = base};
        build.Bind(districts);
        queue.zoning_plots.assign(2, -1);
        queue.districts_q8.assign(2, 0);
        queue.district_multipliers_q8.assign(2, 256);
        city.plot_state.center = districts.center;
        sites.person_unit_hashes = classes;
        owner.build_units = {1, 1};
        grants.types = {{.hash = scout}, {.hash = scout+1}};
        game.grants = &grants;
        grants.plot = [](const auto&, const auto&) { return Initialization::PlacementPlot{.revealed = true}; };
    }
    DistrictWork& make() {
        auto* work = build.Create(p->location, 1, false, false);
        check(work, "district registration");
        return *work;
    }
    void Kill(Combat::MeleeUnit&, bool, int) override { throw std::runtime_error("unexpected death"); }
    void DamageChanged(const Combat::MeleeUnit&, int, int, int) override {}
    bool HealOperationAtFront(const Combat::MeleeUnit&) override { return false; }
    void ClearOperations(Combat::MeleeUnit&) override {}
    void UnitHealed(const Combat::MeleeUnit&, int, int) override {}
};

void district_slots() {
    GameCore::Player::Districts roster{};
    PlotYield::DistrictState a{}, b{}, c{}, d{};
    DistrictWork first{a, 0}, loaded{b, 1}, next{c, 2}, last{d, 3};
    roster.Clear();
    check(!roster.Remove(0) && !roster.slot_capacity, "empty container");
    roster.AddBlock();
    check(roster.slot_capacity == 8 && roster.free_slots.front() == 0 && roster.free_slots.back() == 7,
          "eight ascending slots");
    roster.Reserve(8);
    check(roster.slot_capacity == 8 && roster.Add(first) && first.GetID() == 0x10000,
          "reserve current capacity and allocate first generation");
    roster.Reserve(17);
    check(roster.slot_capacity == 24 && roster.free_slots.front() == 1 &&
          roster.free_slots.back() == 23, "reserve rounds up and appends blocks");
    check(roster.AddAt(0x70017, loaded) == &loaded && roster.free_slots.back() == 22 &&
          roster.CreateAt(0x90017, next) == &loaded && next.GetID() == UINT32_MAX,
          "occupied requested slot returns existing record and preserves serial");
    check(roster.CreateAt(0x60008, last) == &last && roster.Add(next) && next.GetID() == 0x20001 &&
          roster.GetCount() == 4 && roster.peak_slot == 23, "interior unlink and normal allocation");
    check(roster.Remove(0x30008) && !roster.Remove(8) && roster.Remove(0) &&
          roster.Add(first) && first.GetID() == 0x30000 && roster.Add(last) && last.GetID() == 0x40008 &&
          roster.Begin()->second == &first, "removal ignores serial and reuses released slots newest first");
    roster.Clear();
    check(roster.GetCount() == 0 && roster.slot_capacity == 24 && roster.peak_slot == 0 &&
          roster.Add(first) && first.GetID() == 0x10000, "clear retains blocks and resets peak and generation");
    roster.district_serial = 0xffff0000u;
    check(roster.Add(next) && next.GetID() == 1, "generation wraps in the upper half");
    roster.Reserve(0x10000);
    roster.AddBlock();
    check(roster.slot_capacity == 0x10000 && roster.free_slots.back() == 0xffff, "slot ceiling");
}

void player_creation() {
    Fixture f;
    auto& roster = f.player;
    f.sites.allocate = [](int, int, int) { return false; };
    check(!roster.Create(f.sites, 6, 6, 1, f.city) && roster.GetCount() == 0 &&
          f.sites.placed.empty() && !roster.district_serial, "failed allocation has no effects");
    f.sites.allocate = {};
    auto* first = roster.Create(f.sites, -10, 6, 1, f.city);
    check(first && first->GetLocation(f.map) == PlotCoord{-10, 6} && first->GetID() == 0x10000 &&
          first->GetCityID() == 42 && first->GetType() == 1 && first->combat->id == first->GetID() &&
          first->native->GetAutoArchive().GetID() == ComponentID{PlayerTypes(0), 0x10000, ComponentID::DISTRICT}.GetBits() && !f.plot.district &&
          f.districts.districts.empty() && roster.GetList().at(0x10000) == first,
          "player creation restores combat and archive before city registration");
    roster.Destroy(nullptr);
    check(roster.GetCount() == 1, "null destruction");
    roster.Destroy(first);
    GameCore::Game::Instance active;
    GameEffects::ObjectPool objects;
    GameEffects::Instance effects{objects};
    active.effects = &effects;
    auto*& current = GameCore::Context::Globals::ms_pkCurrentGame;
    auto* previous = current;
    current = &active;
    f.sites.placed.erase(f.p->index);
    current = previous;
    check(f.sites.placed.empty() && objects.GetObjects().empty(),
          "live validation and district teardown release the placed record");
    auto* second = roster.Create(f.sites, f.p->location, 1, f.city);
    check(second && second->GetID() == 0x20000 && roster.GetCount() == 1 &&
          !roster.GetList().contains(0x10000), "coordinate overload recycles a released slot");
    f.sites.register_district = [](int, DistrictWork& district) { district.id = 0xabcd0000; };
    check(!roster.Create(f.sites, f.neighbor(0)->location, 1, f.city) && f.sites.placed.size() == 1 &&
          roster.Begin()->second == second, "duplicate requested slot leaves original instance intact");
}

void district_identity() {
    Fixture f;
    dp::Placed blank{f.yields, *f.p, 3};
    auto& work = blank.work;
    check(blank.state.instance == &work && work.yields == &blank.yields && work.combat == &blank.damage &&
          work.GetCombat() == &blank.defenses && blank.defenses.parent.get() == work.native && !work.marked_for_delete &&
          work.GetID() == UINT32_MAX && work.GetCityID() == UINT32_MAX && work.GetLastTurnDamaged() == -100 &&
          !work.GetLocation(f.map).IsValid() && blank.instance.PointChanges() == eastl::vector<GameCore::FixedPoint>(3) &&
          blank.yields.YieldCount() == 6 && blank.yields.changes.values.empty(), "constructed district owns initialized state");
    bool registered = false, removed = false;
    f.owner.max_ranged = 10;
    f.sites.city_defenses = [](const auto&) { return CityDefenses{.urban_defenses = 80}; };
    f.sites.register_district = [&](int owner, DistrictWork& d) {
        check(owner == 0 && d.GetID() == UINT32_MAX && d.GetCityID() == UINT32_MAX &&
              !d.GetLocation(f.map).IsValid() && d.GetType() == -1, "initialize before registration");
        registered = true;
        d.id = 0x81230001;
    };
    f.sites.unregister_district = [&](int owner, DistrictWork& d) {
        check(owner == 0 && d.GetID() == 0x81230001 && !f.plot.district && !f.player.GetCount(), "remove after unbinding");
        removed = true;
    };
    auto& d = f.make();
    check(registered && f.player.GetList().at(0x81230001) == &d && d.GetCityID() == 42 && d.GetOwner(f.yields) == 0 &&
          d.GetCity(f.sites) == &f.city && d.native->EditCity() == &f.city &&
          d.GetComponentID(f.yields) == ComponentID{PlayerTypes(0), 0x81230001, ComponentID::DISTRICT}, "registered instance");
    check(d.GetTypeHash(f.types) == campus && d.GetDefinition(f.types) == &f.types[1] &&
          d.GetCombat()->hit_points == 100 && d.combat->garrison_max == 100 &&
          d.GetLastTurnDamaged() == -100 && d.combat->outer_max == 80 &&
          d.GetCombat()->attacks_remaining == 1, "definition and initialized combat link");
    d.SetType(-1);
    check(!d.GetDefinition(f.types) && d.GetTypeHash(f.types) == 0, "invalid type");
    d.SetType(1);
    d.SetCityID(0xbeef002a);
    f.plot.city_id = 5;
    f.plot.owner = -1;
    check(d.GetCityID() == 0xbeef002a && !d.GetCity(f.sites) && !d.native->EditCity() &&
          d.GetOwner(f.yields) == -1 && !d.IsCityCenter(f.sites), "unowned plot");
    f.plot.owner = 0;
    check(d.GetCity(f.sites) == &f.city && d.native->EditCity() == &f.city,
          "stored low slot controls city lookup independently of plot city ID");
    f.plot.owner = 1;
    check(!d.GetCity(f.sites) && d.GetComponentID(f.yields).GetOwner() == GameCore::PlayerTypes(1), "live plot transfer");
    f.plot.owner = 0;
    f.plot.city_id = 42;
    d.SetCity(f.city);
    d.SetLocation(f.map, -10, 6);
    check(d.GetX(f.map) == -10 && d.GetY(f.map) == 6 && d.GetPlot(f.map) == f.p &&
          d.GetCityID() == 42 && !d.IsCityCenter(f.sites), "raw location and wrapped plot");
    d.SetLocation(f.map, 6, 6);
    f.city.identity.location = f.p->location;
    check(d.IsCityCenter(f.sites), "center requires exact coordinates");
    f.world.report_destroy = [&](auto&, DistrictWork& current) {
        check(&current == &d && current.IsMarkedForDelete() && f.player.GetCount() == 1 &&
              f.plot.district == &d.state, "plot removal reports while district is live");
    };
    f.sites.DestroyDistrict(f.p->location);
    check(removed && f.city.plot_state.districts.empty() && f.yields.cities.front().districts.empty() &&
          f.districts.districts.empty(), "detach all borrowed district references");
}

void district_archive() {
    Fixture f;
    auto& d = f.make();
    auto& instance = *d.native;
    auto& archive = instance.GetAutoArchive();
    check(&instance == &f.sites.placed.at(f.p->index).instance && archive.owner == &instance &&
          archive.GetID() == d.GetComponentID(f.yields).GetBits(), "district archive ownership");
    auto& points = instance.PointChanges();
    const std::string_view names[] = {
        "m_id", "m_kLocation", "m_iCityID", "m_eDistrictType", "m_aYieldChanges", "m_aBaseYieldChanges",
        "m_aYieldAdjacencyModifiers", "m_aYieldAdjacencyMirrors", "m_aAppealYieldChanges",
        "m_aGreatPersonPointChanges", "m_iGreatPersonPointMultiplier", "m_iGreatPersonPointAdder",
        "m_iTourismChange", "m_iExtraRegionalRange", "m_iExtraRegionalEntertainment", "m_iExtraEntertainment",
        "m_aExtraRegionalYields", "m_aTourismAdjacencyYieldModifier", "m_iGarrisonDamage", "m_iOuterDefensesDamage",
        "m_iLastTurnDamaged", "m_iRemainingAttacks", "m_kProperties", "m_iCost", "m_bIsComplete",
        "m_iAirSlotsModifier", "m_iWithinOneHexEspionageDefenseBonus", "m_bUnderSiege", "m_bPillaged"
    };
    check(std::ranges::equal(archive.variables, names, {}, &FAutoArchive::Variable::name),
          "all district fields are registered in native order");
    const auto& fields = archive.variables;
    check(fields[0].value == &d.id && fields[1].value == &d.location && fields[2].value == &d.city_id &&
          fields[3].value == &d.state.type && fields[8].value == &d.yields->appeal &&
          fields[18].value == &d.combat->garrison_damage && fields[19].value == &d.combat->outer_damage &&
          fields[20].value == &d.combat->last_turn_damaged && fields[21].value == &d.defenses->attacks_remaining &&
          fields[23].value == &d.cost && fields[24].value == &d.state.complete &&
          fields[27].value == &d.combat->besieged && fields[28].value == &d.state.pillaged,
          "archive borrows the same fields used in production, combat and yields");
    auto& mirrors = archive.variables.at(7);
    check(mirrors.name == "m_aYieldAdjacencyMirrors" && mirrors.value == &instance.AdjacencyMirrors() &&
          !mirrors.dirty, "registered adjacency mirrors");
    using Yield = GameCore::YieldTypes;
    instance.AddYieldAdjacencyBonusMirror(Yield(2), Yield(1));
    instance.AddYieldAdjacencyBonusMirror(Yield(2), Yield(1));
    instance.AddYieldAdjacencyBonusMirror(Yield(1), Yield(2));
    check(mirrors.dirty && instance.AdjacencyMirrors().size() == 2 &&
          instance.AdjacencyMirrors().front().m_iMirrorCount == 2, "ordered mirror grants stack");
    mirrors.dirty = false;
    instance.RemoveYieldAdjacencyBonusMirror(Yield(2), Yield(3));
    check(mirrors.dirty && instance.AdjacencyMirrors().size() == 2, "missing mirror still edits archive");
    instance.RemoveYieldAdjacencyBonusMirror(Yield(2), Yield(1));
    instance.RemoveYieldAdjacencyBonusMirror(Yield(2), Yield(1));
    check(instance.AdjacencyMirrors().size() == 1 && instance.AdjacencyMirrors().front().m_eYieldToMirror == Yield(1),
          "last grant removes the matching pair only");
    auto& field = archive.variables.at(9);
    check(field.name == "m_aGreatPersonPointChanges" && field.value == &points && !field.dirty,
          "registered class array");
    using Class = GameCore::GreatPersonClassTypes;
    const auto fractional = GameCore::FixedPoint::FromRaw(-513);
    instance.SetGreatPersonPointChange(Class(-1), fractional);
    instance.SetGreatPersonPointChange(Class(3), fractional);
    instance.ChangeGreatPersonPointChange(Class(-1), fractional);
    instance.ChangeGreatPersonPointChange(Class(3), fractional);
    check(instance.GetGreatPersonPointChange(Class(-1)).GetRaw() == 0 &&
          instance.GetGreatPersonPointChange(Class(3)).GetRaw() == 0, "out-of-range point reads");
    check(!field.dirty && points.size() == 3 && !points[0].GetRaw() && !points[2].GetRaw(),
          "invalid classes do not edit the archive");
    instance.SetGreatPersonPointChange(Class(2), GameCore::FixedPoint(7));
    instance.SetGreatPersonPointChange(Class(2), fractional);
    check(field.dirty && points[2] == fractional && !points[1].GetRaw(), "replace signed Q8 points");
    field.dirty = false;
    instance.SetGreatPersonPointChange(Class(2), fractional);
    check(field.dirty && &instance.GetAutoArchive() == &archive, "same value still requests an edit");
    field.dirty = false;
    instance.ChangeGreatPersonPointChange(Class(2), GameCore::FixedPoint::FromRaw(1));
    check(field.dirty && instance.GetGreatPersonPointChange(Class(2)).GetRaw() == -512, "fractional class delta");
    instance.ChangeGreatPersonPointAdjuster(GameCore::FixedPoint::FromRaw(511));
    instance.ChangeGreatPersonPointMultiplier(GameCore::FixedPoint(51));
    instance.ChangeGreatPersonPointMultiplier(GameCore::FixedPoint::FromRaw(-1));
    check(instance.GetGreatPersonPointAdjuster() == 1 && instance.GetGreatPersonPointMultiplier() == 50,
          "each district delta floors before addition");

    f.processor.players[0].valid = f.processor.players[1].valid = true;
    f.config.slots[1].level = Initialization::barbarian;
    check(!instance.IsBarbarian(), "original district owner");
    f.plot.owner = 1;
    check(instance.IsBarbarian(), "plot owner takes precedence over city owner");
    f.config.slots[1].level = f.config.slots[0].level;
    check(!instance.IsBarbarian(), "read current civilization level");
}

void aircraft() {
    using Key = GameCore::Player::ComponentID;
    Fixture f;
    GameCore::ObjectPairing::Manager pairs;
    f.sites.pairing = &pairs;
    auto& d = f.make();
    auto& instance = *d.native;
    const auto parent = d.GetComponentID(f.yields);
    GameCore::District::Instance::ComponentIDArray list;
    check(!instance.GetAirUnits(list) && !instance.GetAirUnitCount(), "empty air base");
    const Key prefix{PlayerTypes(7), 2, Key::UNIT};
    list.push_back(prefix);
    check(instance.GetAirUnits(list) && list.size() == 1 && list[0] == prefix, "test final list size");

    auto& roster = f.owner;
    const auto add = [&](Hash id, int domain) {
        auto* unit = roster.AddUnitSlotAt(id);
        unit->type = 0;
        roster.movement.units.at(id).domain = domain;
        return unit;
    };
    auto* air = add(0x40001, 1);
    auto* ground = add(0x50002, 2);
    auto* incoming = add(0x60003, 1);
    const Key child{PlayerTypes(0), incoming->id, Key::UNIT};
    pairs.AddChild(parent, {PlayerTypes(0), air->id, ComponentID::DISTRICT});
    pairs.AddChild(parent, {PlayerTypes(0), 0x70004, ComponentID::UNIT});
    pairs.AddChild(parent, {PlayerTypes(0), ground->id, ComponentID::UNIT});
    pairs.AddChild(parent, {PlayerTypes(1), 0x20001, ComponentID::UNIT});
    check(instance.GetAirUnitCount() == 1 && instance.GetAirUnits(list) && list.size() == 2 &&
          list[0] == prefix && list[1] == Key{PlayerTypes(0), air->id, Key::UNIT}, "owner slot lookup and current generation");

    ImprovementCapture sites{0, true, f.map, pairs};
    sites.districts.push_back({parent, d.plot, 1, false, true, true, false, false, 0, &d});
    Rebase bases{sites, f.grants.occupants, f.grants.layer_zero_counts};
    const auto adjust = [&](GameCore::Unit::Instance* unit) {
        GameCore::Unit::AdjustParent(unit, f.p->location, f.sites, bases);
    };
    d.native->ChangeAirSlotsModifier(1);
    adjust(incoming);
    check(pairs.GetParent(child) == pairs.invalid, "other formation class rejected");
    f.grants.types[0].formation_class = 0x31b700cb;
    pairs.RemoveChild(parent, {PlayerTypes(0), ground->id, ComponentID::UNIT});
    adjust(ground);
    check(pairs.GetParent({PlayerTypes(0), ground->id, ComponentID::UNIT}) == pairs.invalid, "land unit rejected");
    adjust(incoming);
    check(pairs.GetParent(child) == parent && instance.GetAirUnitCount() == 2 &&
          instance.GetAirUnits(list) && list.size() == 4 && list[2] == list[1] && list[3] == child,
          "district counts aircraft only and appends in pairing order");

    auto& site = sites.plots[d.plot];
    site.type = 0;
    site.improvement_owner = 0;
    sites.definitions[0].air_slots = 1;
    auto* extra = add(0x70005, 1);
    adjust(extra);
    check(pairs.GetParent({PlayerTypes(0), extra->id, ComponentID::UNIT}) == site.GetImprovementID(d.plot),
          "full district falls through to improvement");
    TurnUnit first{roster.movement.units.at(ground->id), ground->health, ground->operations};
    TurnUnit last{roster.movement.units.at(air->id), air->health, air->operations};
    bases.units.push_back({first, nullptr, 1});
    bases.units.push_back({last, nullptr, 1});
    f.grants.occupants.AddUnit({PlayerTypes(0), ground->id, ComponentID::UNIT}, f.p->location, 0, f.map);
    f.grants.occupants.AddUnit({PlayerTypes(0), air->id, ComponentID::UNIT}, f.p->location, 0, f.map);
    adjust(incoming);
    check(pairs.GetParent(child) == Key{PlayerTypes(0), air->id, Key::UNIT} && instance.GetAirUnitCount() == 1,
          "all eligible layer-zero carriers visited after full bases");
}

void reset() {
    Fixture f;
    auto& d = f.make();
    GameCore::District::Combat detached{123, 10, 4, 2};
    detached.Initialize(d.native);
    check(detached.parent.get() == d.native && detached.hit_points == 123 && detached.damage == 10 &&
          detached.outer_damage == 4 && detached.attacks_remaining == 2, "binding only changes parent");
    detached.Initialize(nullptr);
    check(detached.parent.IsNULL() && d.GetCombat()->parent.get() == d.native, "independent parent links");
    d.GetCombat()->Initialize(nullptr);
    d.native->ChangeAirSlotsModifier(-3);
    d.native->ChangeWithinOneHexEspionageDefenseBonus(9);
    d.native->ChangeWithinOneHexEspionageDefenseBonus(-1);
    check(d.native->GetAirSlotsModifier() == -3 && d.native->GetWithinOneHexEspionageDefenseBonus() == 8, "counter deltas");
    d.SetCost(25);
    d.marked_for_delete = true;
    d.state.complete = d.combat->besieged = true;
    d.SetPillaged(true);
    d.combat->outer_damage = d.combat->garrison_damage = d.combat->last_turn_damaged = 70;
    d.GetCombat()->attacks_remaining = 1;
    auto& y = *d.yields;
    y.ChangeYieldChange(1, 4);
    y.ChangeBaseYieldChange(2, 5);
    y.ChangeAdjacencyYieldModifier(1, -50);
    y.AddYieldAdjacencyBonusMirror(1, 2);
    y.AddAppealYieldChange(2, 1, 3);
    d.native->ChangeExtraRegionalYield(GameCore::YieldTypes(1), -10);
    d.native->ChangeExtraEntertainment(3);
    d.native->ChangeExtraRegionalEntertainment(3);
    d.native->ChangeExtraRegionalRange(3);
    d.native->ChangeTourismChange(3);
    d.native->ChangeGreatPersonPointMultiplier(GameCore::FixedPoint(12));
    d.native->ChangeGreatPersonPointAdjuster(GameCore::FixedPoint(12));
    d.native->SetGreatPersonPointChange(GameCore::GreatPersonClassTypes(0), GameCore::FixedPoint::FromRaw(12));
    d.Initialize(4, 2);
    check(d.GetID() == UINT32_MAX && d.GetCityID() == UINT32_MAX && d.GetType() == -1 &&
          d.GetLocation(f.map) == PlotCoord::Default() && !d.GetPlot(f.map) && !d.GetCost(), "reset identity");
    check(d.GetCombat()->parent.get() == d.native && !d.IsComplete() && !d.IsPillaged() &&
          !d.combat->besieged && !d.combat->pillaged &&
          d.GetLastTurnDamaged() == -100 && !d.GetCombat()->attacks_remaining &&
          !d.GetCombat()->damage && !d.GetCombat()->outer_damage, "reset combat");
    check(d.marked_for_delete && y.appeal.size() == 1 && d.native->AdjacencyMirrors().empty() &&
          d.native->YieldCount() == 4 && !y.GetYieldChange(1) && !y.GetBaseYieldChange(2) &&
          !y.GetAdjacencyYieldModifier(1) && !d.GetExtraRegionalYield(1) &&
          !d.native->GetTourismAdjacencyYieldModifier(GameCore::YieldTypes(1)), "selective reset");
    check(d.native->PointChanges() == eastl::vector<GameCore::FixedPoint>(2) &&
          !d.native->GetGreatPersonPointAdjuster() && !d.native->GetGreatPersonPointMultiplier() &&
          !d.native->GetAirSlotsModifier() && !d.native->GetWithinOneHexEspionageDefenseBonus() && !d.native->GetExtraRegionalRange() && !d.native->GetExtraEntertainment() &&
          !d.native->GetExtraRegionalEntertainment() && !d.native->GetTourismChange(), "reset modifier state");
}

void district_costs() {
    Fixture f;
    auto& cfg = f.config;
    cfg.eras = {{base, 0}, {campus, 1}};
    cfg.start_eras = {{campus, -100, -5}, {base, 200, 25}};
    cfg.start_era = campus;
    check(cfg.start_eras.front().GetDistrictProductionRate() == -5 &&
          Initialization::Initializer::GetDistrictProductionRate(cfg) == 25,
          "resolve the era index before indexing the start rows");
    cfg.start_era = 0;
    check(Initialization::Initializer::GetDistrictProductionRate(cfg) == -5, "index argument");
    cfg.start_era = scout;
    check(Initialization::Initializer::GetDistrictProductionRate(cfg) == 1, "unknown era rate");
    cfg.start_era = 1;
    auto& owner = f.game.players[0];
    owner.game = &f.game;
    f.player.owner = &owner;
    f.types[0].requires_population = f.types[1].requires_population = true;
    f.types[0].cost = 100;
    f.types[0].model = 5;
    f.types[0].parameter = 40;
    auto& placed = f.make();
    placed.state.complete = true;
    check(f.player.RecomputeCost(0) == 100, "no era or whole average");
    PlotYield::DistrictState state{1, true, true};
    DistrictWork other{state, 2};
    check(f.player.Add(other) && f.player.RecomputeCost(0) == 60, "two completed districts grant discount");
    owner.era = 0;
    check(f.player.RecomputeCost(0) == 45, "current era enables configured start rate");
    cfg.start_eras.pop_back();
    check(Initialization::Initializer::GetDistrictProductionRate(cfg) == 1 &&
          f.player.RecomputeCost(0) == 59, "missing start row applies one percent rate");
}

void completion() {
    Fixture f;
    auto& d = f.make();
    auto& player = f.owner;
    Hash matched = 1;
    check(!player.GetAddOnDistrictFounding(campus, &matched, base) && matched == UINT32_MAX,
          "missing district grant key");
    player.ChangeAddOnDistrictFounding(base, scout, 2);
    player.ChangeAddOnDistrictFounding(base, person, 1);
    player.ChangeAddOnDistrictFounding(base, 0x99, 1);
    player.ChangeAddOnDistrictFounding(base, 0x98, 0);
    check(player.GetAddOnDistrictFounding(campus, &matched, base) == &player.on_district.at(base) &&
          matched == base && player.GetAddOnDistrictFounding(base, nullptr), "replacement key");
    check(f.sites.GreatPersonClassTypeForUnitHash(person) == 1 &&
          f.sites.GreatPersonClassTypeForUnitHash(scout) == -1, "first class hash in collection order");
    const std::array<Hash,4> order{scout, 0x98, 0x99, person};
    f.sites.grant_order = [&](int owner, Hash district) -> std::span<const Hash> {
        check(!owner && district == base, "order for matched district");
        return order;
    };
    std::vector<int> events;
    f.sites.player_completed = [&](int owner, int type, Hash city) {
        check(!owner && type == 1 && city == 42 && d.IsComplete(), "player signal arguments");
        events.push_back(1);
    };
    f.sites.game_completed = [&](DistrictWork& other, bool notify) {
        check(&other == &d, "signal district");
        events.push_back(notify ? 2 : 3);
    };
    f.sites.create_unit = [&](auto& city, int type, PlotCoord location) {
        check(&city == &f.city && type == 1 && location == f.p->location, "replacement and district tile");
        events.push_back(4);
    };
    f.sites.award_person = [&](int owner, int type) {
        check(!owner && type == 1 && !player.on_district.at(base).at(0x99) &&
              player.on_district.at(base).at(person) == 1, "missing definition consumed before person grant");
        events.push_back(5);
    };
    d.SetComplete(true, true, nullptr);
    check(d.IsComplete(), "complete with no game");
    d.SetComplete(false, true, &f.sites);
    check(!d.IsComplete(), "uncomplete with no signals");
    d.SetCityID(7);
    d.SetComplete(true, true, &f.sites);
    check(events.empty() && d.IsComplete(), "no city after flag write");
    d.SetCity(f.city);
    d.SetComplete(true, false, &f.sites);
    check(events == std::vector{1,3,4,5} && player.on_district.at(base).at(scout) == 1 &&
          !player.on_district.at(base).at(person), "one grant per nonzero entry, even without notify");
    events.clear();
    d.SetComplete(true, true, &f.sites);
    check(events == std::vector{1,2,4} && !player.on_district.at(base).at(scout), "repeat completion");
    player.ChangeAddOnDistrictFounding(campus, scout, 0);
    check(player.GetAddOnDistrictFounding(campus, &matched, base) == &player.on_district.at(campus) &&
          matched == campus, "exact zero grant shadows replacement");
    check(f.gameplay.calls == 0 && f.map_rng.calls == 0, "signals and grant dispatch draw no RNG");
}

void production() {
    Fixture f;
    f.sites.routes = &f.routes;
    GameCore::Definition::Route route;
    route.hash = 0x1234;
    route.SetPlacementValue(1);
    f.routes.definitions = {&route};
    auto& d = f.make();
    const auto index = f.p->index;
    auto& road = f.pillage.routes.at(index);
    f.sites.SetComplete(nullptr, true, true);
    check(!road.IsRoute() && !d.IsComplete(), "direct create and null completion leave route absent");
    f.queue.SetZoningPlot(1, index);
    f.queue.districts_q8[1] = 256;
    std::vector<int> calls;
    f.sites.game_completed = [&](auto&, bool notify) {
        check(notify && !road.IsRoute(), "true notification before route despite suppressed report");
        calls.push_back(1);
    };
    f.routes.route_changed = [&](PlotCoord p, int route, int owner) {
        check(p == f.p->location && owner == 0 && route == 0 && d.IsComplete(), "route parameters");
        calls.push_back(2);
    };
    f.districts.completed = [&](auto&) {
        check(road.IsRoute() && f.queue.districts_q8[1] == 256, "route before progress removal");
        calls.push_back(3);
    };
    check(f.queue.PostCreateDistrict(1, index, false) && calls == std::vector{1,2,3} &&
          !f.queue.districts_q8[1], "production completion order");
    f.routes.route_changed = {};
    f.routes.SetRouteType(f.p, -1, -1);
    f.sites.SetComplete(&d, false, false);
    check(!d.IsComplete() && road.IsRoute(), "route manager also runs when clearing completion");
    f.routes.SetRouteType(f.p, -1, -1);
    GameCore::Definition::Route_XP2 expansion{};
    expansion.SetIsBuildOnlyWithUnit(true);
    route.expansion = &expansion;
    f.sites.SetComplete(&d, false, false);
    check(!road.IsRoute(), "unit-only route rejected");
}

void training() {
    Fixture f;
    GameCore::Player::Congress congress;
    std::array<Stats::UnitDefinition, 2> unit_defs{};
    GameCore::Player::Stats stats{f.owner.treasury, congress, {}, {}, unit_defs};
    stats.player = &f.owner;
    std::array<TrainingDefinition, 2> defs{};
    PlayerUnitProduction costs;
    costs.entries.resize(2);
    UnitTraining training{defs, costs, &f.city.city};
    CityTraining live{f.grants, stats, 0, 42, f.city.identity.location};
    f.queue.effects.units = &training;
    training.creation = &live;
    Hash created_in = UINT32_MAX;
    live.created = [&](const auto&, Hash city) { created_in = city; };
    auto& d = f.make();
    f.owner.ChangeAddOnDistrictFounding(campus, scout, 2);
    d.SetComplete(true, false, &f.sites);
    check(f.owner.units.size() == 1 && stats.GetNumUnitsConstructed(1) == 1 &&
          f.owner.units.begin()->second.GetLocation() == f.p->location &&
          created_in == 42, "grant uses live city training and build replacement");
    const auto target = f.neighbor(1)->location;
    f.grants.plot = [&](const auto&, const GameCore::Map::IInstance::Plot& p) {
        return Initialization::PlacementPlot{.revealed = p.location == target};
    };
    d.SetComplete(true, true, &f.sites);
    check(stats.GetNumUnitsConstructed(1) == 2 && f.grants.occupants.GetUnits(target).size() == 1 &&
          !f.owner.on_district.at(campus).at(scout), "first resident conflict uses alternate location");
}

void regional() {
    Fixture f;
    auto& d = f.make();
    d.native->SetExtraRegionalYield(GameCore::YieldTypes(-1), 5);
    d.native->ChangeExtraRegionalYield(GameCore::YieldTypes(6), 3);
    check(!d.GetExtraRegionalYield(-1) && !d.GetExtraRegionalYield(6), "regional bounds");
    d.native->SetExtraRegionalYield(GameCore::YieldTypes(1), INT32_MAX);
    d.native->ChangeExtraRegionalYield(GameCore::YieldTypes(1), 1);
    check(d.GetExtraRegionalYield(1) == INT32_MIN, "regional amount wraps at 32 bits");
    d.native->SetExtraRegionalYield(GameCore::YieldTypes(1), 4);
    d.native->ChangeExtraRegionalYield(GameCore::YieldTypes(1), -1);
    d.native->ChangeExtraRegionalEntertainment(5);
    d.native->ChangeExtraEntertainment(-2);
    d.native->ChangeExtraRegionalRange(INT32_MAX);
    d.native->ChangeExtraRegionalRange(2);
    check(d.native->GetExtraRegionalRange() == INT32_MIN + 1 && d.native->GetExtraRegionalEntertainment() == 5 &&
          d.native->GetExtraEntertainment() == -2 && d.GetExtraRegionalYield(1) == 3, "separate signed counters");
    d.native->ChangeExtraRegionalRange(INT32_MAX);
    const RegionalBuilding copies[]{{.distance = 2, .instance = &d}};
    const GameCore::Definition::Building_XP2 buildings[]{{0, 2, false, false, 0, 1, copies}};
    const DistrictEntertainment local[]{{3, 0, true, false, &d}};
    GrowthSources growth{buildings};
    growth.amenities.district_entertainment = local;
    check(GameCore::City::Growth::GetAmenitiesFromEntertainment(growth) == 1, "regional building out of range");
    d.native->ChangeExtraRegionalRange(1);
    check(GameCore::City::Growth::GetAmenitiesFromEntertainment(growth) == 8, "range and entertainment from district");

    auto& y = f.city.yields.emplace(f.city.city, f.city.citizens, f.queue, f.yields, f.city.plot_state);
    d.yields->ChangeYieldChange(1, 2);
    d.yields->AddAppealYieldChange(1, 1, 2);
    d.yields->AddAppealYieldChange(1, 1, 2);
    d.yields->AddAppealYieldChange(1, 2, 2);
    d.yields->RemoveAppealYieldChange(0, 1, 2);
    d.yields->RemoveAppealYieldChange(1, 0, 2);
    d.yields->RemoveAppealYieldChange(1, 1, 1);
    check(d.yields->appeal.size() == 3, "each field independently prevents removal");
    d.yields->RemoveAppealYieldChange(1, 1, 2);
    f.plot.appeal = 1;
    check(d.yields->appeal.size() == 2 && d.yields->GetAppealYield(1) == 2 &&
          y.CalculateYieldFromDistricts(1).Value() == 0, "first exact appeal row, no incomplete yield");
    d.SetComplete(true, true, &f.sites);
    check(dp::IsDefensible(d) && d.state.defensible && y.CalculateYieldFromDistricts(1).Value() == 4*256, "completed roster uses live yield");
    f.types[1].requires_population = true;
    y.effects[1].per_district = 2;
    check(y.CalculateYieldFromDistricts(1).Value() == 6*256, "specialty count from production");
    f.city.buildings.SetBuildingLocation(0, d.plot);
    auto& b = y.buildings.emplace_back();
    b.changes = {{1, 2}};
    b.prerequisite = &d.state;
    b.copies.emplace_back(DistrictCopy{1,2});
    b.regional_range = 1;
    check(y.GetYieldChange(0,2) == 4 && y.CalculateYieldFromOwnedBuilding(0,1) == 5*256,
          "building reads live prerequisite and regional amount");
    BuildingDefinition def{};
    def.rules.prerequisite_district = 0;
    BuildingProduction buildings_in_queue{std::span(&def, 1)};
    f.queue.effects.buildings = &buildings_in_queue;
    const int replacements[]{1, 1};
    f.player.build_districts = replacements;
    b.prerequisite = nullptr;
    check(y.GetYieldChange(0, 2) == 4, "building copy resolves the player replacement");
    std::vector<FoundCity::BuildingYieldRow> rows;
    f.city.GetCityBuildingPotentialYields(rows, false);
    check(rows[0].amounts_q8[1] == 2*256, "potential lookup uses the exact prerequisite");
    def.rules.prerequisite_district = 1;
    d.SetPillaged(true);
    check(!d.state.defensible && y.GetYieldChange(0,2) == 0 && y.CalculateYieldFromDistricts(1).Value() == 0, "live pillage");
    d.SetPillaged(false);
    f.city.GetCityBuildingPotentialYields(rows, false);
    check(rows[0].amounts_q8[1] == 5*256, "potential regional amount");
    f.city.plot_state.center = f.map.GetPlotIndex(4, 6);
    int sum = -1;
    check(y.CalculateRegionalYield(0,1,sum) == 5*256 && sum == 5*256, "inclusive regional range");
    d.native->ChangeExtraRegionalRange(-1);
    check(!y.CalculateRegionalYield(0,1,sum) && sum == 0, "live range reduction");
    b.prerequisite = &d.state;
    f.sites.DestroyDistrict(f.p->location);
    check(!b.prerequisite && !y.GetYieldChange(0,2) && !y.CalculateYieldFromDistricts(1).Value(),
          "district destruction detaches building views");
}

void building_hooks() {
    Fixture f;
    auto& owned = f.city.buildings;
    owned.entries = {{5,-1,true},{-1},{5},{-1}};
    std::vector<int> rows{8};
    check(owned.GetBuildingsAtLocation(5, rows) == 2 && rows == std::vector{0,2} &&
          owned.GetBuildingsAtLocation(-1, rows) == 2 && rows == std::vector{1,3} &&
          !owned.GetBuildingsAtLocation(99, rows) && rows.empty(), "location order includes pillaged and -1");
    owned.ChangeNumUnitsSupported(0, 32769);
    check(owned.GetNumUnitsSupported(0) == -32768, "supported slots store signed shorts");
    owned.ChangeNumUnitsSupported(0, -65537);
    check(owned.GetNumUnitsSupported(0) == 32767, "only low delta word");
    CityYields y{f.city.city, f.city.citizens, f.queue, f.yields, f.city.plot_state};
    y.buildings.resize(4);
    y.build_building[0] = 2;
    y.buildings[2].replaces = {0};
    y.ChangeYieldModifier(0, 1, 50);
    y.ChangeYieldModifier(1, 1, 20);
    y.ChangeYieldModifier(2, 1, 10);
    check(y.FindUpdateModifier(2,1) == &y.modifiers[2] && y.GetYieldModifier(2,1) == 50,
          "update exact type, read generic equivalent");
    y.RemoveYieldModifier(0,1);
    check(y.modifiers.size() == 2 && y.modifiers[0].building == 2, "modifier swap removal");
    y.ChangeYieldModifier(2, 1, -10);
    y.ChangeYieldModifier(0, -1, 3);
    check(!y.FindUpdateModifier(2,1) && y.modifiers.size() == 1, "cancel existing modifier");
    y.ChangeYieldChange(0, 1, INT32_MAX);
    y.ChangeYieldChange(2, 1, 1);
    y.ChangeYieldChange(1, 2, 5);
    y.ChangeYieldChange(3, 3, 7);
    check(y.FindUpdateChange(2,1) == &y.adjustments.front() && y.GetYieldChange(2,1) == INT32_MIN,
          "replacement flat adjustment wraps in place");
    y.RemoveYieldChange(2,1);
    check(y.adjustments.front().building == 3 && !y.FindUpdateChange(0,1), "flat swap removal");
    y.ChangeYieldChangeCityStates(0, 1, 4);
    y.ChangeYieldChangeCityStates(2, 1, 3);
    y.ChangeYieldChangeCityStates(1, 2, 5);
    y.ChangeYieldChangeCityStates(3, 3, 7);
    check(y.FindUpdateChangeCityStates(2,1) == &y.city_states.front() && y.GetYieldChangeCityStates(2,1) == 7,
          "city-state replacement");
    y.RemoveYieldChangeCityStates(2,1);
    check(y.city_states.front().building == 3 && !y.FindUpdateChangeCityStates(0,1), "city-state swap removal");
    y.ChangeYieldChange(0, 1, 0);
    y.ChangeYieldChangeCityStates(0, 1, 0);
    check(y.adjustments.size() == 3 && y.city_states.size() == 3, "zero inserted on miss");
    y.ChangeYieldChange(2, 1, 0);
    y.ChangeYieldChangeCityStates(2, 1, 0);
    y.ChangeYieldChange(-1, 1, 7);
    y.ChangeYieldChangeCityStates(2, -1, 7);
    check(y.adjustments.size() == 2 && y.city_states.size() == 2, "zero removal and sentinel rejection");
    y.buildings[2].wonder = true;
    y.ChangeWonderYieldChange(-1, 3);
    y.ChangeWonderYieldChange(1, 6);
    y.ChangeWonderYieldChange(1, -6);
    check(y.wonder_changes.size() == 2 && y.GetYieldChange(2,1) == 0, "wonder zero retained");
    y.ChangeWonderYieldChange(1, 2);
    y.ChangeYieldChange(0,1,2);
    y.ChangeYieldModifier(0,1,50);
    y.ChangeYieldChangeCityStates(0,1,3);
    check(y.CalculateYieldFromOwnedBuilding(2,1) == 9*256, "wonder plus flat before percent, then city states");
}
} // namespace

int main() try {
    district_slots();
    player_creation();
    district_identity();
    district_archive();
    aircraft();
    reset();
    district_costs();
    completion();
    production();
    training();
    regional();
    building_hooks();
    return 0;
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
