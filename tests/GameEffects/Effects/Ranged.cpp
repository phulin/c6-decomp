#include "GameEffects/Effects/Ranged.hpp"

#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::RangedOperations;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

void priority_modifiers() {
    Unit unit;
    SetBypassCombatUnits(unit, true);
    SetFightWhileEmbarked(unit, true);
    check(CanBypassCombatUnits(unit) && CanFightWhileEmbarked(unit), "independent combat abilities");
    GameEffects::Effects::AdjustUnitBypassCombatUnit bypass;
    check(bypass.Initialize({}) && bypass.Apply(unit) && !CanBypassCombatUnits(unit) &&
          CanFightWhileEmbarked(unit) && bypass.Remove(unit) && CanBypassCombatUnits(unit),
          "missing Bypass defaults false, removal inverts it");
    check(bypass.Initialize(true) && bypass.Apply(unit) && CanBypassCombatUnits(unit) &&
          bypass.Remove(unit) && !CanBypassCombatUnits(unit), "bypass removal does not restore prior state");
    GameEffects::Effects::AdjustUnitFightWhileEmbarked fight;
    check(fight.Initialize({}) && fight.Apply(unit) && !CanFightWhileEmbarked(unit) &&
          fight.Remove(unit) && CanFightWhileEmbarked(unit), "missing CanFight and inverse removal");
    unit.domain = 2;
    unit.embarked = true;
    check(fight.Initialize(true) && fight.Apply(unit) && CanFightWhileEmbarked(unit, Type::ranged) &&
          fight.Remove(unit) && !CanFightWhileEmbarked(unit, Type::ranged) && !CanBypassCombatUnits(unit),
          "stock ability feeds the embarked ranged rule");
}

} // namespace

int main() {
    priority_modifiers();
}

// XP2 test 0x24b2160 AdjustUnitBypassCombatUnit::AdjustUnitBypassCombatUnit
// XP2 test 0x2612de0 AdjustUnitFightWhileEmbarked::AdjustUnitFightWhileEmbarked
