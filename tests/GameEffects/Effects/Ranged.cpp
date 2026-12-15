#include "GameEffects/Effects/Ranged.hpp"

#include "GameCore/Combat/Ranged.hpp"
#include "UnitOwnerFixture.hpp"
#include "UnitAmountEffectFixture.hpp"

#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::RangedOperations;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

void priority_modifiers() {
    owner_tests::Fixture f;
    auto& actor = *f.grants.InitUnit(0, owner_tests::warrior, owner_tests::center);
    Test::UnitAmountFixture live{f.cities, actor};
    auto& unit = f.moving(actor);
    SetFightWhileEmbarked(unit, true);
    Test::CheckBoolean<GameEffects::Effects::AdjustUnitBypassCombatUnit>(live, live.subject, "Bypass", false,
        [&] { return CanBypassCombatUnits(unit); });
    check(CanFightWhileEmbarked(unit), "independent combat abilities");
    unit.domain = 2;
    unit.embarked = true;
    Test::CheckBoolean<GameEffects::Effects::AdjustUnitFightWhileEmbarked>(live, live.subject, "CanFight", false,
        [&] { return CanFightWhileEmbarked(unit, Type::ranged); });
    check(!actor.health.can_fight_embarked && !CanBypassCombatUnits(unit), "both abilities removed");
    f.unchanged_rng();
}

} // namespace

int main() {
    priority_modifiers();
}
