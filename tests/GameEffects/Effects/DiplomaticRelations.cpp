#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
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
    Simulation::Test::PlayerAmountFixture live;
    live.upkeep.diplomacy = &p;
    using Simulation::Test::CreateAmount;
    auto scale = CreateAmount<GameEffects::Effects::AdjustPlayerWarmongerMultiplier>(live, nullptr);
    check(scale->Apply(live.recipient, 0) && p.warmonger_scaling_q8 == 256, "default multiplier");
    live.definition->arguments = {{"Amount", "-1.00390625"}};
    check(scale->Initialize(live.params) && scale->Apply(live.recipient, 0) &&
          !scale->SupportsRemove() && !scale->Remove(live.recipient, 0) && p.warmonger_scaling_q8 == -257,
          "warmonger multiplier keeps fraction and rejects removal");
    live.definition->arguments = {{"Amount", "65536.00390625"}};
    check(scale->Initialize(live.params) && scale->Apply(live.recipient, 0) &&
          p.warmonger_scaling_q8 == 0x1000000, "binary32 rounding");
    auto& culture = live.upkeep.culture;
    auto intolerance = CreateAmount<GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance>(live, nullptr);
    check(intolerance->Apply(live.recipient, 0) && culture.GetOtherGovernmentIntoleranceMultiplier() == 512,
          "default intolerance adds one");
    live.definition->arguments = {{"IntoleranceMultiplier", "-1.00390625"}, {"SameEraIntoleranceFlatBonus", "1.99609375"}};
    check(intolerance->Initialize(live.params) && intolerance->Apply(live.recipient, 0) &&
          !culture.GetOtherGovernmentIntoleranceMultiplier() && culture.other_government_intolerance_modifier == 1 &&
          intolerance->Remove(live.recipient, 0) && culture.GetOtherGovernmentIntoleranceMultiplier() == 512 &&
          !culture.other_government_intolerance_modifier, "signed floor before applying and undoing culture changes");
    p.ChangeAlliedWarWarmongerDiscount(INT32_MAX);
    p.ChangeJointWarExperienceRange(-1);
    p.ChangeJointWarPlunderMultiplier(2);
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
    auto cap = CreateAmount<GameEffects::Effects::AdjustPlayerMaxWarmongerPercent>(live, "45.00390625", "MaxPercent");
    check(p.GetMaxWarmongerPercent() == INT32_MAX, "initial warmonger cap");
    p.SetMaxWarmongerPercent(80);
    check(cap->Apply(live.recipient, 0) &&
          p.GetMaxWarmongerPercent() == 45 && cap->Remove(live.recipient, 0) && !p.GetMaxWarmongerPercent(),
          "cap removal writes zero even after a previous cap");

    p.ChangeEnemyWarWearinessMultiplier(1);
    p.ChangeDomesticWarWearinessMultiplier(2);
    p.ChangeOverallWarWearinessMultiplier(3);
    const auto unchanged = [&] {
        return p.GetEnemyWarWearinessMultiplier() == 1 && p.GetDomesticWarWearinessMultiplier() == 2 &&
               p.GetOverallWarWearinessMultiplier() == 3;
    };
    auto wear = CreateAmount<GameEffects::Effects::AdjustWarWeariness>(live, nullptr);
    auto apply = [&](GameEffects::ArgumentList args) {
        live.definition->arguments = std::move(args);
        return wear->Initialize(live.params) && wear->Apply(live.recipient, 0);
    };
    auto undo = [&] { return wear->Remove(live.recipient, 0) && unchanged(); };
    check(apply({{"Amount", "-0.00390625"}, {"Enemy", "1"}, {"Domestic", "1"}, {"Overall", "1"}}) &&
          !p.GetEnemyWarWearinessMultiplier() && p.GetDomesticWarWearinessMultiplier() == 2 &&
          p.GetOverallWarWearinessMultiplier() == 3 && undo(), "enemy takes priority");
    check(apply({{"Amount", "1.00390625"}, {"Domestic", "1"}, {"Overall", "1"}}) &&
          p.GetDomesticWarWearinessMultiplier() == 3 && p.GetOverallWarWearinessMultiplier() == 3 && undo(),
          "domestic before overall");
    check(apply({{"Amount", "-2"}, {"Overall", "1"}}) && p.GetOverallWarWearinessMultiplier() == 1 && undo(), "overall change");
    check(apply({{"Amount", "3"}}) && unchanged() && undo() && apply({}) && unchanged(),
          "all flags absent succeeds without change");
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
