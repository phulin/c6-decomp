#include "FAutoVariableAccess.inl"
#include "Types/Vector.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/Government.hpp"
#include "GameCore/Definition/GovernmentTier.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/TreeManagement.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "GameCore/Player/BuildingFavor.hpp"
#include "GameCore/Player/CultureBombTrigger.hpp"
#include "GameCore/Player/FeatureUnlock.hpp"
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "GameCore/Player/GreatWorkObjectTourismModifier.hpp"
#include "GameCore/Player/PolicyFavor.hpp"
#include "GameCore/Player/TourismIntoFavor.hpp"
#include "Serialization/Array.inl"
#include "Serialization/FieldStreams.inl"

namespace Serialization {
template<class T> bool WriteArray(OStream&, const T*, size_t);
template<class T> int ReadArray(IStream&, T*, size_t);
}

namespace Serialization {

static const int CurrentVersion = 45;

// Linux XP2 RVA 0x2a6dd90
OStream& operator<<(OStream& stream, const GameCore::Player::GovernmentSlotReplacement& value) {
    stream << CurrentVersion;
    stream << value.m_eReplacedSlotType;
    stream << value.m_eAddedSlotType;
    stream << value.m_bReplacesAll;
    return stream;
}

// Linux XP2 RVA 0x2a6de50
OStream& operator<<(OStream& stream, const GameCore::Player::GovernmentTypeSlotModifier& value) {
    stream << CurrentVersion;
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

// Linux XP2 RVA 0x2a6dfd0
OStream& operator<<(OStream& stream, const GameCore::Player::CultureBombTrigger& value) {
    stream << CurrentVersion;
    stream << value.m_eBuilding;
    stream << value.m_eDistrict;
    stream << value.m_eImprovement;
    stream << value.m_bCapturesOwnedTerritory;
    return stream;
}

// Linux XP2 RVA 0x2a6e090
OStream& operator<<(OStream& stream, const GameCore::Player::FeatureUnlock& value) {
    stream << CurrentVersion;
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
    stream << CurrentVersion;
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
    stream << CurrentVersion;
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
    stream << CurrentVersion;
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
    stream << CurrentVersion;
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

// Linux XP2 RVA 0x2a6e030
IStream& operator>>(IStream& stream, GameCore::Player::CultureBombTrigger& value) {
    int version;
    stream >> version;
    stream >> value.m_eBuilding;
    stream >> value.m_eDistrict;
    stream >> value.m_eImprovement;
    value.m_bCapturesOwnedTerritory = true;
    if (version >= 44) stream >> value.m_bCapturesOwnedTerritory;
    return stream;
}

// Linux XP2 RVA 0x2a6e330
OStream& operator<<(OStream& stream, const GameCore::Player::Culture& value) {
    stream << CurrentVersion;
    stream << value.m_eCurrentGovernment;
    stream << value.m_ePostAnarchyGovernment;
    stream << value.m_iAnarchyEndTurn;
    stream << value.m_iTurnAdopted;
    stream << value.m_iModifiedBoost;
    stream << value.m_bGovernmentChangeConsidered;

    WriteIndexHashArray(stream, &value.m_abGovernmentUnlocked.get().front(),
                        GameCore::Definitions::GetGovernmentDefinitions());
    WriteIndexHashArray(stream, &value.m_aiGovernmentUsageCount.get().front(),
                        GameCore::Definitions::GetGovernmentDefinitions());
    WriteIndexHashArray(stream, &value.m_aLastGovernmentUsed.get().front(),
                        GameCore::Definitions::GetGovernmentTierDefinitions());
    WriteIndexHashArray(stream, &value.m_abPolicyUnlocked.get().front(),
                        GameCore::Definitions::GetPolicyDefinitions());
    WriteIndexHashArray(stream, &value.m_abPolicyPurchased.get().front(),
                        GameCore::Definitions::GetPolicyDefinitions());
    WriteIndexHashArray(stream, &value.m_abPolicyHasBeenEnacted.get().front(),
                        GameCore::Definitions::GetPolicyDefinitions());
    WriteIndexHashArray(stream, &value.m_abPolicyIsInPlace.get().front(),
                        GameCore::Definitions::GetPolicyDefinitions());
    WriteIndexHashArray(stream, &value.m_abPolicyBanned.get().front(),
                        GameCore::Definitions::GetPolicyDefinitions());

    int activePoliciesCount = static_cast<int>(value.m_aActivePolicies.get().size());
    stream << activePoliciesCount;
    WriteArray(stream, &value.m_aActivePolicies.get().front(), activePoliciesCount);
    int modifiedSlotsCount = static_cast<int>(value.m_aModifiedSlots.get().size());
    stream << modifiedSlotsCount;
    WriteArray(stream, &value.m_aModifiedSlots.get().front(), modifiedSlotsCount);
    int modifiedRemovedSlotsCount =
        static_cast<int>(value.m_aModifiedRemovedSlots.get().size());
    stream << modifiedRemovedSlotsCount;
    WriteArray(stream, &value.m_aModifiedRemovedSlots.get().front(),
               modifiedRemovedSlotsCount);

    WriteIndexHashArray(stream, &value.m_abHasCivic.get().front(),
                        GameCore::Definitions::GetCivicDefinitions());
    WriteIndexHashArray(stream, &value.m_abBoostTriggered.get().front(),
                        GameCore::Definitions::GetCivicDefinitions());
    WriteIndexHashArray(stream, &value.m_axCulturalProgress.get().front(),
                        GameCore::Definitions::GetCivicDefinitions());
    stream << value.m_kCivicQueue;
    stream << value.m_xCulturalOverflow;
    stream << value.m_xCultureRateChange;
    stream << value.m_bCivicCompletedThisTurn;
    stream << value.m_eCivicCompletedThisTurn;
    stream << value.m_iTurnLastPolicyChange;
    stream << value.m_iNumRandomCivicBoostsOnNewEra;
    stream << value.m_iFreeCivicBoostWonderEra;
    stream << value.m_axTourismOn;
    stream << value.m_abDominantOver;
    stream << value.m_aiTurnsUntilDominant;
    stream << value.m_iTourismModifier;
    stream << value.m_axCachedAllianceTourismBonus;
    stream << value.m_axCachedAllianceCultureBonus;
    stream << value.m_iReligiousTourismReduction;
    stream << value.m_iOverallTourismReduction;
    stream << value.m_bAlwaysFullReligiousTourism;
    stream << value.m_xLifetimeCulture;
    stream << value.m_iStaycationers;
    stream << value.m_iLastTurnStaycationers;
    stream << value.m_iLastTurnTouristsTo;
    stream << value.m_aTouristsFrom;
    stream << value.m_iExtraTradeRouteTourismModifier;
    stream << value.m_eAutoThemedBuilding;
    stream << value.m_aTourismLocations;
    stream << value.m_aCultureBombTriggers;
    stream << value.m_aTourismIntoFavor;
    stream << value.m_bCultureBombConvertsCity;
    stream << value.m_aUnlockFeatures;
    stream << value.m_xTourismNationalParksModifier;
    stream << value.m_aGreatWorkObjectTourismModifiers;
    stream << value.m_aPolicyFavorList;
    stream << value.m_aBuildingFavorList;
    stream << value.m_iOtherGovernmentIntoleranceMultiplier;
    stream << value.m_iOtherGovernmentIntoleranceModifier;

    int previousGovernmentPoliciesCount =
        static_cast<int>(value.m_aPreviousGovernmentPolicies.get().size());
    stream << previousGovernmentPoliciesCount;
    WriteArray(stream, &value.m_aPreviousGovernmentPolicies.get().front(),
               previousGovernmentPoliciesCount);
    stream << value.m_iNumCivicsRepeated;
    stream << value.m_iAutoThemedBuildingsWithXSlots;
    stream << value.m_iAutoThemedWondersWithXSlots;
    stream << value.m_iAllGreatWorksTourismModifier;
    stream << value.m_iAllGreatWorksYieldModifier;
    stream << value.m_aReplacedSlots;
    stream << value.m_aGovernmentTypeModifiedSlots;
    return stream;
}

// Linux XP2 RVA 0x2a6e880
IStream& operator>>(IStream& stream, GameCore::Player::Culture& value) {
    int iVersion;
    stream >> iVersion;
    value.Reset();
    stream >> value.m_eCurrentGovernment;
    ReadVersioned(stream, value.m_ePostAnarchyGovernment, iVersion, 10,
                  GameCore::GovernmentTypes(-1));
    ReadVersioned(stream, value.m_iAnarchyEndTurn, iVersion, 14, -1);
    stream >> value.m_iTurnAdopted;
    ReadVersioned(stream, value.m_iModifiedBoost.edit(), iVersion, 11, 0);
    ReadVersioned(stream, value.m_bGovernmentChangeConsidered, iVersion, 8, false);

    ReadIndexHashArray(stream, &value.m_abGovernmentUnlocked.edit().front(),
                       GameCore::Definitions::GetGovernmentDefinitions());
    int governmentUnlockVersion = iVersion;
    if (governmentUnlockVersion == 25) {
        Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > m_abGovBuildingBuilt;
        m_abGovBuildingBuilt.resize(
            GameCore::Definitions::GetGovernmentDefinitions().GetCount());
        ReadIndexHashArray(stream, &m_abGovBuildingBuilt.front(),
                           GameCore::Definitions::GetGovernmentDefinitions());
    }

    int governmentVersion = iVersion;
    auto& governmentUsage = value.m_aiGovernmentUsageCount.edit();
    if (governmentVersion >= 9) {
        ReadIndexHashArray(stream, &governmentUsage.front(),
                           GameCore::Definitions::GetGovernmentDefinitions());
    } else {
        governmentUsage.clear();
        value.m_aiGovernmentUsageCount.edit().resize(
            GameCore::Definitions::GetGovernmentDefinitions().GetCount(), 0);
    }
    if (iVersion >= 26) {
        ReadIndexHashArray(stream, &value.m_aLastGovernmentUsed.edit().front(),
                           GameCore::Definitions::GetGovernmentTierDefinitions());
    }

    ReadIndexHashArray(stream, &value.m_abPolicyUnlocked.edit().front(),
                       GameCore::Definitions::GetPolicyDefinitions());
    ReadIndexHashArray(stream, &value.m_abPolicyPurchased.edit().front(),
                       GameCore::Definitions::GetPolicyDefinitions());
    ReadIndexHashArray(stream, &value.m_abPolicyHasBeenEnacted.edit().front(),
                       GameCore::Definitions::GetPolicyDefinitions());
    ReadIndexHashArray(stream, &value.m_abPolicyIsInPlace.edit().front(),
                       GameCore::Definitions::GetPolicyDefinitions());
    ReadIndexHashArrayVersioned(stream, &value.m_abPolicyBanned.edit().front(),
                                GameCore::Definitions::GetPolicyDefinitions(),
                                iVersion, 37, 0);

    int iActivePoliciesSize;
    stream >> iActivePoliciesSize;
    value.m_aActivePolicies.edit().resize(static_cast<size_t>(iActivePoliciesSize));
    ReadArray(stream, &value.m_aActivePolicies.edit().front(),
              static_cast<size_t>(iActivePoliciesSize));
    int iModifiedSlotsSize;
    stream >> iModifiedSlotsSize;
    value.m_aModifiedSlots.edit().resize(static_cast<size_t>(iModifiedSlotsSize));
    ReadArray(stream, &value.m_aModifiedSlots.edit().front(),
              static_cast<size_t>(iModifiedSlotsSize));
    if (iVersion >= 38) {
        int iModifiedRemovedSlotsSize;
        stream >> iModifiedRemovedSlotsSize;
        value.m_aModifiedRemovedSlots.edit().resize(
            static_cast<size_t>(iModifiedRemovedSlotsSize));
        ReadArray(stream, &value.m_aModifiedRemovedSlots.edit().front(),
                  static_cast<size_t>(iModifiedRemovedSlotsSize));
    }

    ReadIndexHashArray(stream, &value.m_abHasCivic.edit().front(),
                       GameCore::Definitions::GetCivicDefinitions());
    ReadIndexHashArray(stream, &value.m_abBoostTriggered.edit().front(),
                       GameCore::Definitions::GetCivicDefinitions());
    ReadIndexHashArray(stream, &value.m_axCulturalProgress.edit().front(),
                       GameCore::Definitions::GetCivicDefinitions());
    stream >> value.m_kCivicQueue;
    stream >> value.m_xCulturalOverflow;
    stream >> value.m_xCultureRateChange;
    stream >> value.m_bCivicCompletedThisTurn;
    ReadVersioned(stream, value.m_eCivicCompletedThisTurn, iVersion, 3,
                  GameCore::CivicTypes(-1));
    stream >> value.m_iTurnLastPolicyChange;
    if (iVersion <= 30) {
        GameCore::Player::TreeManagement kTreeManagement;
        stream >> kTreeManagement;
    }
    ReadVersioned(stream, value.m_iNumRandomCivicBoostsOnNewEra.edit(), iVersion, 2, 0);
    ReadVersioned(stream, value.m_iFreeCivicBoostWonderEra.edit(), iVersion, 45, 0);

    ReadVersioned(stream, value.m_axTourismOn.edit(), iVersion, 4,
                  value.m_axTourismOn.edit());
    ReadVersioned(stream, value.m_abDominantOver.edit(), iVersion, 18,
                  value.m_abDominantOver.edit());
    ReadVersioned(stream, value.m_aiTurnsUntilDominant.edit(), iVersion, 41,
                  value.m_aiTurnsUntilDominant.edit());
    ReadVersioned(stream, value.m_iTourismModifier.edit(), iVersion, 5, 0);
    ReadVersioned(stream, value.m_axCachedAllianceTourismBonus.edit(), iVersion, 24, 0);
    ReadVersioned(stream, value.m_axCachedAllianceCultureBonus.edit(), iVersion, 28, 0);
    ReadVersioned(stream, value.m_iReligiousTourismReduction.edit(), iVersion, 6, 0);
    ReadVersioned(stream, value.m_iOverallTourismReduction.edit(), iVersion, 35, 0);
    ReadVersioned(stream, value.m_bAlwaysFullReligiousTourism.edit(), iVersion, 6, 0);
    ReadVersioned(stream, value.m_xLifetimeCulture.edit(), iVersion, 7, 0);
    ReadVersioned(stream, value.m_iStaycationers.edit(), iVersion, 7, 0);
    ReadVersioned(stream, value.m_iLastTurnStaycationers.edit(), iVersion, 41, 0);
    ReadVersioned(stream, value.m_iLastTurnTouristsTo.edit(), iVersion, 41, 0);
    ReadVersioned(stream, value.m_aTouristsFrom.edit(), iVersion, 7,
                  value.m_aTouristsFrom.edit());
    ReadVersioned(stream, value.m_iExtraTradeRouteTourismModifier.edit(), iVersion, 12, 0);
    ReadVersioned(stream, value.m_eAutoThemedBuilding, iVersion, 19,
                  GameCore::BuildingTypes(-1));
    ReadVersioned(stream, value.m_aTourismLocations, iVersion, 20, value.m_aTourismLocations);
    ReadVersioned(stream, value.m_aCultureBombTriggers, iVersion, 22,
                  value.m_aCultureBombTriggers);
    ReadVersioned(stream, value.m_aTourismIntoFavor, iVersion, 34,
                  value.m_aTourismIntoFavor);
    ReadVersioned(stream, value.m_bCultureBombConvertsCity, iVersion, 23, false);
    ReadVersioned(stream, value.m_aUnlockFeatures.edit(), iVersion, 43,
                  value.m_aUnlockFeatures.edit());
    ReadVersioned(stream, value.m_xTourismNationalParksModifier, iVersion, 30, 0);

    if (iVersion >= 36 && iVersion <= 38) {
        ReadVersioned(stream, value.m_aGreatWorkObjectTourismModifiers, iVersion, 36,
                      value.m_aGreatWorkObjectTourismModifiers);
        const auto& gwObjectDefs = GameCore::Definitions::GetGreatWorkObjectTypeDefinitions();
        value.m_aGreatWorkObjectTourismModifiers.edit().clear();
        for (const auto& pGWDef : gwObjectDefs) {
            GameCore::Player::GreatWorkObjectTourismModifier modifier;
            modifier.m_eGreatWorkObjectType = static_cast<GameCore::GreatWorkObjectTypes>(
                pGWDef->GetCollectionIndex());
            value.m_aGreatWorkObjectTourismModifiers.edit().push_back(modifier);
        }
    } else {
        ReadVersioned(stream, value.m_aGreatWorkObjectTourismModifiers, iVersion, 39,
                      value.m_aGreatWorkObjectTourismModifiers);
    }
    ReadVersioned(stream, value.m_aPolicyFavorList, iVersion, 37, value.m_aPolicyFavorList);
    ReadVersioned(stream, value.m_aBuildingFavorList, iVersion, 42,
                  value.m_aBuildingFavorList);
    ReadVersioned(stream, value.m_iOtherGovernmentIntoleranceMultiplier.edit(), iVersion, 15, 1);
    ReadVersioned(stream, value.m_iOtherGovernmentIntoleranceModifier.edit(), iVersion, 15, 0);

    int iSize3 = 0;
    ReadVersioned(stream, iSize3, iVersion, 13, 0);
    value.m_aPreviousGovernmentPolicies.edit().resize(
        static_cast<size_t>(iSize3));
    ReadArrayVersioned(stream, &value.m_aPreviousGovernmentPolicies.edit().front(),
                       static_cast<size_t>(iSize3), iVersion, 13,
                       GameCore::Player::GovernmentSlot());
    ReadVersioned(stream, value.m_iNumCivicsRepeated.edit(), iVersion, 17, 0);
    if (iVersion <= 32) {
        ReadVersioned(stream, value.m_iAutoThemedBuildingsWithXSlots.edit(), iVersion, 32, 0);
    } else {
        ReadVersioned(stream, value.m_iAutoThemedBuildingsWithXSlots.edit(), iVersion, 33,
                      0x7fffffff);
    }
    ReadVersioned(stream, value.m_iAutoThemedWondersWithXSlots.edit(), iVersion, 40,
                  0x7fffffff);
    ReadVersioned(stream, value.m_iAllGreatWorksTourismModifier.edit(), iVersion, 33, 0);
    ReadVersioned(stream, value.m_iAllGreatWorksYieldModifier.edit(), iVersion, 33, 0);
    ReadVersioned(stream, value.m_aReplacedSlots.edit(), iVersion, 21,
                  value.m_aReplacedSlots.edit());
    ReadVersioned(stream, value.m_aGovernmentTypeModifiedSlots.edit(), iVersion, 38,
                  value.m_aGovernmentTypeModifiedSlots.edit());
    return stream;
}

} // namespace Serialization
