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
    GameEffects::Effects::AdjustMultiplyTreasury multiply;
    Check(multiply.Initialize(-1) && !multiply.Apply(t) && !multiply.SupportsRemove() &&
          !multiply.Remove(t) && t.GetGoldBalance() == 99 * gold,
          "multiply floors the percent, mutates once and returns false");
    Check(multiply.Initialize(std::nullopt) && !multiply.Apply(t) && t.GetGoldBalance() == 99 * gold,
          "missing amount resets multiplier");
    GameEffects::Effects::AdjustPlayerGoldInterestPercent interest;
    Check(interest.Initialize(640) && interest.Apply(t) && t.GetGoldInterestPercent() == 640 &&
          t.GetGoldYield({}) == 633 && interest.Remove(t) && !t.GetGoldInterestPercent(),
          "interest keeps fractions and removes the same percentage");
    GameEffects::Effects::AdjustGoldDispersal dispersal;
    Check(dispersal.Initialize(-1, gold) && dispersal.Apply(t) && dispersal.Remove(t) &&
          t.dispersal_gold_q8.empty(), "missing improvement skips both changes");
    Check(dispersal.Initialize(3, gold + 255) && dispersal.Apply(t) &&
          t.GetGoldDispersalForImprovmenet(3) == gold && dispersal.Remove(t) &&
          !t.GetGoldDispersalForImprovmenet(3), "dispersal adds whole gold to one improvement");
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

// XP2 test 0x2491670 AdjustMultiplyTreasury::AdjustMultiplyTreasury
// XP2 test 0x24961f0 AdjustPlayerGoldInterestPercent::AdjustPlayerGoldInterestPercent
// XP2 test 0x248d580 AdjustGoldDispersal::AdjustGoldDispersal
