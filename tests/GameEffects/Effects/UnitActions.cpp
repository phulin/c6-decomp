#include "GameEffects/Effects/UnitActions.hpp"

#include <stdexcept>

namespace {
using namespace Simulation;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

void modifiers() {
    Simulation::Movement::Unit unit;
    auto& m = unit.modifiers;
    check(!m.CanParadrop() && m.GetJumpRange() == 0, "initial movement modifiers");
    m.SetCanParadrop(true);
    m.SetJumpRange(-2);
    check(m.CanParadrop() && m.GetJumpRange() == -2, "signed jump range");
    GameEffects::Effects::AdjustUnitParadropAbility drop;
    check(drop.Initialize({}) && drop.Apply(unit) && !m.CanParadrop() &&
          drop.Remove(unit) && m.CanParadrop(), "missing CanDrop defaults false and removal inverts");
    check(drop.Initialize(true) && drop.Apply(unit) && m.CanParadrop() &&
          drop.Remove(unit) && !m.CanParadrop(), "remove true");
    GameEffects::Effects::AdjustUnitJumpAbility ability;
    check(ability.Initialize({}) && ability.Apply(unit) && !m.GetJumpRange() &&
          ability.Remove(unit) && m.GetJumpRange() == 1, "remove zero jump sets one");
    check(ability.Initialize(-1) && ability.range == -1 && ability.Initialize(1023) &&
          ability.Apply(unit) && m.GetJumpRange() == 3 && ability.Remove(unit) &&
          !m.GetJumpRange(), "signed Q8 conversion and logical negation");
}

void raid_modifiers() {
    CoastalRaid::Modifiers m;
    check(!m.CanConductRaid() && !m.CanCaptureCombatUnits(), "initial abilities");
    m.capture_combat = true;
    m.SetConductRaid(true);
    check(m.CanCaptureCombatUnits() && m.CanConductRaid(), "independent raid and capture");
    m.ChangeRaidBonus(INT32_MAX);
    m.ChangeRaidBonus(1);
    check(m.GetRaidBonus() == INT32_MIN, "wrapped bonus");
    m.ChangeRaidBonus(INT32_MIN);
    GameEffects::Effects::AdjustUnitRaiding raid;
    check(raid.Initialize(true, 5 * 256 + 255) && raid.Apply(m) && m.GetRaidBonus() == 5, "Q8 bonus");
    check(raid.Remove(m) && !m.CanConductRaid() && m.GetRaidBonus() == 0, "revoke");
    check(raid.Initialize(false, -1) && raid.Apply(m) && m.GetRaidBonus() == -1 &&
          raid.Remove(m) && m.CanConductRaid(), "negative fraction and inverted flag");
    GameEffects::Effects::AdjustUnitAdvancedCoastalRaid advanced;
    check(advanced.Initialize() && advanced.Apply(m) && m.advanced == -1 &&
          advanced.Remove(m) && m.advanced == 0, "default negative adjustment");
    m.ChangeAdvancedCoastalRaid(1);
    check(advanced.Initialize(true) && advanced.Apply(m) && m.advanced == 2 &&
          advanced.Remove(m) && m.GetAdvancedCoastalRaid(), "stacked advanced raids");
    m.ChangeAdvancedCoastalRaid(-1);
    check(!m.GetAdvancedCoastalRaid(), "positive count required");
}

} // namespace

int main() {
    modifiers();
    raid_modifiers();
}

// XP2 test 0x2614360 AdjustUnitJumpAbility::AdjustUnitJumpAbility

// XP2 test 0x25958a0 AdjustUnitParadropAbility::AdjustUnitParadropAbility

// XP2 test 0x260fd80 AdjustUnitAdvancedCoastalRaid::AdjustUnitAdvancedCoastalRaid

// XP2 test 0x24c7010 AdjustUnitRaiding::AdjustUnitRaiding

// XP2 test 0x24d2a70 CityLevyUnitsInTerritory::CityLevyUnitsInTerritory

// XP2 test 0x2469ab0 AddExpendedGreatPersonTiles::AddExpendedGreatPersonTiles
