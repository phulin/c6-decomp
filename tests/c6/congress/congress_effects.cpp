#include "c6/congress/congress_effects.hpp"

// XP2 test 0x23cc7e0 AddFavor::GetTypeName
// XP2 test 0x23cc7f0 AddFavor::GetTypeInfo
// XP2 test 0x2437270 AddFavor::~AddFavor
// XP2 test 0x24372a0 AddFavor::~AddFavor
// XP2 test 0x25e1900 AddFavor::AddFavor

// XP2 test 0x23d08f0 AdjustGovernmentSlotTypeGrantFavor::GetTypeName
// XP2 test 0x23d0900 AdjustGovernmentSlotTypeGrantFavor::GetTypeInfo
// XP2 test 0x2437970 AdjustGovernmentSlotTypeGrantFavor::~AdjustGovernmentSlotTypeGrantFavor
// XP2 test 0x25f35e0 AdjustGovernmentSlotTypeGrantFavor::AdjustGovernmentSlotTypeGrantFavor

// XP2 test 0x23d25a0 AdjustPlayerAllianceFavorMultiplier::GetTypeName
// XP2 test 0x23d25b0 AdjustPlayerAllianceFavorMultiplier::GetTypeInfo
// XP2 test 0x2437c20 AdjustPlayerAllianceFavorMultiplier::~AdjustPlayerAllianceFavorMultiplier
// XP2 test 0x25fa430 AdjustPlayerAllianceFavorMultiplier::AdjustPlayerAllianceFavorMultiplier

// XP2 test 0x23d2d00 AdjustPlayerBidCostModifier::GetTypeName
// XP2 test 0x23d2d10 AdjustPlayerBidCostModifier::GetTypeInfo
// XP2 test 0x2437d00 AdjustPlayerBidCostModifier::~AdjustPlayerBidCostModifier
// XP2 test 0x25fc9b0 AdjustPlayerBidCostModifier::AdjustPlayerBidCostModifier

// XP2 test 0x23d3010 AdjustPlayerBuildingFavor::GetTypeName
// XP2 test 0x23d3020 AdjustPlayerBuildingFavor::GetTypeInfo
// XP2 test 0x2437d40 AdjustPlayerBuildingFavor::~AdjustPlayerBuildingFavor
// XP2 test 0x25fd470 AdjustPlayerBuildingFavor::AdjustPlayerBuildingFavor

// XP2 test 0x23d32d0 AdjustPlayerDiplomaticVP::GetTypeName
// XP2 test 0x23d32e0 AdjustPlayerDiplomaticVP::GetTypeInfo
// XP2 test 0x2437d80 AdjustPlayerDiplomaticVP::~AdjustPlayerDiplomaticVP
// XP2 test 0x2437da0 AdjustPlayerDiplomaticVP::~AdjustPlayerDiplomaticVP
// XP2 test 0x25fdf90 AdjustPlayerDiplomaticVP::AdjustPlayerDiplomaticVP

// XP2 test 0x23d3410 AdjustPlayerEmergencyFavorModifier::GetTypeName
// XP2 test 0x23d3420 AdjustPlayerEmergencyFavorModifier::GetTypeInfo
// XP2 test 0x2437dc0 AdjustPlayerEmergencyFavorModifier::~AdjustPlayerEmergencyFavorModifier
// XP2 test 0x25fe550 AdjustPlayerEmergencyFavorModifier::AdjustPlayerEmergencyFavorModifier

// XP2 test 0x23d3710 AdjustPlayerExtraFavorPerTurn::GetTypeName
// XP2 test 0x23d3720 AdjustPlayerExtraFavorPerTurn::GetTypeInfo
// XP2 test 0x2437e00 AdjustPlayerExtraFavorPerTurn::~AdjustPlayerExtraFavorPerTurn
// XP2 test 0x25ff010 AdjustPlayerExtraFavorPerTurn::AdjustPlayerExtraFavorPerTurn

// XP2 test 0x23d3820 AdjustPlayerFavorRefundForSuccessfulResolution::GetTypeName
// XP2 test 0x23d3830 AdjustPlayerFavorRefundForSuccessfulResolution::GetTypeInfo
// XP2 test 0x2437e20 AdjustPlayerFavorRefundForSuccessfulResolution::~AdjustPlayerFavorRefundForSuccessfulResolution
// XP2 test 0x25ff570 AdjustPlayerFavorRefundForSuccessfulResolution::AdjustPlayerFavorRefundForSuccessfulResolution

// XP2 test 0x23d3fd0 AdjustPlayerPolicyFavor::GetTypeName
// XP2 test 0x23d3fe0 AdjustPlayerPolicyFavor::GetTypeInfo
// XP2 test 0x2437f00 AdjustPlayerPolicyFavor::~AdjustPlayerPolicyFavor
// XP2 test 0x2601b10 AdjustPlayerPolicyFavor::AdjustPlayerPolicyFavor

// XP2 test 0x23d4d90 AdjustPlayerSendInfluenceTokenFavorByBonusType::GetTypeName
// XP2 test 0x23d4da0 AdjustPlayerSendInfluenceTokenFavorByBonusType::GetTypeInfo
// XP2 test 0x2438000 AdjustPlayerSendInfluenceTokenFavorByBonusType::~AdjustPlayerSendInfluenceTokenFavorByBonusType
// XP2 test 0x26046c0 AdjustPlayerSendInfluenceTokenFavorByBonusType::AdjustPlayerSendInfluenceTokenFavorByBonusType

// XP2 test 0x23d4ee0 AdjustPlayerSendTradeRouteFavorByBonusType::GetTypeName
// XP2 test 0x23d4ef0 AdjustPlayerSendTradeRouteFavorByBonusType::GetTypeInfo
// XP2 test 0x2438020 AdjustPlayerSendTradeRouteFavorByBonusType::~AdjustPlayerSendTradeRouteFavorByBonusType
// XP2 test 0x2604c40 AdjustPlayerSendTradeRouteFavorByBonusType::AdjustPlayerSendTradeRouteFavorByBonusType

// XP2 test 0x23d5190 AdjustPlayerSuzerainFavorByBonusType::GetTypeName
// XP2 test 0x23d51a0 AdjustPlayerSuzerainFavorByBonusType::GetTypeInfo
// XP2 test 0x2438080 AdjustPlayerSuzerainFavorByBonusType::~AdjustPlayerSuzerainFavorByBonusType
// XP2 test 0x2605c40 AdjustPlayerSuzerainFavorByBonusType::AdjustPlayerSuzerainFavorByBonusType

// XP2 test 0x23d52e0 AdjustPlayerSuzerainFavorMultiplier::GetTypeName
// XP2 test 0x23d52f0 AdjustPlayerSuzerainFavorMultiplier::GetTypeInfo
// XP2 test 0x24380a0 AdjustPlayerSuzerainFavorMultiplier::~AdjustPlayerSuzerainFavorMultiplier
// XP2 test 0x26061a0 AdjustPlayerSuzerainFavorMultiplier::AdjustPlayerSuzerainFavorMultiplier

// XP2 test 0x23d5510 AdjustPlayerTourismFavor::GetTypeName
// XP2 test 0x23d5520 AdjustPlayerTourismFavor::GetTypeInfo
// XP2 test 0x24380e0 AdjustPlayerTourismFavor::~AdjustPlayerTourismFavor
// XP2 test 0x2606c60 AdjustPlayerTourismFavor::AdjustPlayerTourismFavor

// XP2 test 0x23d5650 AdjustPlayerTradeRouteByBonusTypeModifier::GetTypeName
// XP2 test 0x23d5660 AdjustPlayerTradeRouteByBonusTypeModifier::GetTypeInfo
// XP2 test 0x2438100 AdjustPlayerTradeRouteByBonusTypeModifier::~AdjustPlayerTradeRouteByBonusTypeModifier
// XP2 test 0x26071c0 AdjustPlayerTradeRouteByBonusTypeModifier::AdjustPlayerTradeRouteByBonusTypeModifier

// XP2 test 0x23dd6a0 PlayerSendOutGoldToEmergenciesOfType::GetTypeName
// XP2 test 0x23dd6b0 PlayerSendOutGoldToEmergenciesOfType::GetTypeInfo
// XP2 test 0x2438c40 PlayerSendOutGoldToEmergenciesOfType::~PlayerSendOutGoldToEmergenciesOfType
// XP2 test 0x26211b0 PlayerSendOutGoldToEmergenciesOfType::PlayerSendOutGoldToEmergenciesOfType

// XP2 test 0x243d760 TooltippedTrackedValue::~TooltippedTrackedValue
// XP2 test 0x25fdfd0 TooltippedTrackedValue::TooltippedTrackedValue
