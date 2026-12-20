#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameEffects/Effects/Treasury.hpp"
#include "PlayerAmountEffectFixture.hpp"

#include <stdexcept>

namespace {

constexpr std::int32_t gold = 256;

void Check(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

void CheckEffects() {
    Simulation::Test::PlayerAmountFixture live;
    auto& t = live.upkeep.treasury;
    t.SetGoldBalance(100 * gold);
    using namespace GameEffects::Effects;
    using Simulation::Test::CreateAmount;
    auto multiply = CreateAmount<AdjustMultiplyTreasury>(live, "-0.00390625");
    Check(!multiply->Apply(live.recipient, 1) && !multiply->SupportsRemove() &&
          !multiply->Remove(live.recipient, 1) && t.GetGoldBalance() == 99 * gold,
          "multiply floors the percent, mutates once and returns false");
    live.definition->arguments.clear();
    Check(multiply->Initialize(live.params) && !multiply->Apply(live.recipient, 1) &&
          t.GetGoldBalance() == 99 * gold, "missing amount resets multiplier");
    auto interest = CreateAmount<AdjustPlayerGoldInterestPercent>(live, "2.5", "Percent");
    live.definition->arguments.clear();
    Check(interest->Apply(live.recipient, 2) && t.GetGoldInterestPercent() == 640 &&
          t.GetGoldYield({}) == 633 && interest->Remove(live.recipient, 2) && !t.GetGoldInterestPercent(),
          "interest keeps fractions and removes the same percentage");
    auto dispersal = CreateAmount<AdjustGoldDispersal>(live, "1");
    Check(dispersal->Apply(live.recipient, 3) && dispersal->Remove(live.recipient, 3) &&
          !t.GetGoldDispersalForImprovmenet(0), "missing improvement skips both changes");
    auto row = std::make_unique<GameCore::Definition::Improvement>();
    row->SetImprovementType("IMPROVEMENT_BARBARIAN_CAMP");
    row->SetCollectionIndex(3);
    const_cast<GameCore::Definition::ImprovementCollection&>(GameCore::Definitions::GetImprovementDefinitions()).push_back(std::move(row));
    live.definition->arguments.emplace_back("Improvement", "IMPROVEMENT_BARBARIAN_CAMP");
    live.definition->arguments.front().value = "1.99609375";
    Check(dispersal->Initialize(live.params) && dispersal->Apply(live.recipient, 3) &&
          t.GetGoldDispersalForImprovmenet(3) == gold && dispersal->Remove(live.recipient, 3) &&
          !t.GetGoldDispersalForImprovmenet(3) && !live.gameplay.calls, "whole gold for one improvement");
    auto units = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustUnitMaintenanceDiscount>(live, "1.00390625");
    auto wmd = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustWMDMaintenanceModifier>(live, "33.02734375");
    auto upgrade = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent>(live, "-1.00390625");
    auto levy = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent>(live, "99.00390625");
    Check(units->Apply(live.recipient, 0) && t.GetMaintDiscountPerUnit() == 1 &&
          wmd->Apply(live.recipient, 0) && t.GetMaintDiscountPerWMDModifier() == 33 &&
          upgrade->Apply(live.recipient, 0) && t.GetUnitUpgradeDiscountPercent() == -2 &&
          levy->Apply(live.recipient, 0) && t.GetLeviedUnitUpgradeDiscountPercent() == 99,
          "whole upkeep and upgrade effects use separate counters");
    Check(units->Remove(live.recipient, 0) && wmd->Remove(live.recipient, 0) && upgrade->Remove(live.recipient, 0) && levy->Remove(live.recipient, 0) &&
          !t.GetMaintDiscountPerUnit() && !t.GetMaintDiscountPerWMDModifier() &&
          !t.GetUnitUpgradeDiscountPercent() && !t.GetLeviedUnitUpgradeDiscountPercent(),
          "removal negates the original whole amount");
}

} // namespace

int main() {
    CheckEffects();
}
