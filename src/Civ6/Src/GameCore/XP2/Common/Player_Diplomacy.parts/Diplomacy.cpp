#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/GameCore_IndexTypes_Serializer.parts/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "au/Serialization/GameCore/Player/Diplomacy.cpp.h"

namespace Serialization {
template<class Key, class Value>
IStream& operator>>(IStream& stream,
                     eastl::map<Key, Value, eastl::less<Key>, eastl::allocator>& value);
}

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"

namespace Serialization {

static const int CurrentVersion_Player_Diplomacy = 50;

// Linux XP2 RVA 0x2a9bca0
OStream& operator<<(OStream& stream, const GameCore::Player::DiploVisibilityAddition& value) {
    stream << CurrentVersion_Player_Diplomacy;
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
    stream << CurrentVersion_Player_Diplomacy;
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
    stream << CurrentVersion_Player_Diplomacy;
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
    stream << CurrentVersion_Player_Diplomacy;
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

// Linux XP2 RVA 0x2a9c9b0
IStream& operator>>(IStream& stream, GameCore::Player::Diplomacy& value) {
    GameCore::Player::PlayerDiploInitParameters initParams;
    initParams.m_bSerialization = true;
    value.Reset(initParams);

    int iVersion;
    stream >> iVersion;

    stream >> value.m_bHadFriendlyMeeting;
    stream >> value.m_bHasDelegation;
    stream >> value.m_bHasEmbassy;

    if (iVersion <= 33) {
        GameCore::Player::Diplomacy::DiplomacyBoolArray bOpenBorders;
        stream >> bOpenBorders;
        int i = 0;
        for (bool bBordersWith : bOpenBorders) {
            value.m_iOpenBordersFromCount.edit()[i] = bBordersWith;
            ++i;
        }
    } else {
        stream >> value.m_iOpenBordersFromCount;
    }

    ReadVersioned(stream, value.m_iOpenBordersEndedTurn, iVersion, 19,
                  value.m_iOpenBordersEndedTurn.get());
    ReadVersioned(stream, value.m_bCanEnforceBorders, iVersion, 7, false);
    stream >> value.m_iDenounced;
    ReadVersioned(stream, value.m_iCitiesRazed.edit(), iVersion, 8, value.m_iCitiesRazed.get());
    ReadVersioned(stream, value.m_iCitiesLiberated.edit(), iVersion, 8,
                  value.m_iCitiesLiberated.get());
    ReadVersioned(stream, value.m_iTilesCultureBombed.edit(), iVersion, 18,
                  value.m_iTilesCultureBombed.get());
    ReadVersioned(stream, value.m_iNukesUsedAgainstYou.edit(), iVersion, 10,
                  value.m_iNukesUsedAgainstYou.get());
    stream >> value.m_bConvertedCity;
    stream >> value.m_bOccupiesOriginalCity;
    ReadVersioned(stream, value.m_iOfferedDeal.edit(), iVersion, 2, value.m_iOfferedDeal.get());
    ReadVersioned(stream, value.m_iWarWeariness.edit(), iVersion, 3,
                  value.m_iWarWeariness.get());
    ReadVersioned(stream, value.m_iWarmongerModifier.edit(), iVersion, 15,
                  value.m_iWarmongerModifier.get());
    ReadVersioned(stream, value.m_iEraPlayerMet.edit(), iVersion, 13,
                  value.m_iEraPlayerMet.get());

    if (iVersion >= 49) {
        GameCore::IndexSerializer::YieldTypes_ReadArray<int>(
            stream, value.m_aYieldPerDelegation.edit(), false);
    } else {
        value.m_aYieldPerDelegation.edit().Reset(0);
    }

    if (iVersion >= 49) {
        GameCore::IndexSerializer::YieldTypes_ReadArray<int>(
            stream, value.m_aYieldPerEmbassy.edit(), false);
    } else {
        value.m_aYieldPerEmbassy.edit().Reset(0);
    }

    ReadVersioned(stream, value.m_iEnemyWarWearinessMultiplier, iVersion, 4, 0);
    ReadVersioned(stream, value.m_iDomesticWarWearinessMultiplier, iVersion, 4, 0);
    ReadVersioned(stream, value.m_iOverallWarWearinessMultiplier, iVersion, 4, 0);
    ReadVersioned(stream, value.m_iJointWarExperienceRange, iVersion, 5, 0);
    ReadVersioned(stream, value.m_iJointWarPlunderMultiplier, iVersion, 5, 0);
    ReadVersioned(stream, value.m_iAlliedWarWarmongerDiscount, iVersion, 14, 0);
    ReadVersioned(stream, value.m_iMaxWarmongerPercent, iVersion, 23, 0);
    ReadVersioned(stream, value.m_iAlliancePointsForModifier, iVersion, 35, 0);
    ReadVersioned(stream, value.m_iAlliancePointsForTradeModifier, iVersion, 36, 0);
    ReadVersioned(stream, value.m_iAlliancePointsForCommonEnemyModifier, iVersion, 36, 0);
    ReadVersioned(stream, value.m_xWarmongerScalingMultiplier, iVersion, 15, 0);
    ReadVersioned(stream, value.m_bNoOccupationPenalties, iVersion, 25, 0);
    stream >> value.m_blackboard;

    ReadVersioned(stream, value.m_aWarWearinessAllocations.edit(), iVersion, 6,
                  value.m_aWarWearinessAllocations.get());
    ReadVersioned(stream, value.m_aCasusBelliAvailable.edit(), iVersion, 17,
                  value.m_aCasusBelliAvailable.get());
    ReadVersioned(stream, value.m_aDiplomaticYieldModifiers.edit(), iVersion, 20,
                  value.m_aDiplomaticYieldModifiers.get());
    ReadVersioned(stream, value.m_aDiplomaticMovementModifiers.edit(), iVersion, 22,
                  value.m_aDiplomaticMovementModifiers.get());
    ReadVersioned(stream, value.m_aDiplomaticCombatModifiers.edit(), iVersion, 27,
                  value.m_aDiplomaticCombatModifiers.get());
    ReadVersioned(stream, value.m_aDiploActionOverrides.edit(), iVersion, 28,
                  value.m_aDiploActionOverrides.get());
    ReadVersioned(stream, value.m_aBannedDiploActionsSpecificCivilizations.edit(), iVersion, 38,
                  value.m_aBannedDiploActionsSpecificCivilizations.get());

    ReadVersioned(stream, value.m_iTurnLastWarInitiated, iVersion, 20, 0);
    ReadVersioned(stream, value.m_iTurnLastWarReceived, iVersion, 20, 0);
    ReadVersioned(stream, value.m_iTurnLastCityLiberated, iVersion, 20, 0);
    ReadVersioned(stream, value.m_iTurnLastSurpriseWarInitiated, iVersion, 21, 0);
    ReadVersioned(stream, value.m_iTurnLastLiberationWarInitiated, iVersion, 26, 0);
    ReadVersioned(stream, value.m_iTurnLastProtectorateWarInitiated, iVersion, 33, 0);
    ReadVersioned(stream, value.m_iTurnLastTerritorialWarInitiated, iVersion, 26, 0);
    ReadVersioned(stream, value.m_iTurnLastCityCaptured, iVersion, 30, 0);
    ReadVersioned(stream, value.m_iNumWarsDeclared, iVersion, 24, 0);
    ReadVersioned(stream, value.m_iNumSurpriseWarsDeclared, iVersion, 24, 0);
    ReadVersioned(stream, value.m_bAllAlliancesProvideSharedVis, iVersion, 32, 0);
    ReadVersioned(stream, value.m_iGrievanceGenerationModifier, iVersion, 48, 0);
    ReadVersioned(stream, value.m_iGrievanceDecayModifier, iVersion, 45, 0);
    ReadVersioned(stream, value.m_bGrievanceDecayDisabled, iVersion, 46, 0);

    ReadVersioned(stream, value.m_AllianceScienceMultiplier, iVersion, 37, 0);
    ReadVersioned(stream, value.m_AllianceTourismMultiplier, iVersion, 37, 0);
    ReadVersioned(stream, value.m_AllianceCultureMultiplier, iVersion, 37, 0);
    ReadVersioned(stream, value.m_AllianceFaithPerCitizen, iVersion, 37, 0);
    ReadVersioned(stream, value.m_AllianceReligiousPressureMultiplier, iVersion, 37, 0);
    ReadVersioned(stream, value.m_AllianceEnvoysMultiplier, iVersion, 37, 0);
    ReadVersioned(stream, value.m_AllianceResearchTurns, iVersion, 37, 0);
    ReadVersioned(stream, value.m_iFavorPerDelegation, iVersion, 50, 0);
    ReadVersioned(stream, value.m_iFavorPerEmbassy, iVersion, 50, 0);

    stream >> value.m_diplomaticVisibility;
    ReadVersioned(stream, value.m_visibilitySource.edit(), iVersion, 26,
                  value.m_visibilitySource.get());
    if (iVersion <= 25) {
        int maxVisSources =
            GameCore::Definitions::GetDiplomaticVisibilitySourceDefinitions().GetCount();
        Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64, 1, 0>> dummyInts;
        stream >> dummyInts;
        for (int i = 0; i < 64; ++i) {
            if (dummyInts[i] < maxVisSources) {
                value.m_visibilitySource.edit()[i] =
                    static_cast<GameCore::DiplomaticVisibilitySources>(dummyInts[i]);
            }
        }
    }

    stream >> value.m_aDynamicBonuses;
    stream >> value.m_GossipReportMap;
    ReadVersioned(stream, value.m_heldMessages.edit(), iVersion, 16, value.m_heldMessages.get());

    if (iVersion <= 40) {
        GameCore::Player::OldPromisesMade oldPromisesMadeMap;
        ReadVersioned(stream, oldPromisesMadeMap, iVersion, 9, oldPromisesMadeMap);
        auto& promisesMadeMap = value.m_PromisesMadeMap;
        for (auto& oldPlayerPromises : oldPromisesMadeMap) {
            for (auto& oldPromise : oldPlayerPromises.second) {
                GameCore::Player::PromiseData newPromise;
                newPromise.m_TurnMade = oldPromise.second.m_TurnMade;
                newPromise.m_bPromiseBroken = oldPromise.second.m_bPromiseBroken;
                newPromise.m_bPromiseSkipped = oldPromise.second.m_bPromiseSkipped;
                newPromise.m_bPromiseBrokenNotificationSent = false;
                newPromise.m_bPromiseReportRepeatOffense = false;
                newPromise.m_TurnBroken = newPromise.m_bPromiseBroken ? newPromise.m_TurnMade : -1;
                promisesMadeMap.edit()[oldPlayerPromises.first][oldPromise.first] = newPromise;
            }
        }
    } else {
        ReadVersioned(stream, value.m_PromisesMadeMap.edit(), iVersion, 9,
                      value.m_PromisesMadeMap.get());
    }

    ReadVersioned(stream, value.m_IncursionsMadeMap.edit(), iVersion, 11,
                  value.m_IncursionsMadeMap.get());

    if (iVersion <= 40) {
        GameCore::Player::OldPromisesMade oldPromisesMadeMap;
        ReadVersioned(stream, oldPromisesMadeMap, iVersion, 12, oldPromisesMadeMap);
        auto& lastPromisesMadeMap = value.m_LastPromisesMadeMap;
        for (auto& oldPlayerPromises : oldPromisesMadeMap) {
            for (auto& oldPromise : oldPlayerPromises.second) {
                GameCore::Player::PromiseData newPromise;
                newPromise.m_TurnMade = oldPromise.second.m_TurnMade;
                newPromise.m_bPromiseBroken = oldPromise.second.m_bPromiseBroken;
                newPromise.m_bPromiseSkipped = oldPromise.second.m_bPromiseSkipped;
                newPromise.m_bPromiseBrokenNotificationSent = false;
                newPromise.m_bPromiseReportRepeatOffense = false;
                newPromise.m_TurnBroken = newPromise.m_bPromiseBroken ? newPromise.m_TurnMade : -1;
                lastPromisesMadeMap.edit()[oldPlayerPromises.first][oldPromise.first] = newPromise;
            }
        }
    } else {
        ReadVersioned(stream, value.m_LastPromisesMadeMap.edit(), iVersion, 12,
                      value.m_LastPromisesMadeMap.get());
    }

    ReadIndexHashArrayVersioned(stream, &value.m_abUnitsBlockedEntry.edit().front(),
                                GameCore::Definitions::GetUnitDefinitions(), iVersion, 47, false);

    ReadVersioned(stream, value.m_iAlliancePointsPerPlayer.edit(), iVersion, 29,
                  value.m_iAlliancePointsPerPlayer.get());

    const GameCore::Definition::DefinitionCollectionWithTypeIndex<
        GameCore::Definition::DiplomaticAction>& rDiploActionsDefinitions =
        GameCore::Definitions::GetDiplomaticActionDefinitions();
    value.m_aiBannedDiploActions.edit().resize(rDiploActionsDefinitions.GetCount());
    ReadIndexHashArrayVersioned(stream, &value.m_aiBannedDiploActions.edit().front(),
                                rDiploActionsDefinitions, iVersion, 38, 0);

    if (iVersion == 39) {
        using DiscussionIndexList = GameCore::IndexList<
            Types::StaticArray<bool, 64>,
            GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>,
            &GameCore::Definitions::GetDiscussionDefinitions, void>;
        DiscussionIndexList tempfellow;
        stream >> tempfellow;
    }

    if ((iVersion | 1) == 41) {
        stream >> value.m_bAvailableCongressDiscussions.edit();
    }

    if (iVersion <= 9) {
        // Linux XP2 RVA 0x2ab16c0
        auto clampVisibility = [](GameCore::DiplomaticVisibilityTypes& item) {
            item = item < GameCore::DiplomaticVisibilityTypes::NUM_VISIBILITY_TYPES
                       ? item
                       : GameCore::DiplomaticVisibilityTypes::VISIBILITY_TOP_SECRET;
        };
        auto begin = value.m_diplomaticVisibility.edit().begin();
        auto end = value.m_diplomaticVisibility.edit().end();
        while (begin != end) {
            clampVisibility(*begin);
            ++begin;
        }
    }

    return stream;
}

} // namespace Serialization
