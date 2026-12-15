#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameEffects/Effects/DiplomaticRelations.hpp"
#include "PlayerAmountEffectFixture.hpp"

#include <cstdint>
#include <iostream>
#include <stdexcept>

namespace {

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

void TestDiplomaticWarEffects() {
    GameCore::Player::Diplomacy p;
    GameEffects::Effects::AdjustPlayerWarmongerMultiplier scale;
    check(!scale.amount_q8 && scale.Initialize() && scale.amount_q8 == 256 && scale.Initialize(-257) && scale.Apply(p) &&
          !scale.SupportsRemove() && !scale.Remove(p) && p.warmonger_scaling_q8 == -257,
          "warmonger multiplier keeps fraction and rejects removal");
    check(scale.Initialize(0x1000001) && scale.Apply(p) && p.warmonger_scaling_q8 == 0x1000000 &&
          scale.Initialize(INT32_MAX) && scale.amount_q8 == INT32_MIN, "binary32 rounding and low word");
    GameCore::Game::Culture game;
    GameCore::Player::Culture culture{game};
    GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance intolerance;
    check(intolerance.Initialize() && intolerance.multiplier == 1 && !intolerance.flat_bonus &&
          intolerance.Apply(culture) && culture.GetOtherGovernmentIntoleranceMultiplier() == 512,
          "default intolerance adds one");
    check(intolerance.Initialize(-257, 511) && intolerance.Apply(culture) &&
          !culture.GetOtherGovernmentIntoleranceMultiplier() && culture.other_government_intolerance_modifier == 1 &&
          intolerance.Remove(culture) && culture.GetOtherGovernmentIntoleranceMultiplier() == 512 &&
          !culture.other_government_intolerance_modifier, "signed floor before applying and undoing culture changes");
    p.ChangeAlliedWarWarmongerDiscount(INT32_MAX);
    p.ChangeJointWarExperienceRange(-1);
    p.ChangeJointWarPlunderMultiplier(2);
    Simulation::Test::PlayerAmountFixture live;
    live.upkeep.diplomacy = &p;
    using Simulation::Test::CreateAmount;
    auto discount = CreateAmount<GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount>(live, "1.99609375", "Discount");
    auto experience = CreateAmount<GameEffects::Effects::AdjustPlayerJointWarExperience>(live, "4.00390625", "Range");
    auto plunder = CreateAmount<GameEffects::Effects::AdjustPlayerJointWarPlunder>(live, "-1.00390625", "Multiplier");
    check(discount->Apply(live.recipient, 0) &&
          p.allied_war_discount == INT32_MIN && discount->Remove(live.recipient, 0) && p.allied_war_discount == INT32_MAX,
          "allied war discount wraps and removes");
    check(experience->Apply(live.recipient, 0) &&
          p.GetJointWarExperienceRange() == 3 && experience->Remove(live.recipient, 0) && p.GetJointWarExperienceRange() == -1,
          "joint war range stacks");
    check(plunder->Apply(live.recipient, 0) &&
          p.GetJointWarPlunderMultiplier() == 0 && plunder->Remove(live.recipient, 0) && p.GetJointWarPlunderMultiplier() == 2,
          "negative Q8 rounds down");
    live.definition->arguments = {{"Amount", "99"}};
    check(plunder->Initialize(live.params) && plunder->Apply(live.recipient, 0) &&
          p.GetJointWarPlunderMultiplier() == 2, "missing Multiplier resets the product to zero");
    GameEffects::Effects::AdjustPlayerMaxWarmongerPercent cap;
    check(p.GetMaxWarmongerPercent() == INT32_MAX, "initial warmonger cap");
    p.SetMaxWarmongerPercent(80);
    check(cap.Initialize(45 * 256 + 1) && cap.max_percent == 45 && cap.Apply(p) &&
          p.GetMaxWarmongerPercent() == 45 && cap.Remove(p) && !p.GetMaxWarmongerPercent(),
          "cap removal writes zero even after a previous cap");

    p.ChangeEnemyWarWearinessMultiplier(1);
    p.ChangeDomesticWarWearinessMultiplier(2);
    p.ChangeOverallWarWearinessMultiplier(3);
    const auto unchanged = [&] {
        return p.GetEnemyWarWearinessMultiplier() == 1 && p.GetDomesticWarWearinessMultiplier() == 2 &&
               p.GetOverallWarWearinessMultiplier() == 3;
    };
    GameEffects::Effects::AdjustWarWeariness wear;
    check(wear.Initialize(-1, true, true, true) && wear.amount == -1 && wear.Apply(p) &&
          !p.GetEnemyWarWearinessMultiplier() && p.GetDomesticWarWearinessMultiplier() == 2 &&
          p.GetOverallWarWearinessMultiplier() == 3 && wear.Remove(p) && unchanged(), "enemy takes priority");
    check(wear.Initialize(257, false, true, true) && wear.Apply(p) && p.GetDomesticWarWearinessMultiplier() == 3 &&
          p.GetOverallWarWearinessMultiplier() == 3 && wear.Remove(p) && unchanged(), "domestic before overall");
    check(wear.Initialize(-512, false, false, true) && wear.Apply(p) && p.GetOverallWarWearinessMultiplier() == 1 &&
          wear.Remove(p) && unchanged(), "overall change");
    check(wear.Initialize(768) && wear.Apply(p) && unchanged() && wear.Remove(p) && unchanged() &&
          wear.Initialize() && !wear.amount, "all flags absent succeeds without change");

}


} // namespace

int main() {
    try {
        TestDiplomaticWarEffects();
    } catch (const std::exception& error) {
        std::cerr << error.what() << std::endl;
        return 1;
    }
}

// XP2 test 0x25e7480 AdjustBlockEntryUnitType::AdjustBlockEntryUnitType
// XP2 test 0x24946e0 AdjustPlayerEnforceBorders::AdjustPlayerEnforceBorders
// XP2 test 0x2498840 AdjustPlayerMaxWarmongerPercent::AdjustPlayerMaxWarmongerPercent
// XP2 test 0x2499860 AdjustPlayerOtherGovernmentIntolerance::AdjustPlayerOtherGovernmentIntolerance
// XP2 test 0x24ccba0 AdjustWarWeariness::AdjustWarWeariness
// XP2 test 0x2597e90 AlliancePlayerCultureSharingWithAlly::AlliancePlayerCultureSharingWithAlly
// XP2 test 0x25983f0 AlliancePlayerEnvoyPointsPerAllyTributary::AlliancePlayerEnvoyPointsPerAllyTributary
// XP2 test 0x2599ed0 AlliancePlayerFaithIncomeFromAllyReligion::AlliancePlayerFaithIncomeFromAllyReligion
// XP2 test 0x2598950 AlliancePlayerReligiousPressure::AlliancePlayerReligiousPressure
// XP2 test 0x2598eb0 AlliancePlayerResearchAgreement::AlliancePlayerResearchAgreement
// XP2 test 0x2599410 AlliancePlayerScienceForAllyTechs::AlliancePlayerScienceForAllyTechs
// XP2 test 0x2599970 AlliancePlayerTourismSharingWithAlly::AlliancePlayerTourismSharingWithAlly
// XP2 test 0x261d500 DisableGrievanceDecay::DisableGrievanceDecay
