#include "GameEffects/Effects/UnitHealing.hpp"
#include "GameCore/Unit/Movement.hpp"
#include "HealingFixture.hpp"

#include <stdexcept>

namespace {
using healing_tests::Log;
using namespace Simulation;
using namespace Simulation::Combat;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void territory_effects() {
    MeleeUnit unit;
    GameEffects::Effects::AdjustUnitHealingModifiers ordinary;
    GameEffects::Effects::AdjustUnitHealingReligionModifiers faith;
    check(ordinary.Apply(nullptr) && ordinary.Remove(nullptr) && faith.Apply(nullptr) && faith.Remove(nullptr),
          "both effects accept missing subjects");
    for (auto type : {"ALL", "FRIENDLY", "NEUTRAL", "ENEMY"}) {
        check(ordinary.Initialize(3 * 256 + 255, type) && faith.Initialize(-257, type),
              "territory names accepted");
        check(ordinary.Apply(&unit) && faith.Apply(&unit), "effects applied");
        const std::string_view name = type;
        auto expected = [&](std::string_view territory, int amount) {
            return name == "ALL" || name == territory ? amount : 0;
        };
        check(unit.healing == GameCore::Unit::HealthModifiers{expected("ENEMY", 3), expected("NEUTRAL", 3), expected("FRIENDLY", 3)}
              && unit.religious_healing == GameCore::Unit::HealthReligionModifiers{expected("ENEMY", -2), expected("NEUTRAL", -2),
                                                                  expected("FRIENDLY", -2)},
              "integer amounts assigned to matching counters");
        check(ordinary.Remove(&unit) && faith.Remove(&unit) && unit.healing == GameCore::Unit::HealthModifiers{} &&
              unit.religious_healing == GameCore::Unit::HealthReligionModifiers{}, "remove reverses each counter");
    }
    check(!ordinary.Initialize({}, "enemy") && !faith.Initialize(9 * 256, "") &&
          ordinary.amount == 0 && faith.amount == 9 &&
          ordinary.territory == Territory::enemy && faith.territory == Territory::enemy,
          "amount stored before exact type validation");
}

void instant_and_action() {
    MeleeUnit unit;
    Log log;
    GameEffects::Effects::AdjustUnitHeal heal;
    check(heal.Initialize({}) && !heal.amount && heal.Initialize(5 * 256 + 1) && heal.amount == 5,
          "instant amount defaults and Q8");
    check(!heal.Apply(unit, log) && log.calls.empty(), "no SetDamage when already healthy");
    unit.damage = 4;
    check(!heal.Apply(unit, log) && unit.damage == 0 && log.calls == "DQC",
          "instant heal clears queue without UnitHealed, returns false");
    check(!heal.SupportsRemove() && !heal.Remove(unit) && unit.damage == 0, "instant heal is irreversible");
    unit.damage = 99;
    check(heal.Initialize(-1) && !heal.Apply(unit, log) && unit.damage == 100 && log.calls == "DQCD",
          "negative amount can damage without manager kill");
    heal.amount = INT32_MIN;
    check(!heal.Apply(unit, log) && !unit.damage && log.calls == "DQCDDQC", "wrapped subtraction before max");

    Simulation::Movement::Unit move{};
    GameEffects::Effects::GrantHealAfterAction grant;
    SetHealAfterAction(move, true);
    check(CanHealAfterAction(move) && !move.eligible_to_heal, "action permission is separate from eligibility");
    check(!grant.SupportsRemove() && grant.Remove(move) && !CanHealAfterAction(move) &&
          grant.Apply(move) && move.can_heal_after_action, "explicit remove clears even when unsupported");
}

} // namespace

int main() {
    territory_effects();
    instant_and_action();
}

// XP2 test 0x2580910 AdjustDisableHealing::AdjustDisableHealing

// XP2 test 0x24bc2d0 AdjustUnitHeal::AdjustUnitHeal

// XP2 test 0x24bc830 AdjustUnitHealingModifiers::AdjustUnitHealingModifiers

// XP2 test 0x24bcd90 AdjustUnitHealingReligionModifiers::AdjustUnitHealingReligionModifiers

// XP2 test 0x24c5400 AdjustUnitPostCombatHeal::AdjustUnitPostCombatHeal

// XP2 test 0x24e8c50 GrantHealAfterAction::GrantHealAfterAction
