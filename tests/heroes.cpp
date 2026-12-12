#include "c6/heroes.hpp"
#include "c6/turn.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
using namespace c6;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

void test_allowance() {
    identity::Context context;
    heroes::Manager m{context};
    check(!m.IsActive() && !m.IsAllowedToUse(1), "capability disabled");
    m.enabled = true;
    check(m.IsActive() && m.IsAllowedToUse(1), "no local player");
    m.local = 0;
    m.allowances = {{1, 2}, {2, 1}, {3, 3}};
    check(!m.IsAllowedToUse(0) && !m.IsAllowedToUse(1) && m.IsAllowedToUse(2),
          "single player checks the unit owner");
    m.multiplayer = true;
    m.human = {1, 2, 3, 4};
    check(m.IsAllowedToUse(0) && m.IsAllowedToUse(1) && m.IsAllowedToUse(2) &&
          !m.IsAllowedToUse(3) && !m.IsAllowedToUse(4), "multiplayer allowance and AI exemption");
}

void test_hero() {
    Map map{44, 26, true, false};
    City local{3, 0}, foreign{3, 0}, capital{3, 0};
    identity::CulturalIdentity a{local, 0, {2, 12}, 0}, b{foreign, 1, {43, 12}, 1},
                               c{capital, 1, {1, 12}, 1};
    identity::Player owners[]{{.id=1}, {.id=0}};
    const identity::CulturalIdentity* cities[]{&a, &b, &c};
    identity::Context ctx{.map=&map, .alive=owners, .cities=cities};
    heroes::Manager m{ctx};
    m.enabled = true;
    m.cities = {{0, {&a}}, {1, {&b, &c}}};
    movement::Unit unit{};
    combat::MeleeUnit health{};
    skip_turn::Operations operations{};
    TurnUnit state{unit, health, operations};
    state.location = {0, 12};
    state.hero_class = 3;
    heroes::Hero hero{&state, m};
    heroes::Hero{nullptr, m}.DoEndTurn();
    check(hero.GetClass() == 3 && !hero.GetClassDefinition() &&
          !m.CalculateLoyaltyChangePerTurn(a, nullptr), "absent parent or definition");
    m.classes[3] = {1, -3};
    check(hero.GetClassDefinition() == &m.classes.at(3) &&
          !m.CalculateLoyaltyChangePerTurn(b, &state), "ordinary unit");
    health.hero = true;
    check(!m.CalculateLoyaltyChangePerTurn(a, &state) &&
          m.CalculateLoyaltyChangePerTurn(b, &state) == -3 * 256, "wrap and inclusive radius");
    m.classes[3].radius = 0;
    check(!m.CalculateLoyaltyChangePerTurn(b, &state), "disabled radius");
    m.classes[3].radius = 2;
    a.loyalty_q8 = 90 * 256;
    b.loyalty_q8 = 50 * 256;
    c.loyalty_q8 = 80 * 256;
    c.always_loyal = 1;
    std::vector<int> reports;
    m.report = [&](const auto& city, int amount) {
        check(city.last_change_q8 == amount * 256, "report follows live loyalty change");
        reports.push_back(city.owner);
    };
    health.combat_modifier = std::numeric_limits<int>::max();
    state.ChangeCombatStrengthModifier(1);
    state.ChangeRangedStrengthModifier(-3);
    check(health.combat_modifier == std::numeric_limits<int>::min() &&
          state.ranged_modifier == -3, "signed modifier wrap");
    health.combat_modifier = 0;
    state.hero_strength_per_turn = 2;
    hero.DoEndTurn();
    check(reports == std::vector<int>{1, 0} && a.loyalty_q8 == 87 * 256 &&
          b.loyalty_q8 == 47 * 256 && c.loyalty_q8 == 80 * 256 &&
          health.combat_modifier == 2 && state.ranged_modifier == -3, "ordered end-turn effects");
    reports.clear();
    b.loyalty_q8 = 100 * 256;
    hero.DoEndTurn();
    check(reports == std::vector<int>{0} && b.loyalty_q8 == 100 * 256,
          "full loyalty skips even a negative effect");
    reports.clear();
    m.classes[3].loyalty = 20;
    state.hero_fortify = true;
    unit.ranged_combat = 1;
    hero.DoEndTurn();
    check(reports == std::vector<int>{0} && a.loyalty_q8 == 100 * 256 &&
          health.combat_modifier == 6 && state.ranged_modifier == -1 &&
          operations.fortify_turns == 2, "clamp, ranged change and fortification");
}
}

int main() {
    try {
        test_allowance();
        test_hero();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
