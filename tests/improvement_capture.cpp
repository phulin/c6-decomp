#include "c6/improvement_capture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;

void check(bool value, const char* message) {
    if (!value) throw std::runtime_error(message);
}

struct Actor {
    movement::Unit movement;
    combat::MeleeUnit health;
    skip_turn::Operations operations;
    TurnUnit unit{movement, health, operations};
    Actor(int owner, int strength) {
        health.owner = owner;
        movement.combat = strength;
    }
};

void test_occupation() {
    Map map{6, 4, false, false};
    ImprovementCapture rules{0, false, map};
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

void test_air_slots() {
    Map map{6, 4, false, false};
    ImprovementCapture rules{0, true, map};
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
    site.improvement_is_parent = true;
    site.children = {{0, 3, 1}, {0, 1, 2}, {0, 1, 3}, {0, 1, 4}};
    rules.at_war = [](int other) { return other == 1; };
    std::vector<int> order;
    rules.find_unit = [&](NotificationTarget child) -> TurnUnit* {
        order.push_back(child.id);
        if (child.id == 2) return nullptr;
        return child.id == 3 ? &air.unit : &stranded.unit;
    };
    rules.try_rebase = [&](TurnUnit& unit, const auto& plot, bool force) {
        check(force && plot.location == map.GetPlotXY(7), "force rebase on original plot");
        site.children.clear();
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
        test_air_slots();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
