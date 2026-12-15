#include "GameEffects/Effects/Espionage.hpp"
#include "UnitCombatFixture.hpp"

#include <stdexcept>

namespace {
using namespace Simulation;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void assignment_modifiers() {
    unit_combat_tests::Fixture f;
    SpyUnit spy{f.xp};
    UnitOperations::Definitions definitions{{{SkipTurn::skip_hash}}};
    SpyOperations::Types types{definitions, {0}};
    GameCore::Unit::Espionage unit{spy, types};
    unit.ChangeEstablishInCityTimeReduction(-5);
    unit.ChangeCounterSpyAdjacentLevelBoost(1);
    unit.SetCounterSpyEntireCity(true);
    check(unit.GetEstablishInCityTimeReduction() == -5 && unit.GetCounterSpyAdjacentLevelBoost() == 1 &&
          unit.IsCounterspyEntireCity(), "independent espionage fields");
    GameEffects::Effects::AdjustSpyEstablishTime timing;
    GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost levels;
    GameEffects::Effects::AdjustSpyCounterspyEntireCity area;
    check(timing.Initialize() && !timing.reduction && levels.Initialize() && !levels.amount &&
          area.Initialize() && area.enabled, "default modifier arguments");
    check(timing.Initialize(30 * 256 + 255) && timing.Apply(unit) &&
          unit.GetEstablishInCityTimeReduction() == 25 && timing.Remove(unit) &&
          unit.GetEstablishInCityTimeReduction() == -5, "establishment modifier Q8");
    check(levels.Initialize(-257) && levels.Apply(unit) && unit.GetCounterSpyAdjacentLevelBoost() == -1 &&
          levels.Remove(unit) && unit.GetCounterSpyAdjacentLevelBoost() == 1, "negative level Q8");
    check(area.Initialize(false) && area.Apply(unit) && !unit.IsCounterspyEntireCity() &&
          area.Remove(unit) && unit.IsCounterspyEntireCity(), "remove writes inverse");
    unit.ChangeEstablishInCityTimeReduction(INT32_MIN);
    unit.ChangeCounterSpyAdjacentLevelBoost(INT32_MAX);
    check(unit.GetEstablishInCityTimeReduction() == INT32_MAX - 4 &&
          unit.GetCounterSpyAdjacentLevelBoost() == INT32_MIN, "modifier addition wraps");
}

} // namespace

int main() {
    assignment_modifiers();
}

// XP2 test 0x25e79e0 AdjustBoostAllSpies::AdjustBoostAllSpies

// XP2 test 0x24789f0 AdjustCitySpyBonus::AdjustCitySpyBonus

// XP2 test 0x2484ed0 AdjustDistrictWithinOneHexEspionageDefenseBonus::AdjustDistrictWithinOneHexEspionageDefenseBonus

// XP2 test 0x24879d0 AdjustEscapeBoost::AdjustEscapeBoost

// XP2 test 0x2493c20 AdjustPlayerCounterSpyYieldAwardPerLevel::AdjustPlayerCounterSpyYieldAwardPerLevel

// XP2 test 0x249c4d0 AdjustPlayerSpyBonus::AdjustPlayerSpyBonus

// XP2 test 0x249d560 AdjustPlayerTargetCitySpyYieldPercent::AdjustPlayerTargetCitySpyYieldPercent

// XP2 test 0x260cd20 AdjustSpyCounterspyAdjacentLevelBoost::AdjustSpyCounterspyAdjacentLevelBoost

// XP2 test 0x260d280 AdjustSpyCounterspyEntireCity::AdjustSpyCounterspyEntireCity

// XP2 test 0x24abf40 AdjustSpyEstablishTime::AdjustSpyEstablishTime

// XP2 test 0x2592210 AdjustSpyOffensiveOperationTime::AdjustSpyOffensiveOperationTime

// XP2 test 0x24ac4a0 AdjustSpyOperationChance::AdjustSpyOperationChance

// XP2 test 0x24aca00 AdjustSpyOperationTime::AdjustSpyOperationTime

// XP2 test 0x24eef40 GrantSpy::GrantSpy

// XP2 test 0x25a1f70 KillEmergencyTargetSpyInCity::KillEmergencyTargetSpyInCity

// XP2 test 0x24f1a90 GrantUnitTypeUnlimitedPromotionChoices::GrantUnitTypeUnlimitedPromotionChoices
// XP2 test 0x24f96c0 PlayerUnitsGrantRandomBasePromotion::PlayerUnitsGrantRandomBasePromotion
