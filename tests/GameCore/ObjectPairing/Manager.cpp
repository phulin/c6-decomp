#include "GameCore/ObjectPairing/Manager.hpp"
#include "Simulation/Movement/Unit.hpp"
#include "GameCore/Player/Processor.hpp"
#include "Simulation/TurnUnit.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"

#include <iostream>
#include <stdexcept>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

void component_ids();
void governor_ids();
void national_park_ids();
void drought_ids();
void one_off_ids();
void map_parameter_ids();

namespace {
using namespace Simulation;

void check(bool value, const char* message) {
    if (!value) throw std::runtime_error(message);
}

struct Actor {
    Simulation::Movement::Unit movement;
    Combat::MeleeUnit health;
    SkipTurn::Operations operations;
    TurnUnit unit{movement, health, operations};
    Actor(int owner, int strength) {
        health.owner = owner;
        movement.combat = strength;
    }
};

void test_occupation() {
    GameCore::Map::IInstance map{6, 4, false, false};
    GameCore::ObjectPairing::Manager pairing;
    ImprovementCapture rules{0, false, map, pairing};
    Actor fighter{1, 10}, civilian{2, 0}, dead{3, 20};
    dead.health.delayed_death = true;
    auto& site = rules.plots[7];
    site.layer_zero = {nullptr, &civilian.unit, &dead.unit};
    rules.at_war = [](int owner) { return owner != 0; };
    check(!rules.IsOccupiedByEnemy(7, false), "combat and live unit gates");
    site.layer_zero.insert(site.layer_zero.begin(), &fighter.unit);
    check(rules.IsOccupiedByEnemy(7, false) && !rules.IsOccupiedByEnemy(7, true),
          "major test applies to the improvement player");
    rules.major = true;
    check(!rules.IsOccupiedByEnemy(7) && rules.GetOccupyingPlayer(7) == -1, "unlisted improvement");
    rules.improvement_plots = {8, 7, -1};
    check(rules.GetImprovementPlots()[1] == 7 && rules.IsOccupiedByEnemy(7) &&
          rules.GetOccupyingPlayer(7) == 2 && !rules.IsOccupiedByEnemy(-1),
          "last live owner wins independently of enemy combat query");
    rules.at_war = [](int) { return false; };
    check(!rules.IsOccupiedByEnemy(7) && rules.GetOccupyingPlayer(7) == 2, "peace");
    rules.HandleImprovementVisResets(0);
    PlayerCities::DoTurnActivate(0);
    PlayerHeroes::DoTurn();
    check(rules.GetOccupyingPlayer(7) == 2, "inert activation hooks");
}

void test_pairing() {
    component_ids();
    governor_ids();
    national_park_ids();
    drought_ids();
    one_off_ids();
    map_parameter_ids();
    using Key = GameCore::Player::ComponentID;
    struct Pairing : GameCore::ObjectPairing::Manager {
        int resets = 0;
        void Reset() override { ++resets; Manager::Reset(); }
    } pairs;
    const auto invalid = GameCore::ObjectPairing::Manager::invalid;
    const Key base{PlayerTypes(2), 7, Key::IMPROVEMENT};
    const Key other{PlayerTypes(2), 8, Key::IMPROVEMENT};
    const Key a{PlayerTypes(2), 7, Key::UNIT}, b{PlayerTypes(1), 7, Key::UNIT};
    check(Key(&base) == base && Key(nullptr) == invalid && Key{} == invalid, "pairing pointer keys");
    check(base.GetBits() == 0x0000000700460002ULL && invalid.GetBits() == 0xffffffff0000ffffULL &&
          Key{PlayerTypes(2), 0, Key::Type(-1)}.GetType() == -1 && a.GetType() == 1, "component packing and sign extension");
    check(base != a && a != b && base != other && !(base != base) &&
          !(base == a) && !(a == b) && !(base == other), "all three key fields participate");
    std::vector<unsigned> reports;
    pairs.report = [&](unsigned subtype, Key parent, Key child) {
        reports.push_back(subtype);
        check(pairs.GetParent(child) == (subtype == pairs.added ? parent : invalid),
              "both maps updated before event");
    };
    check(!pairs.AddChild(invalid, a) && !pairs.AddChild(base, invalid) &&
          !pairs.RemoveChild(base, a) && pairs.GetChildren(invalid).empty() &&
          pairs.GetParent(invalid) == invalid, "invalid and absent keys");
    check(pairs.AddChild(Key(base.GetBits()), b) && pairs.AddChild(base, a) && !pairs.AddChild(base, b) &&
          pairs.GetNumChildren(base) == 2 && pairs.GetChildren(base) == std::vector{b,a},
          "insertion order and duplicates");
    Components::Context context;
    Components::Game game{context, {}};
    pairs.Initialize(&game);
    check(pairs.parent == &game && pairs.GetParent(a) == base, "attach without resetting pairs");
    pairs.Initialize(nullptr);
    check(!pairs.parent && pairs.GetParent(b) == base, "null parent clears binding only");
    pairs.DoTurn();
    check(!pairs.MoveChild(base, b) && pairs.MoveChild(other, b) && pairs.GetChildren(base) == std::vector{a}
          && pairs.GetParent(b) == other && !pairs.RemoveChild(base, b), "move by full key");
    check(!pairs.MoveChild(invalid, b) && !pairs.GetNumChildren(other) &&
          reports == std::vector<unsigned>{pairs.added, pairs.added, pairs.removed, pairs.added, pairs.removed},
          "moving to invalid removes the previous pairing before failed add");
    pairs.Reset();
    check(!pairs.GetNumChildren(base) && pairs.GetParent(a) == invalid && reports.size() == 5,
          "reset without removal events");
    pairs.Initialize(&game);
    pairs.AddChild(base, a);
    Components::Component& component = pairs;
    component.Uninitialize();
    check(pairs.resets == 2 && pairs.parent == &game && !pairs.GetNumChildren(base) &&
          pairs.GetParent(a) == invalid && reports.size() == 6,
          "shutdown dispatches virtual reset without removal events or detaching the game");
}

void test_rebase() {
    GameCore::Map::IInstance map{6, 4, false, false};
    GameCore::ObjectPairing::Manager pairs;
    ImprovementCapture rules{0, true, map, pairs};
    Actor enemy{1, 10}, plane{0, 10};
    rules.at_war = [](int other) { return other == 1; };
    std::vector<int> visits;
    rules.find_unit = [&](GameCore::Player::ComponentID key) -> TurnUnit* {
        visits.push_back(key.GetID());
        return key.GetID() == 11 ? nullptr : &plane.unit;
    };
    rules.try_rebase = [&](TurnUnit&, const GameCore::Map::IInstance::Plot& plot, bool forced) {
        check(forced, "forced placement flag");
        visits.push_back(-plot.index);
        return true;
    };
    const ComponentID children[]{{PlayerTypes(0), 10, ComponentID::DISTRICT}, {PlayerTypes(0), 11, ComponentID::UNIT}, {PlayerTypes(0), 12, ComponentID::UNIT}};
    rules.ExecuteForcedUnitRebase(std::span{children}, map.GetPlotXY(8));
    check(visits == std::vector{11,12,-8}, "unit children only and missing unit");
    for (int i = 1; i <= 6; ++i) {
        ComponentID id{PlayerTypes(0), static_cast<unsigned>(i), ComponentID::DISTRICT};
        rules.districts.push_back({id, i, i == 2 ? 0 : 1, i != 1, i != 3, i < 5});
        pairs.AddChild(id, {PlayerTypes(0), 100u + id.GetID(), ComponentID::UNIT});
    }
    visits.clear();
    rules.ExecuteForcedUnitRebase(rules.districts[0].key, map.GetPlotXY(1));
    check(visits == std::vector{101,-1}, "component dispatch");
    rules.plots[6].layer_zero = {&enemy.unit};
    rules.improvement_plots = {7,8,9,10,11};
    rules.definitions[2] = {false, false, 2};
    for (int i : rules.improvement_plots) {
        auto& site = rules.plots[i];
        site.type = i == 11 ? 3 : 2;
        site.improvement_owner = 0;
        site.pillaged = i != 8 && i != 9;
        const auto key = site.GetImprovementID(i);
        if (i == 10) pairs.AddChild(key, key);
        if (i == 9) site.layer_zero = {&enemy.unit};
        pairs.AddChild(key, {PlayerTypes(0), 200u + key.GetID(), ComponentID::UNIT});
    }
    visits.clear();
    rules.ExecuteForcedUnitRebase();
    check(visits == std::vector{104,-4,106,-6,207,-7,209,-9},
          "pillaged or occupied districts first, then air improvements except self-parent");
}

void test_air_slots() {
    GameCore::Map::IInstance map{6, 4, false, false};
    GameCore::ObjectPairing::Manager pairing;
    ImprovementCapture rules{0, true, map, pairing};
    Actor fighter{1, 10}, air{0, 20}, stranded{0, 10};
    rules.improvement_plots = {1, 2, 3, 4, 5, 7, 8};
    rules.definitions = {{2, {false, true}}, {3, {true, false}}, {4, {true, true, 1}}};
    for (int id : rules.improvement_plots) {
        auto& site = rules.plots[id];
        site.type = id < 4 ? id : 4;
        site.improvement_owner = 0;
        site.layer_zero = {&fighter.unit};
    }
    rules.plots[4].has_owning_city = true;
    rules.plots[5].layer_zero.clear();
    auto& site = rules.plots[7];
    const auto base = site.GetImprovementID(7);
    check(base == ComponentID{PlayerTypes(0), 7, ComponentID::IMPROVEMENT}, "owner, component type and plot");
    for (const auto& child : {ComponentID{PlayerTypes(0), 1, ComponentID::DISTRICT},
                              ComponentID{PlayerTypes(0), 2, ComponentID::UNIT},
                              ComponentID{PlayerTypes(0), 3, ComponentID::UNIT},
                              ComponentID{PlayerTypes(0), 4, ComponentID::UNIT}}) {
        pairing.AddChild(base, child);
    }
    const auto self = rules.plots[8].GetImprovementID(8);
    pairing.AddChild(self, self);
    pairing.AddChild(self, {PlayerTypes(0), 9, ComponentID::UNIT});
    rules.at_war = [](int other) { return other == 1; };
    std::vector<int> order;
    rules.find_unit = [&](GameCore::Player::ComponentID child) -> TurnUnit* {
        order.push_back(child.GetID());
        if (child.GetID() == 2) return nullptr;
        return child.GetID() == 3 ? &air.unit : &stranded.unit;
    };
    rules.try_rebase = [&](TurnUnit& unit, const auto& plot, bool force) {
        check(force && plot.location == map.GetPlotXY(7), "force rebase on original plot");
        pairing.RemoveChild(base, {PlayerTypes(0), 4, ComponentID::UNIT});
        return &unit == &air.unit;
    };
    rules.notify = [&](int owner, unsigned hash, PlotCoord where) {
        check(!owner && hash == 0xf9daff70 && where == map.GetPlotXY(7), "loss notification");
        order.push_back(5);
    };
    rules.kill = [&](TurnUnit& unit, bool delayed, int killer) {
        check(&unit == &stranded.unit && delayed && killer == -1, "kill unrebasable child");
        unit.health.delayed_death = true;
        order.push_back(6);
    };
    rules.set_improvement = [&](PlotCoord where, int type, int owner, int city, bool flag) {
        const int index = map.GetPlotIndex(where);
        check((index == 7 || index == 8) && !flag && city == -1 &&
              rules.plots.at(index).improvement_owner == owner &&
              ((type == -1 && owner == -1) || (type == 4 && owner == 1)), "replacement arguments");
        order.push_back(index * 10 + owner);
    };
    rules.ExecuteImprovementCaptures();
    check(order == std::vector<int>{2, 3, 4, 5, 6, 69, 71, 79, 81} &&
          site.improvement_owner == 1 && site.type == 4 && stranded.health.delayed_death &&
          rules.plots[4].improvement_owner == 0, "snapshot paired units before two builder calls");
}
} // namespace

int main() {
    try {
        test_occupation();
        test_pairing();
        test_rebase();
        test_air_slots();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x26967a0 Manager::GetInstance
// XP2 test 0x2696df0 Manager::toString
