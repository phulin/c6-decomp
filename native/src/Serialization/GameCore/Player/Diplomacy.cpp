#include "FAutoVariableAccess.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "Serialization/FieldStreams.inl"
#include "GameCore/Player/CasusBelliData.hpp"
#include "GameCore/Player/DiploVisibilityAddition.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

static const int CurrentVersion = 50;

// Linux XP2 RVA 0x2a9bca0
OStream& operator<<(OStream& stream, const GameCore::Player::DiploVisibilityAddition& value) {
    stream << CurrentVersion;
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

// Linux XP2 RVA 0x2a9be20
OStream& operator<<(OStream& stream, const GameCore::Player::PromiseData& value) {
    stream << CurrentVersion;
    stream << value.m_TurnMade;
    stream << value.m_bPromiseSkipped;
    stream << value.m_bPromiseBroken;
    stream << value.m_bPromiseBrokenNotificationSent;
    stream << value.m_bPromiseReportRepeatOffense;
    stream << value.m_TurnBroken;
    return stream;
}

// Linux XP2 RVA 0x2a9bf60
OStream& operator<<(OStream& stream, const GameCore::Player::CasusBelliData& value) {
    stream << CurrentVersion;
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

// Linux XP2 RVA 0x2a9c520
OStream& operator<<(OStream& stream, const GameCore::Player::Diplomacy& value) {
    stream << CurrentVersion;
    stream << value.m_bHadFriendlyMeeting;
    stream << value.m_bHasDelegation;
    stream << value.m_bHasEmbassy;
    stream << value.m_iOpenBordersFromCount;
    stream << value.m_iOpenBordersEndedTurn;
    stream << value.m_bCanEnforceBorders;
    stream << value.m_iDenounced;
    stream << value.m_iCitiesRazed;
    stream << value.m_iCitiesLiberated;
    stream << value.m_iTilesCultureBombed;
    stream << value.m_iNukesUsedAgainstYou;
    stream << value.m_bConvertedCity;
    stream << value.m_bOccupiesOriginalCity;
    stream << value.m_iOfferedDeal;
    stream << value.m_iWarWeariness;
    stream << value.m_iWarmongerModifier;
    stream << value.m_iEraPlayerMet;
    stream << value.m_aYieldPerDelegation;
    stream << value.m_aYieldPerEmbassy;
    stream << value.m_iEnemyWarWearinessMultiplier;
    stream << value.m_iDomesticWarWearinessMultiplier;
    stream << value.m_iOverallWarWearinessMultiplier;
    stream << value.m_iJointWarExperienceRange;
    stream << value.m_iJointWarPlunderMultiplier;
    stream << value.m_iAlliedWarWarmongerDiscount;
    stream << value.m_iMaxWarmongerPercent;
    stream << value.m_iAlliancePointsForModifier;
    stream << value.m_iAlliancePointsForTradeModifier;
    stream << value.m_iAlliancePointsForCommonEnemyModifier;
    stream << value.m_xWarmongerScalingMultiplier;
    stream << value.m_bNoOccupationPenalties;
    stream << value.m_blackboard;
    stream << value.m_aWarWearinessAllocations;
    stream << value.m_aCasusBelliAvailable;
    stream << value.m_aDiplomaticYieldModifiers;
    stream << value.m_aDiplomaticMovementModifiers;
    stream << value.m_aDiplomaticCombatModifiers;
    stream << value.m_aDiploActionOverrides;
    stream << value.m_aBannedDiploActionsSpecificCivilizations;
    stream << value.m_iTurnLastWarInitiated;
    stream << value.m_iTurnLastWarReceived;
    stream << value.m_iTurnLastCityLiberated;
    stream << value.m_iTurnLastSurpriseWarInitiated;
    stream << value.m_iTurnLastLiberationWarInitiated;
    stream << value.m_iTurnLastProtectorateWarInitiated;
    stream << value.m_iTurnLastTerritorialWarInitiated;
    stream << value.m_iTurnLastCityCaptured;
    stream << value.m_iNumWarsDeclared;
    stream << value.m_iNumSurpriseWarsDeclared;
    stream << value.m_bAllAlliancesProvideSharedVis;
    stream << value.m_iGrievanceGenerationModifier;
    stream << value.m_iGrievanceDecayModifier;
    stream << value.m_bGrievanceDecayDisabled;
    stream << value.m_AllianceScienceMultiplier;
    stream << value.m_AllianceTourismMultiplier;
    stream << value.m_AllianceCultureMultiplier;
    stream << value.m_AllianceFaithPerCitizen;
    stream << value.m_AllianceReligiousPressureMultiplier;
    stream << value.m_AllianceEnvoysMultiplier;
    stream << value.m_AllianceResearchTurns;
    stream << value.m_iFavorPerDelegation;
    stream << value.m_iFavorPerEmbassy;
    stream << value.m_diplomaticVisibility;
    stream << value.m_visibilitySource;
    stream << value.m_aDynamicBonuses;
    stream << value.m_GossipReportMap;
    stream << value.m_heldMessages;
    stream << value.m_PromisesMadeMap;
    stream << value.m_IncursionsMadeMap;
    stream << value.m_LastPromisesMadeMap;
    WriteIndexHashArray(stream, &value.m_abUnitsBlockedEntry.get().front(),
                        GameCore::Definitions::GetUnitDefinitions());
    stream << value.m_iAlliancePointsPerPlayer;
    WriteIndexHashArray(stream, &value.m_aiBannedDiploActions.get().front(),
                        GameCore::Definitions::GetDiplomaticActionDefinitions());
    return stream;
}

} // namespace Serialization
