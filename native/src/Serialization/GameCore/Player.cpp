#include "GameCore/Player/AdditionalPillaging.hpp"
#include "GameCore/Player/BannedDiploActionsSpecificCivilizations.hpp"
#include "GameCore/Player/BasePromotion.hpp"
#include "GameCore/Player/BeliefYield.hpp"
#include "GameCore/Player/BuildingFavor.hpp"
#include "GameCore/Player/CasusBelliData.hpp"
#include "GameCore/Player/ChopFeatureBehavior.hpp"
#include "GameCore/Player/CityResource.hpp"
#include "GameCore/Player/CityWarWeariness.hpp"
#include "GameCore/Player/CityWithSources.hpp"
#include "GameCore/Player/CounterSpyYieldAward.hpp"
#include "GameCore/Player/CultureBombTrigger.hpp"
#include "GameCore/Player/DiploActionPrereqOverride.hpp"
#include "GameCore/Player/DiploVisibilityAddition.hpp"
#include "GameCore/Player/DiplomaticCombatModifier.hpp"
#include "GameCore/Player/DiplomaticMovementModifier.hpp"
#include "GameCore/Player/DiplomaticYieldModifier.hpp"
#include "GameCore/Player/DistrictAndBuildingsCreateUnitWithAbilityByClass.hpp"
#include "GameCore/Player/DistrictCreateUnit.hpp"
#include "GameCore/Player/DistrictCreateYield.hpp"
#include "GameCore/Player/DistrictUnlockCivic.hpp"
#include "GameCore/Player/DistrictUnlockTech.hpp"
#include "GameCore/Player/FeatureUnlock.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "GameCore/Player/GreatPersonEarnedBoost.hpp"
#include "GameCore/Player/GreatWorkObjectTourismModifier.hpp"
#include "GameCore/Player/HeroClaimData.hpp"
#include "GameCore/Player/HeroDiscoveryWeightData.hpp"
#include "GameCore/Player/IncursionData.hpp"
#include "GameCore/Player/MessageData.hpp"
#include "GameCore/Player/OldPromiseData_Do_Not_Use.hpp"
#include "GameCore/Player/PolicyFavor.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "GameCore/Player/ProposedPromotion.hpp"
#include "GameCore/Player/RandomPromotionSelection.hpp"
#include "GameCore/Player/ReligionBuildingYieldModifier.hpp"
#include "GameCore/Player/ResolutionEffectRefund.hpp"
#include "GameCore/Player/TargetCitySpyYieldPercent.hpp"
#include "GameCore/Player/TourismIntoFavor.hpp"
#include "GameCore/Player/TouristCount.hpp"
#include "GameCore/Player/TreeManagement.hpp"
#include "GameCore/Player/YieldChangePerEarnedGreatPersonClassOnResourceType.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

// Linux XP2 RVA 0x269b4c0
OStream& operator<<(OStream& stream, const GameCore::Player::HeroDiscoveryWeightData& value) {
    const int version = 6;
    stream << version;
    stream << value.m_eHeroClass;
    stream << value.m_iWeight;
    return stream;
}

// Linux XP2 RVA 0x269b500
IStream& operator>>(IStream& stream, GameCore::Player::HeroDiscoveryWeightData& value) {
    int version;
    stream >> version;
    stream >> value.m_eHeroClass;
    stream >> value.m_iWeight;
    return stream;
}

// Linux XP2 RVA 0x269b540
OStream& operator<<(OStream& stream, const GameCore::Player::HeroClaimData& value) {
    const int version = 6;
    stream << version;
    stream << value.m_eHeroClass;
    stream << value.m_eClaimEra;
    stream << value.m_iClaimTurn;
    stream << value.m_eLastAppearanceEra;
    return stream;
}

// Linux XP2 RVA 0x2a653e0
OStream& operator<<(OStream& stream, const GameCore::Player::ResolutionEffectRefund& value) {
    const int version = 12;
    stream << version;
    stream << value.eResolution;
    stream << value.iWhichEffect;
    stream << value.iRefundPercent;
    return stream;
}

// Linux XP2 RVA 0x2a65430
IStream& operator>>(IStream& stream, GameCore::Player::ResolutionEffectRefund& value) {
    int version;
    stream >> version;
    stream >> value.eResolution;
    stream >> value.iWhichEffect;
    stream >> value.iRefundPercent;
    return stream;
}

// Linux XP2 RVA 0x2a6dd30
OStream& operator<<(OStream& stream, const GameCore::Player::GovernmentSlot& value) {
    stream << value.m_ePolicyType;
    stream << value.m_eSlotType;
    return stream;
}

// Linux XP2 RVA 0x2a6dd60
IStream& operator>>(IStream& stream, GameCore::Player::GovernmentSlot& value) {
    stream >> value.m_ePolicyType;
    stream >> value.m_eSlotType;
    return stream;
}

// Linux XP2 RVA 0x2a6dd90
OStream& operator<<(OStream& stream, const GameCore::Player::GovernmentSlotReplacement& value) {
    const int version = 45;
    stream << version;
    stream << value.m_eReplacedSlotType;
    stream << value.m_eAddedSlotType;
    stream << value.m_bReplacesAll;
    return stream;
}

// Linux XP2 RVA 0x2a6de50
OStream& operator<<(OStream& stream, const GameCore::Player::GovernmentTypeSlotModifier& value) {
    const int version = 45;
    stream << version;
    stream << value.m_eGovernmentType;
    stream << value.m_eSlotType;
    stream << value.m_iDelta;
    return stream;
}

// Linux XP2 RVA 0x2a6dea0
IStream& operator>>(IStream& stream, GameCore::Player::GovernmentTypeSlotModifier& value) {
    int version;
    stream >> version;
    stream >> value.m_eGovernmentType;
    stream >> value.m_eSlotType;
    stream >> value.m_iDelta;
    return stream;
}

// Linux XP2 RVA 0x2a6def0
OStream& operator<<(OStream& stream, const GameCore::Player::TouristCount& value) {
    stream << value.m_ePlayerTouristsFrom;
    stream << value.m_iTouristCount;
    return stream;
}

// Linux XP2 RVA 0x2a6df20
IStream& operator>>(IStream& stream, GameCore::Player::TouristCount& value) {
    stream >> value.m_ePlayerTouristsFrom;
    stream >> value.m_iTouristCount;
    return stream;
}

// Linux XP2 RVA 0x2a6dfd0
OStream& operator<<(OStream& stream, const GameCore::Player::CultureBombTrigger& value) {
    const int version = 45;
    stream << version;
    stream << value.m_eBuilding;
    stream << value.m_eDistrict;
    stream << value.m_eImprovement;
    stream << value.m_bCapturesOwnedTerritory;
    return stream;
}

// Linux XP2 RVA 0x2a6e090
OStream& operator<<(OStream& stream, const GameCore::Player::FeatureUnlock& value) {
    const int version = 45;
    stream << version;
    stream << value.m_eFeature;
    stream << value.m_eCivic;
    return stream;
}

// Linux XP2 RVA 0x2a6e0d0
IStream& operator>>(IStream& stream, GameCore::Player::FeatureUnlock& value) {
    int version;
    stream >> version;
    stream >> value.m_eFeature;
    stream >> value.m_eCivic;
    return stream;
}

// Linux XP2 RVA 0x2a6e110
OStream& operator<<(OStream& stream, const GameCore::Player::TourismIntoFavor& value) {
    const int version = 45;
    stream << version;
    stream << value.m_iTourism;
    stream << value.m_iFavor;
    return stream;
}

// Linux XP2 RVA 0x2a6e150
IStream& operator>>(IStream& stream, GameCore::Player::TourismIntoFavor& value) {
    int version;
    stream >> version;
    stream >> value.m_iTourism;
    stream >> value.m_iFavor;
    return stream;
}

// Linux XP2 RVA 0x2a6e190
OStream& operator<<(OStream& stream, const GameCore::Player::GreatWorkObjectTourismModifier& value) {
    const int version = 45;
    stream << version;
    stream << value.m_eGreatWorkObjectType;
    stream << value.m_iTourismMod;
    stream << value.m_bNoTourism;
    return stream;
}

// Linux XP2 RVA 0x2a6e1e0
IStream& operator>>(IStream& stream, GameCore::Player::GreatWorkObjectTourismModifier& value) {
    int version;
    stream >> version;
    stream >> value.m_eGreatWorkObjectType;
    stream >> value.m_iTourismMod;
    stream >> value.m_bNoTourism;
    return stream;
}

// Linux XP2 RVA 0x2a6e230
OStream& operator<<(OStream& stream, const GameCore::Player::PolicyFavor& value) {
    const int version = 45;
    stream << version;
    stream << value.m_ePolicy;
    stream << value.m_iFavorPerTurn;
    return stream;
}

// Linux XP2 RVA 0x2a6e270
IStream& operator>>(IStream& stream, GameCore::Player::PolicyFavor& value) {
    int version;
    stream >> version;
    stream >> value.m_ePolicy;
    stream >> value.m_iFavorPerTurn;
    return stream;
}

// Linux XP2 RVA 0x2a6e2b0
OStream& operator<<(OStream& stream, const GameCore::Player::BuildingFavor& value) {
    const int version = 45;
    stream << version;
    stream << value.m_eBuilding;
    stream << value.m_iFavorPerTurn;
    return stream;
}

// Linux XP2 RVA 0x2a6e2f0
IStream& operator>>(IStream& stream, GameCore::Player::BuildingFavor& value) {
    int version;
    stream >> version;
    stream >> value.m_eBuilding;
    stream >> value.m_iFavorPerTurn;
    return stream;
}

// Linux XP2 RVA 0x2a9bca0
OStream& operator<<(OStream& stream, const GameCore::Player::DiploVisibilityAddition& value) {
    const int version = 50;
    stream << version;
    stream << value.m_iAmount;
    stream << value.m_eSource;
    stream << value.m_eSourceType;
    return stream;
}

// Linux XP2 RVA 0x2a9bcf0
IStream& operator>>(IStream& stream, GameCore::Player::DiploVisibilityAddition& value) {
    int version;
    stream >> version;
    stream >> value.m_iAmount;
    stream >> value.m_eSource;
    stream >> value.m_eSourceType;
    return stream;
}

// Linux XP2 RVA 0x2a9bd40
OStream& operator<<(OStream& stream, const GameCore::Player::CityWarWeariness& value) {
    stream << value.m_cityID;
    stream << value.m_iAmenitiesLost;
    return stream;
}

// Linux XP2 RVA 0x2a9bd70
IStream& operator>>(IStream& stream, GameCore::Player::CityWarWeariness& value) {
    stream >> value.m_cityID;
    stream >> value.m_iAmenitiesLost;
    return stream;
}

// Linux XP2 RVA 0x2a9bda0
OStream& operator<<(OStream& stream, const GameCore::Player::OldPromiseData_Do_Not_Use& value) {
    stream << value.m_TurnMade;
    stream << value.m_bPromiseSkipped;
    stream << value.m_bPromiseBroken;
    return stream;
}

// Linux XP2 RVA 0x2a9bde0
IStream& operator>>(IStream& stream, GameCore::Player::OldPromiseData_Do_Not_Use& value) {
    stream >> value.m_TurnMade;
    stream >> value.m_bPromiseSkipped;
    stream >> value.m_bPromiseBroken;
    return stream;
}

// Linux XP2 RVA 0x2a9be20
OStream& operator<<(OStream& stream, const GameCore::Player::PromiseData& value) {
    const int version = 50;
    stream << version;
    stream << value.m_TurnMade;
    stream << value.m_bPromiseSkipped;
    stream << value.m_bPromiseBroken;
    stream << value.m_bPromiseBrokenNotificationSent;
    stream << value.m_bPromiseReportRepeatOffense;
    stream << value.m_TurnBroken;
    return stream;
}

// Linux XP2 RVA 0x2a9bf40
OStream& operator<<(OStream& stream, const GameCore::Player::IncursionData& value) {
    stream << value.m_TurnMade;
    return stream;
}

// Linux XP2 RVA 0x2a9bf50
IStream& operator>>(IStream& stream, GameCore::Player::IncursionData& value) {
    stream >> value.m_TurnMade;
    return stream;
}

// Linux XP2 RVA 0x2a9bf60
OStream& operator<<(OStream& stream, const GameCore::Player::CasusBelliData& value) {
    const int version = 50;
    stream << version;
    stream << value.m_bColonialWar;
    stream << value.m_bHolyWar;
    stream << value.m_bLiberationWar;
    stream << value.m_bProtectorateWar;
    stream << value.m_bReconquestWar;
    stream << value.m_bTerritorialWar;
    stream << value.m_bGoldenAgeWar;
    stream << value.m_bRetributionWar;
    stream << value.m_bIdeologicalWar;
    return stream;
}

// Linux XP2 RVA 0x2a9c0e0
OStream& operator<<(OStream& stream, const GameCore::Player::MessageData& value) {
    const int version = 1;
    stream << version;
    stream << value.m_isKudo;
    stream << value.m_isHiddenAgenda;
    stream << value.m_recipient;
    stream << value.m_messageHash;
    return stream;
}

// Linux XP2 RVA 0x2a9c140
IStream& operator>>(IStream& stream, GameCore::Player::MessageData& value) {
    int version;
    stream >> version;
    stream >> value.m_isKudo;
    stream >> value.m_isHiddenAgenda;
    stream >> value.m_recipient;
    stream >> value.m_messageHash;
    return stream;
}

// Linux XP2 RVA 0x2a9c1a0
OStream& operator<<(OStream& stream, const GameCore::Player::DiplomaticYieldModifier& value) {
    const int version = 2;
    stream << version;
    stream << value.m_eSource;
    stream << value.m_iTurnsActive;
    stream << value.m_eYieldType;
    stream << value.m_iYieldModifier;
    stream << value.m_bStackWithOtherDiploYieldModifiers;
    return stream;
}

// Linux XP2 RVA 0x2a9c290
OStream& operator<<(OStream& stream, const GameCore::Player::DiplomaticMovementModifier& value) {
    const int version = 1;
    stream << version;
    stream << value.m_eSource;
    stream << value.m_iTurnsActive;
    stream << value.m_iExtraMoves;
    return stream;
}

// Linux XP2 RVA 0x2a9c2e0
IStream& operator>>(IStream& stream, GameCore::Player::DiplomaticMovementModifier& value) {
    int version;
    stream >> version;
    stream >> value.m_eSource;
    stream >> value.m_iTurnsActive;
    stream >> value.m_iExtraMoves;
    return stream;
}

// Linux XP2 RVA 0x2a9c330
OStream& operator<<(OStream& stream, const GameCore::Player::DiplomaticCombatModifier& value) {
    const int version = 1;
    stream << version;
    stream << value.m_eSource;
    stream << value.m_iTurnsActive;
    stream << value.m_iCombatBonus;
    stream << value.m_bReligiousOnly;
    return stream;
}

// Linux XP2 RVA 0x2a9c390
IStream& operator>>(IStream& stream, GameCore::Player::DiplomaticCombatModifier& value) {
    int version;
    stream >> version;
    stream >> value.m_eSource;
    stream >> value.m_iTurnsActive;
    stream >> value.m_iCombatBonus;
    stream >> value.m_bReligiousOnly;
    return stream;
}

// Linux XP2 RVA 0x2a9c3f0
OStream& operator<<(OStream& stream, const GameCore::Player::DiploActionPrereqOverride& value) {
    const int version = 1;
    stream << version;
    stream << value.m_eDiploAction;
    stream << value.m_eCivicType;
    stream << value.m_eTechType;
    return stream;
}

// Linux XP2 RVA 0x2a9c440
IStream& operator>>(IStream& stream, GameCore::Player::DiploActionPrereqOverride& value) {
    int version;
    stream >> version;
    stream >> value.m_eDiploAction;
    stream >> value.m_eCivicType;
    stream >> value.m_eTechType;
    return stream;
}

// Linux XP2 RVA 0x2a9c490
OStream& operator<<(OStream& stream, const GameCore::Player::BannedDiploActionsSpecificCivilizations& value) {
    const int version = 1;
    stream << version;
    stream << value.m_eDiploAction;
    stream << value.m_eCivilization;
    return stream;
}

// Linux XP2 RVA 0x2a9c4e0
IStream& operator>>(IStream& stream, GameCore::Player::BannedDiploActionsSpecificCivilizations& value) {
    int version;
    stream >> version;
    stream >> value.m_eDiploAction;
    stream >> value.m_eCivilization;
    return stream;
}

// Linux XP2 RVA 0x2adfc90
OStream& operator<<(OStream& stream, const GameCore::Player::DistrictCreateYield& value) {
    const int version = 1;
    stream << version;
    stream << value.m_eDistrict;
    stream << value.m_eYield;
    stream << value.m_iAmount;
    stream << value.m_bYieldBasedOnAppeal;
    stream << value.m_bMustReplaceImprovement;
    stream << value.m_eImprovement;
    return stream;
}

// Linux XP2 RVA 0x2adfd00
IStream& operator>>(IStream& stream, GameCore::Player::DistrictCreateYield& value) {
    int version;
    stream >> version;
    stream >> value.m_eDistrict;
    stream >> value.m_eYield;
    stream >> value.m_iAmount;
    stream >> value.m_bYieldBasedOnAppeal;
    stream >> value.m_bMustReplaceImprovement;
    stream >> value.m_eImprovement;
    return stream;
}

// Linux XP2 RVA 0x2adfd70
OStream& operator<<(OStream& stream, const GameCore::Player::DistrictCreateUnit& value) {
    const int version = 1;
    stream << version;
    stream << value.m_eDistrict;
    stream << value.m_eUnitTypeHash;
    return stream;
}

// Linux XP2 RVA 0x2adfdb0
IStream& operator>>(IStream& stream, GameCore::Player::DistrictCreateUnit& value) {
    int version;
    stream >> version;
    stream >> value.m_eDistrict;
    stream >> value.m_eUnitTypeHash;
    return stream;
}

// Linux XP2 RVA 0x2adfdf0
OStream& operator<<(OStream& stream, const GameCore::Player::DistrictAndBuildingsCreateUnitWithAbilityByClass& value) {
    const int version = 1;
    stream << version;
    stream << value.m_eAbility;
    stream << value.m_eDistrict;
    stream << value.m_ePromotionClass;
    return stream;
}

// Linux XP2 RVA 0x2adfe40
IStream& operator>>(IStream& stream, GameCore::Player::DistrictAndBuildingsCreateUnitWithAbilityByClass& value) {
    int version;
    stream >> version;
    stream >> value.m_eAbility;
    stream >> value.m_eDistrict;
    stream >> value.m_ePromotionClass;
    return stream;
}

// Linux XP2 RVA 0x2adfe90
OStream& operator<<(OStream& stream, const GameCore::Player::DistrictUnlockTech& value) {
    const int version = 1;
    stream << version;
    stream << value.m_eDistrict;
    stream << value.m_eTechnology;
    return stream;
}

// Linux XP2 RVA 0x2adfed0
IStream& operator>>(IStream& stream, GameCore::Player::DistrictUnlockTech& value) {
    int version;
    stream >> version;
    stream >> value.m_eDistrict;
    stream >> value.m_eTechnology;
    return stream;
}

// Linux XP2 RVA 0x2adff10
OStream& operator<<(OStream& stream, const GameCore::Player::DistrictUnlockCivic& value) {
    const int version = 1;
    stream << version;
    stream << value.m_eDistrict;
    stream << value.m_eCivic;
    return stream;
}

// Linux XP2 RVA 0x2adff50
IStream& operator>>(IStream& stream, GameCore::Player::DistrictUnlockCivic& value) {
    int version;
    stream >> version;
    stream >> value.m_eDistrict;
    stream >> value.m_eCivic;
    return stream;
}

// Linux XP2 RVA 0x2af0150
OStream& operator<<(OStream& stream, const GameCore::Player::CityWithSources& value) {
    const int version = 17;
    stream << version;
    stream << value.m_ePlayer;
    stream << value.m_uiID;
    stream << value.m_iExpireTurn;
    return stream;
}

// Linux XP2 RVA 0x2af01a0
IStream& operator>>(IStream& stream, GameCore::Player::CityWithSources& value) {
    int version;
    stream >> version;
    stream >> value.m_ePlayer;
    stream >> value.m_uiID;
    stream >> value.m_iExpireTurn;
    return stream;
}

// Linux XP2 RVA 0x2af03a0
OStream& operator<<(OStream& stream, const GameCore::Player::CounterSpyYieldAward& value) {
    const int version = 17;
    stream << version;
    stream << value.m_eYieldType;
    stream << value.m_iAmount;
    stream << value.m_iPerXLevel;
    return stream;
}

// Linux XP2 RVA 0x2af03f0
IStream& operator>>(IStream& stream, GameCore::Player::CounterSpyYieldAward& value) {
    int version;
    stream >> version;
    stream >> value.m_eYieldType;
    stream >> value.m_iAmount;
    stream >> value.m_iPerXLevel;
    return stream;
}

// Linux XP2 RVA 0x2af0440
OStream& operator<<(OStream& stream, const GameCore::Player::TargetCitySpyYieldPercent& value) {
    const int version = 17;
    stream << version;
    stream << value.m_eYieldType;
    stream << value.m_iPercent;
    return stream;
}

// Linux XP2 RVA 0x2af0480
IStream& operator>>(IStream& stream, GameCore::Player::TargetCitySpyYieldPercent& value) {
    int version;
    stream >> version;
    stream >> value.m_eYieldType;
    stream >> value.m_iPercent;
    return stream;
}

// Linux XP2 RVA 0x2b10b30
OStream& operator<<(OStream& stream, const GameCore::Player::YieldChangePerEarnedGreatPersonClassOnResourceType& value) {
    const int version = 13;
    stream << version;
    stream << value.m_eYield;
    stream << value.m_eGreatPersonClass;
    stream << value.m_eResource;
    stream << value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2b10b90
IStream& operator>>(IStream& stream, GameCore::Player::YieldChangePerEarnedGreatPersonClassOnResourceType& value) {
    int version;
    stream >> version;
    stream >> value.m_eYield;
    stream >> value.m_eGreatPersonClass;
    stream >> value.m_eResource;
    stream >> value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2b10bf0
OStream& operator<<(OStream& stream, const GameCore::Player::GreatPersonEarnedBoost& value) {
    const int version = 13;
    stream << version;
    stream << value.m_eGreatPersonClass;
    stream << value.m_bTechBoost;
    stream << value.m_bOtherPlayers;
    return stream;
}

// Linux XP2 RVA 0x2b4ed10
IStream& operator>>(IStream& stream, GameCore::Player::ChopFeatureBehavior& value) {
    stream >> value.m_eFeatureType;
    stream >> value.m_bBan;
    stream >> value.m_eYield;
    stream >> value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2b4ed60
OStream& operator<<(OStream& stream, const GameCore::Player::AdditionalPillaging& value) {
    stream << value.m_ePlunderType;
    stream << value.m_eImprovementType;
    stream << value.m_eDistrictType;
    stream << value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2b4edb0
IStream& operator>>(IStream& stream, GameCore::Player::AdditionalPillaging& value) {
    stream >> value.m_ePlunderType;
    stream >> value.m_eImprovementType;
    stream >> value.m_eDistrictType;
    stream >> value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2b5d020
OStream& operator<<(OStream& stream, const GameCore::Player::BeliefYield& value) {
    const int version = 20;
    stream << version;
    stream << value.m_eBeliefYield;
    stream << value.m_eYield;
    stream << value.m_iAmount;
    stream << value.m_iPerXItems;
    stream << value.m_eDistrict;
    return stream;
}

// Linux XP2 RVA 0x2b5d100
OStream& operator<<(OStream& stream, const GameCore::Player::ReligionBuildingYieldModifier& value) {
    const int version = 20;
    stream << version;
    stream << value.m_eYield;
    stream << value.m_iMultiplier;
    stream << value.m_bFounderOnly;
    return stream;
}

// Linux XP2 RVA 0x2b5d150
IStream& operator>>(IStream& stream, GameCore::Player::ReligionBuildingYieldModifier& value) {
    int version;
    stream >> version;
    stream >> value.m_eYield;
    stream >> value.m_iMultiplier;
    stream >> value.m_bFounderOnly;
    return stream;
}

// Linux XP2 RVA 0x2b6bca0
OStream& operator<<(OStream& stream, const GameCore::Player::CityResource& value) {
    stream << value.m_cityID;
    stream << value.m_eResource;
    return stream;
}

// Linux XP2 RVA 0x2b6bcd0
IStream& operator>>(IStream& stream, GameCore::Player::CityResource& value) {
    stream >> value.m_cityID;
    stream >> value.m_eResource;
    return stream;
}

// Linux XP2 RVA 0x2ba09c0
IStream& operator>>(IStream& stream, GameCore::Player::TreeManagement& value) {
    int version;
    stream >> version;
    stream >> value.m_currentDepth;
    return stream;
}

// Linux XP2 RVA 0x2ba18e0
OStream& operator<<(OStream& stream, const GameCore::Player::RandomPromotionSelection& value) {
    const int version = 22;
    stream << version;
    stream << value.m_ePromotion;
    stream << value.m_iTimesSelected;
    return stream;
}

// Linux XP2 RVA 0x2ba1920
IStream& operator>>(IStream& stream, GameCore::Player::RandomPromotionSelection& value) {
    int version;
    stream >> version;
    stream >> value.m_ePromotion;
    stream >> value.m_iTimesSelected;
    return stream;
}

// Linux XP2 RVA 0x2ba1960
OStream& operator<<(OStream& stream, const GameCore::Player::ProposedPromotion& value) {
    const int version = 22;
    stream << version;
    stream << value.m_ePromotion;
    stream << value.m_iUnitID;
    return stream;
}

// Linux XP2 RVA 0x2ba19a0
IStream& operator>>(IStream& stream, GameCore::Player::ProposedPromotion& value) {
    int version;
    stream >> version;
    stream >> value.m_ePromotion;
    stream >> value.m_iUnitID;
    return stream;
}

// Linux XP2 RVA 0x2ba19e0
OStream& operator<<(OStream& stream, const GameCore::Player::BasePromotion& value) {
    const int version = 22;
    stream << version;
    stream << value.m_eUnit;
    stream << value.m_ePromotion;
    stream << value.m_iCount;
    return stream;
}

// Linux XP2 RVA 0x2ba1a30
IStream& operator>>(IStream& stream, GameCore::Player::BasePromotion& value) {
    int version;
    stream >> version;
    stream >> value.m_eUnit;
    stream >> value.m_ePromotion;
    stream >> value.m_iCount;
    return stream;
}

} // namespace Serialization
