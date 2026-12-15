#include "GameEffects/Effects/UnitActions.hpp"

#include "UnitOwnerFixture.hpp"
#include "UnitAmountEffectFixture.hpp"

namespace {
using namespace Simulation;

using namespace GameEffects::Effects;
using namespace owner_tests;

void modifiers() {
    Fixture f;
    auto& unit = *f.grants.InitUnit(0, warrior, center);
    Test::UnitAmountFixture live{f.cities, unit};
    auto& m = f.moving(unit).modifiers;
    check(!m.CanParadrop() && m.GetJumpRange() == 0, "initial movement modifiers");
    Test::CheckBoolean<AdjustUnitParadropAbility>(live, live.subject, "CanDrop", false, [&] { return m.CanParadrop(); });
    auto ability = Test::CreateAmount<AdjustUnitJumpAbility>(live, nullptr);
    check(ability->Apply(live.subject, 0) && !m.GetJumpRange() &&
          ability->Remove(live.subject, 0) && m.GetJumpRange() == 1, "remove zero jump sets one");
    ability = Test::CreateAmount<AdjustUnitJumpAbility>(live, "-0.00390625", "Range");
    check(ability->Apply(live.subject, 0) && m.GetJumpRange() == -1, "negative fraction floors");
    ability = Test::CreateAmount<AdjustUnitJumpAbility>(live, "3.99609375", "Range");
    check(ability->Apply(live.subject, 0) && m.GetJumpRange() == 3 &&
          ability->Remove(live.subject, 0) && !m.GetJumpRange(), "signed Q8 conversion and logical negation");
    f.unchanged_rng();
}

void raid_modifiers() {
    Fixture f;
    auto& unit = *f.grants.InitUnit(0, warrior, center);
    Test::UnitAmountFixture live{f.cities, unit};
    auto& m = unit.EditCombatModifiers().raid;
    check(!m.CanConductRaid() && !m.CanCaptureCombatUnits(), "initial abilities");
    m.capture_combat = true;
    m.SetConductRaid(true);
    check(m.CanCaptureCombatUnits() && m.CanConductRaid(), "independent raid and capture");
    m.ChangeRaidBonus(INT32_MAX);
    m.ChangeRaidBonus(1);
    check(m.GetRaidBonus() == INT32_MIN, "wrapped bonus");
    m.ChangeRaidBonus(INT32_MIN);
    live.definition->arguments = {{"CanRaid", "true"}, {"Bonus", "5.99609375"}};
    auto raid = GameEffects::Factories::EffectFactory<AdjustUnitRaiding>().Create(live.params);
    check(raid && !raid->Apply(live.owner, 0) && raid->Apply(live.subject, 0) &&
          m.CanConductRaid() && m.GetRaidBonus() == 5, "Q8 bonus");
    check(raid->Remove(live.subject, 0) && !m.CanConductRaid() && m.GetRaidBonus() == 0, "revoke");
    raid = Test::CreateAmount<AdjustUnitRaiding>(live, "-0.00390625", "Bonus");
    check(raid->Apply(live.subject, 0) && m.GetRaidBonus() == -1 &&
          raid->Remove(live.subject, 0) && m.CanConductRaid(), "negative fraction and inverted flag");
    auto advanced = Test::CreateAmount<AdjustUnitAdvancedCoastalRaid>(live, nullptr);
    check(advanced->Apply(live.subject, 0) && m.advanced == -1 &&
          advanced->Remove(live.subject, 0) && m.advanced == 0, "default negative adjustment");
    m.ChangeAdvancedCoastalRaid(1);
    advanced = Test::CreateAmount<AdjustUnitAdvancedCoastalRaid>(live, "true", "UseAdvancedCoastalRaid");
    check(advanced->Apply(live.subject, 0) && m.advanced == 2 &&
          advanced->Remove(live.subject, 0) && m.GetAdvancedCoastalRaid(), "stacked advanced raids");
    m.ChangeAdvancedCoastalRaid(-1);
    check(!m.GetAdvancedCoastalRaid(), "positive count required");
    f.unchanged_rng();
}

} // namespace

int main() {
    modifiers();
    raid_modifiers();
}
