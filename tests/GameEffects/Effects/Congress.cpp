#include "GameEffects/Effects/Congress.hpp"

#include <stdexcept>

namespace {

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void test_emergency_favor() {
    GameCore::Player::Congress p;
    p.ChangeEmergencyMemberFavorModifier(10);
    p.ChangeEmergencyTargetFavorModifier(-20);
    GameEffects::Effects::AdjustPlayerEmergencyFavorModifier modifier;
    check(modifier.Initialize() && modifier.Apply(p) && modifier.Remove(p) &&
          p.GetEmergencyMemberFavorModifier() == 10 && p.GetEmergencyTargetFavorModifier() == -20,
          "both flags default off");
    check(modifier.Initialize(true, true, 15 * 256 + 255) && modifier.SupportsRemove() && modifier.Apply(p) &&
          p.GetEmergencyMemberFavorModifier() == 25 && p.GetEmergencyTargetFavorModifier() == -5,
          "member and target independently enabled");
    bool emergency = false;
    GameEffects::Effects::AddFavor grant;
    check(grant.Initialize(10 * 256 + 1, [&] { return emergency; }) && grant.Apply(p) && p.favor == 10,
          "ordinary grant ignores member modifier");
    emergency = true;
    check(grant.Apply(p) && p.favor == 22 && modifier.Remove(p) &&
          p.GetEmergencyMemberFavorModifier() == 40 && p.GetEmergencyTargetFavorModifier() == 10 &&
          grant.Apply(p) && p.favor == 36, "same-sign removal and live member percentage");
    check(modifier.Initialize(false, true, -1) && modifier.Apply(p) && modifier.Remove(p) &&
          p.GetEmergencyMemberFavorModifier() == 40 && p.GetEmergencyTargetFavorModifier() == 8,
          "target-only removal repeats negative amount");
    check(!grant.SupportsRemove() && !grant.Remove(p) && p.favor == 36 && p.favor_earned == 36,
          "one-shot grant cannot be reversed");
}

} // namespace

int main() {
    test_emergency_favor();
}

// XP2 test 0x25e1900 AddFavor::AddFavor

// XP2 test 0x25f35e0 AdjustGovernmentSlotTypeGrantFavor::AdjustGovernmentSlotTypeGrantFavor

// XP2 test 0x25fa430 AdjustPlayerAllianceFavorMultiplier::AdjustPlayerAllianceFavorMultiplier

// XP2 test 0x25fc9b0 AdjustPlayerBidCostModifier::AdjustPlayerBidCostModifier

// XP2 test 0x25fd470 AdjustPlayerBuildingFavor::AdjustPlayerBuildingFavor

// XP2 test 0x25fdf90 AdjustPlayerDiplomaticVP::AdjustPlayerDiplomaticVP

// XP2 test 0x25fe550 AdjustPlayerEmergencyFavorModifier::AdjustPlayerEmergencyFavorModifier

// XP2 test 0x25ff010 AdjustPlayerExtraFavorPerTurn::AdjustPlayerExtraFavorPerTurn

// XP2 test 0x25ff570 AdjustPlayerFavorRefundForSuccessfulResolution::AdjustPlayerFavorRefundForSuccessfulResolution

// XP2 test 0x2601b10 AdjustPlayerPolicyFavor::AdjustPlayerPolicyFavor

// XP2 test 0x26046c0 AdjustPlayerSendInfluenceTokenFavorByBonusType::AdjustPlayerSendInfluenceTokenFavorByBonusType

// XP2 test 0x2604c40 AdjustPlayerSendTradeRouteFavorByBonusType::AdjustPlayerSendTradeRouteFavorByBonusType

// XP2 test 0x2605c40 AdjustPlayerSuzerainFavorByBonusType::AdjustPlayerSuzerainFavorByBonusType

// XP2 test 0x26061a0 AdjustPlayerSuzerainFavorMultiplier::AdjustPlayerSuzerainFavorMultiplier

// XP2 test 0x2606c60 AdjustPlayerTourismFavor::AdjustPlayerTourismFavor

// XP2 test 0x26071c0 AdjustPlayerTradeRouteByBonusTypeModifier::AdjustPlayerTradeRouteByBonusTypeModifier

// XP2 test 0x26211b0 PlayerSendOutGoldToEmergenciesOfType::PlayerSendOutGoldToEmergenciesOfType

// XP2 test 0x25fdfd0 TooltippedTrackedValue::TooltippedTrackedValue
