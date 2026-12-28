#pragma once
#include "GameCore/Player/Culture.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Culture.inl"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/City/Culture.hpp"
#include "RecycledIDContainer.inl"
#include "c6elems.hpp"
#include "GameCore/Context/Configuration.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableArithmetic.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "AutoVariable/Functions.hpp"
#include "AutoVariableString.hpp"
#include "ASL/StdLib/Sort.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Definition/Era.inl"
#include "GameCore/Definition/EraReferences.inl"
#include "GameCore/Definition/Civic.inl"
#include "GameCore/Definition/CivicReferences.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Definition/District.inl"
#include "GameCore/Definition/Technology.inl"
#include "GameCore/Definition/ImprovementHash.inl"
#include "GameCore/Definition/ImprovementTourismSource.inl"
#include "GameCore/Context/Parameters.inl"
#include "GameCore/Game/GlobalParametersTourism.inl"
#include "GameCore/Player/ErasAccess.inl"
#include "GameCore/Player/ReligionAccess.inl"
#include "Types/CharPointer.inl"
#include "String/Base.inl"
#include "FixedPointT.inl"
#include "Types/Vector.inl"
#include "GameCore/Player/TourismLocation.hpp"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/UnitReference.hpp"
#include "GameCore/Definition/ImprovementReference.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Game/NationalParks.hpp"
#include "GameAttribute.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/City/CultureTourism.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantVectorMap.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Definition/Boost.hpp"
#include "GameCore/Definition/DistrictHolyCity.inl"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/ImprovementTourismPrerequisites.inl"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/ObsoletePolicy.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatWork.inl"
#include "GameCore/Definition/Policy_XP1.hpp"
#include "GameCore/Definition/Policy_GovernmentExclusive_XP2.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/GreatWorkObjectType.inl"
#include "GameCore/Definition/GameSpeed.hpp"
#include "GameCore/Definition/GovernmentTier.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Definition/StartingCivic.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "GameCore/Player/PreviousGovernmentPolicySort.hpp"
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Eras.inl"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/Utilities/WeightedVector.inl"
#include "fastdelegate/MakeDelegate.inl"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/City/Buildings.inl"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/City/GreatWorkBuilding.hpp"
#include "GameCore/City/GreatWorkSlot.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Utilities/Queue.hpp"
#include "GameCore/Utilities/Queue.inl"
#include "Localization/String.hpp"
#include "Localization/Functions.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Civic_XP2.hpp"
#include "GameCore/Definition/Government.hpp"
#include "GameCore/Definition/Government_SlotCount.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "EASTL/algorithm.h"
#include "EASTL/sort.h"
namespace GameCore::Player {
inline const GameCore::Player::Culture::CivicQueue & Culture::GetCivicQueue() const {
    return m_kCivicQueue.get();
}
}
namespace GameCore::Player {
inline int Culture::GetStaycationers() const {
    return m_iStaycationers.get();
}
}
namespace GameCore::Player {
inline bool Culture::IsDominantOver(GameCore::PlayerTypes ePlayer) const {
    return m_abDominantOver.get()[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline void Culture::ChangeModifiedBoost(int iBoost) {
    m_iModifiedBoost.edit() += iBoost;
}
}
namespace GameCore::Player {
inline void Culture::SetCultureBombConvertsCity(bool bNewValue) {
    m_bCultureBombConvertsCity = bNewValue;
}
}
namespace GameCore::Player {
inline void Culture::ChangeFreeCivicBoostWonderEra(int iChange) {
    m_iFreeCivicBoostWonderEra.edit() += iChange;
}
}
namespace GameCore::Player {
inline void Culture::SetAutoThemedBuilding(GameCore::BuildingTypes eBuilding) {
    m_eAutoThemedBuilding = eBuilding;
}
}
namespace GameCore::Player {
inline void Culture::ChangeOtherGovernmentIntoleranceModifier(int iDelta) {
    m_iOtherGovernmentIntoleranceModifier += iDelta;
}
}
namespace GameCore::Player {
inline void Culture::ChangeReligiousTourismReduction(int iDelta) {
    m_iReligiousTourismReduction += iDelta;
}
}
namespace GameCore::Player {
inline void Culture::ChangeExtraTradeRouteTourismModifier(int iDelta) {
    m_iExtraTradeRouteTourismModifier += iDelta;
}
}
namespace GameCore::Player {
inline void Culture::ChangeAllGreatWorksTourismReplacement(int iAmount) {
    m_iAllGreatWorksTourismModifier = iAmount;
}
}
namespace GameCore::Player {
inline void Culture::ChangeAllGreatWorksYieldReplacement(int iAmount) {
    m_iAllGreatWorksYieldModifier = iAmount;
}
}
namespace GameCore::Player {
inline void Culture::ChangeAutoThemedWondersWithXSlots(int iAmount) {
    m_iAutoThemedWondersWithXSlots = iAmount;
}
}
namespace GameCore::Player {
inline void Culture::ChangeAutoThemedBuildingsWithXSlots(int iAmount) {
    m_iAutoThemedBuildingsWithXSlots = iAmount;
}
}
namespace GameCore::Player {
inline void Culture::ChangeOverallTourismReduction(int iDelta) {
    m_iOverallTourismReduction += iDelta;
}
}
namespace GameCore::Player {
inline GameCore::FixedPoint Culture::GetLifetimeCulture() const {
    return m_xLifetimeCulture.get();
}
}
namespace GameCore::Player {
inline bool Culture::IsInAnarchy() const {
    return m_iAnarchyEndTurn.get() >= 0;
}
}
namespace GameCore::Player {
inline int Culture::GetExtraTradeRouteTourismModifier() const {
    return m_iExtraTradeRouteTourismModifier.get();
}
}
namespace GameCore::Player {
inline bool Culture::CivicCompletedThisTurn() const {
    return m_bCivicCompletedThisTurn.get();
}
}
namespace GameCore::Player {
inline GameCore::CivicTypes Culture::GetCivicCompletedThisTurn() const {
    return m_eCivicCompletedThisTurn.get();
}
}
namespace GameCore::Player {
inline bool Culture::GovernmentChangeConsidered() const {
    return m_bGovernmentChangeConsidered;
}
}
namespace GameCore::Player {
inline GameCore::BuildingTypes Culture::GetAutoThemedBuilding() const {
    return m_eAutoThemedBuilding.get();
}
}
namespace GameCore::Player {
inline int Culture::GetAutoThemedWondersWithXSlots() const {
    return m_iAutoThemedWondersWithXSlots.get();
}
}
namespace GameCore::Player {
inline int Culture::GetAutoThemedBuildingsWithXSlots() const {
    return m_iAutoThemedBuildingsWithXSlots.get();
}
}
namespace GameCore::Player {
inline void Culture::SetTurnsUntilDominant(GameCore::PlayerTypes ePlayer, int iNewValue) {
    m_aiTurnsUntilDominant.edit()[static_cast<size_t>(ePlayer)] = iNewValue;
}
}
namespace GameCore::Player {
inline bool Culture::DoesCultureBombConvertsCity() const {
    return m_bCultureBombConvertsCity.get();
}
}
namespace GameCore::Player {
inline void Culture::SetAlwaysFullReligiousTourism(bool bNewValue) {
    m_bAlwaysFullReligiousTourism = static_cast<int>(bNewValue);
}
}
inline int GameCore::Player::Culture::GetAnarchyEndTurn() const { return m_iAnarchyEndTurn.get(); }
namespace GameCore::Player {
inline bool Culture::GetGovernmentUsageCount(GovernmentTypes eGovernment) const {
    return m_aiGovernmentUsageCount.get()[static_cast<int>(eGovernment)] != 0;
}
}
namespace GameCore::Player {
inline void Culture::ChangeOtherGovernmentIntoleranceMultiplier(int iDelta) {
    const FixedPoint delta(iDelta);
    m_iOtherGovernmentIntoleranceMultiplier += delta;
}
}
namespace GameCore::Player {
inline void Culture::ChangeTourismNationalParksModifier(int iModifier) {
    const FixedPoint delta(iModifier);
    m_xTourismNationalParksModifier += delta;
}
}
namespace GameCore::Player {
inline int Culture::GetNumPoliciesUnlockedOfType(GovernmentSlotTypes eGovernmentSlot) const {
    int count = 0;
    const auto& policies = Definitions::GetPolicyDefinitions();
    auto it = policies.begin();
    const auto end = policies.end();
    for (; it != end; ++it) {
        if (!IsPolicyUnlocked(PolicyTypes((*it)->GetCollectionIndex()))) continue;
        if ((*it)->GetSlotReference() &&
            GovernmentSlotTypes((*it)->GetSlotReference()->GetCollectionIndex()) == eGovernmentSlot) ++count;
    }
    return count;
}
}
namespace GameCore::Player {
inline void Culture::ChangeCultureRateChange(FixedPoint xDelta) {
    SetCultureRateChange(GetCultureRateChange() + xDelta);
}
}
namespace GameCore::Player {
inline void Culture::AddCultureBombTrigger(BuildingTypes eBuilding, bool bCapturesOwnedTiles) {
    CultureBombTrigger row;
    row.m_eBuilding = eBuilding;
    row.m_bCapturesOwnedTerritory = bCapturesOwnedTiles;
    m_aCultureBombTriggers.edit().push_back(row);
}
}
namespace GameCore::Player {
inline bool Culture::IsCultureBombTrigger(BuildingTypes eBuilding, bool * bCapturesOwnedTiles) const {
    bool bOutput = false;
    for (const auto& row : m_aCultureBombTriggers.get()) {
        if (row.m_eBuilding == eBuilding) {
            if (row.m_bCapturesOwnedTerritory && bCapturesOwnedTiles) {
                *bCapturesOwnedTiles = row.m_bCapturesOwnedTerritory;
                return true;
            } else if (bCapturesOwnedTiles) {
                bOutput = true;
            } else {
                return true;
            }
        }
    }
    if (bOutput) {
        *bCapturesOwnedTiles = false;
        return true;
    }
    return false;
}
}
namespace GameCore::Player {
inline void Culture::AddCultureBombTrigger(DistrictTypes eDistrict, bool bCapturesOwnedTiles) {
    CultureBombTrigger row;
    row.m_eDistrict = eDistrict;
    row.m_bCapturesOwnedTerritory = bCapturesOwnedTiles;
    m_aCultureBombTriggers.edit().push_back(row);
}
}
namespace GameCore::Player {
inline bool Culture::IsCultureBombTrigger(DistrictTypes eDistrict, bool * bCapturesOwnedTiles) const {
    bool bOutput = false;
    for (const auto& row : m_aCultureBombTriggers.get()) {
        if (m_pPlayer->GetDistricts().GetBuildDistrict(row.m_eDistrict) == eDistrict) {
            if (row.m_bCapturesOwnedTerritory && bCapturesOwnedTiles) {
                *bCapturesOwnedTiles = row.m_bCapturesOwnedTerritory;
                return true;
            } else if (bCapturesOwnedTiles) {
                bOutput = true;
            } else {
                return true;
            }
        }
    }
    if (bOutput) {
        *bCapturesOwnedTiles = false;
        return true;
    }
    return false;
}
}
namespace GameCore::Player {
inline void Culture::AddCultureBombTrigger(ImprovementTypes eImprovement, bool bCapturesOwnedTiles) {
    CultureBombTrigger row;
    row.m_eImprovement = eImprovement;
    row.m_bCapturesOwnedTerritory = bCapturesOwnedTiles;
    m_aCultureBombTriggers.edit().push_back(row);
}
}
namespace GameCore::Player {
inline bool Culture::IsCultureBombTrigger(ImprovementTypes eImprovement, bool * bCapturesOwnedTiles) const {
    bool bOutput = false;
    for (const auto& row : m_aCultureBombTriggers.get()) {
        if (row.m_eImprovement == eImprovement) {
            if (row.m_bCapturesOwnedTerritory && bCapturesOwnedTiles) {
                *bCapturesOwnedTiles = row.m_bCapturesOwnedTerritory;
                return true;
            } else if (bCapturesOwnedTiles) {
                bOutput = true;
            } else {
                return true;
            }
        }
    }
    if (bOutput) {
        *bCapturesOwnedTiles = false;
        return true;
    }
    return false;
}
}
namespace GameCore::Player {
inline void Culture::OnBuildingConstructed(GameCore::City::Instance * pCity,
        GameCore::BuildingTypes eBuilding, int, bool bOriginalConstruction) {
    const auto eOwner = pCity->GetOwner();
    if (eOwner != GetPlayer().GetID() || !bOriginalConstruction) return;
    if (GetFreeCivicBoostWonderEra() <= 0) return;
    const auto* pBuilding = GameCore::Definitions::GetBuildingDefinitions().Find(
        static_cast<unsigned int>(eBuilding));
    if (!pBuilding || !pBuilding->IsIsWonder()) return;
    const auto eEra = GameCore::Rules::Era::Get().GetEraOfPrereqs(eBuilding);
    if (eEra == GameCore::EraTypes(-1)) return;
    GrantRandomBoostsByEra(GetFreeCivicBoostWonderEra(), eEra, eEra);
}
}
namespace GameCore::Player {
inline GameCore::Player::Instance & Culture::EditPlayer() {
    return *m_pPlayer;
}
}
namespace GameCore::Player {
inline int Culture::GetTurnsUntilDominant(GameCore::PlayerTypes ePlayer) const {
    return m_aiTurnsUntilDominant.get()[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline void Culture::SetLastTurnStaycationers(int iNewValue) {
    m_iLastTurnStaycationers = iNewValue;
}
}
namespace GameCore::Player {
inline void Culture::SetLastTurnTouristsTo(int iNewValue) {
    m_iLastTurnTouristsTo = iNewValue;
}
}
namespace GameCore::Player {
inline GameCore::FixedPoint Culture::GetCultureRateChange() const {
    return m_xCultureRateChange.get();
}
}
namespace GameCore::Player {
inline int Culture::GetModifiedBoost() const {
    return m_iModifiedBoost.get();
}
}
namespace GameCore::Player {
inline int Culture::GetTurnAdopted() const {
    return m_iTurnAdopted.get();
}
}
namespace GameCore::Player {
inline void Culture::ChangeStaycationers(int iDelta) {
    m_iStaycationers += iDelta;
}
}
namespace GameCore::Player {
inline int Culture::GetReligiousTourismReduction() const {
    return m_iReligiousTourismReduction.get();
}
}
namespace GameCore::Player {
inline bool Culture::IsAlwaysFullReligiousTourism() const {
    return m_bAlwaysFullReligiousTourism.get() != 0;
}
}
namespace GameCore::Player {
inline int Culture::GetOverallTourismReduction() const {
    return m_iOverallTourismReduction.get();
}
}
namespace GameCore::Player {
inline void Culture::SetDominantOver(GameCore::PlayerTypes ePlayer, bool bNewValue) {
    m_abDominantOver.edit()[static_cast<size_t>(ePlayer)] = bNewValue;
}
}
namespace GameCore::Player {
inline int Culture::GetLastTurnStaycationers() const {
    return m_iLastTurnStaycationers.get();
}
}
namespace GameCore::Player {
inline int Culture::GetLastTurnTouristsTo() const {
    return m_iLastTurnTouristsTo.get();
}
}
namespace GameCore::Player {
inline int Culture::GetFreeCivicBoostWonderEra() const {
    return m_iFreeCivicBoostWonderEra.get();
}
}
namespace GameCore::Player {
inline int Culture::GetTouristsFrom(GameCore::PlayerTypes ePlayer) const {
    return m_aTouristsFrom.get()[static_cast<unsigned>(ePlayer)];
}
}
namespace GameCore::Player {
inline void Culture::EndAnarchy() {
    m_iAnarchyEndTurn = -1;
}
}
namespace GameCore::Player {
inline bool Culture::HasPolicyBeenEnacted(PolicyTypes ePolicy) const {
    const int index = static_cast<int>(ePolicy);
    return static_cast<uint>(index) < m_abPolicyHasBeenEnacted.get().size() && m_abPolicyHasBeenEnacted.get()[index];
}
}
namespace GameCore::Player {
inline bool Culture::HasGovernment(GovernmentTypes eGovernment) const {
    const int index = static_cast<int>(eGovernment);
    return index >= 0 && index < static_cast<int>(Definitions::GetGovernmentDefinitions().size()) && m_abGovernmentUnlocked.get()[index];
}
}
namespace GameCore::Player {
inline int Culture::GetNumPoliciesEnacted() const {
    int count = 0;
    const auto& enacted = m_abPolicyHasBeenEnacted.get();
    for (auto it = enacted.begin(); it != enacted.end(); ++it) count += *it;
    return count;
}
}
namespace GameCore::Player {
inline int Culture::GetNumPoliciesEnactedSpecificType(GovernmentSlotTypes eGovernmentSlot) const {
    int count = 0;
    for (const auto& slot : m_aActivePolicies.get()) {
        if (slot.m_ePolicyType == PolicyTypes(-1)) continue;
        const auto* policy = Definitions::GetPolicyDefinitions().Find(static_cast<uint>(slot.m_ePolicyType));
        if (policy && GovernmentSlotTypes(policy->GetSlotReference()->GetCollectionIndex()) == eGovernmentSlot) ++count;
    }
    return count;
}
}
namespace GameCore::Player {
inline void Culture::SetPolicyEnacted(PolicyTypes ePolicy) {
    const int index = static_cast<int>(ePolicy);
    if (static_cast<uint>(index) < m_abPolicyHasBeenEnacted.get().size()) m_abPolicyHasBeenEnacted.edit()[index] = true;
}
}
namespace GameCore::Player {
inline CivicTypes Culture::FindFeatureModifiedUnlock(FeatureTypes eFeature) const {
    for (const auto& entry : m_aUnlockFeatures.get()) {
        if (entry.m_eFeature == eFeature) return entry.m_eCivic;
    }
    return CivicTypes(-1);
}
}
namespace GameCore::Player {
inline FixedPoint Culture::GetTourismOn(PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (static_cast<uint>(index) >= 64) return FixedPoint(0);
    if (index >= 22) return FixedPoint(0);
    return m_axTourismOn.get()[index];
}
}
namespace GameCore::Player {
inline void Culture::RemoveCultureBombTrigger(BuildingTypes eBuilding, bool bCapturesOwnedTiles) {
    for (auto it = m_aCultureBombTriggers.edit().begin(); it != m_aCultureBombTriggers.edit().end(); ++it) {
        if (it->m_eBuilding == eBuilding && it->m_bCapturesOwnedTerritory == bCapturesOwnedTiles) {
            m_aCultureBombTriggers.edit().erase(it);
            return;
        }
    }
}
}
namespace GameCore::Player {
inline void Culture::RemoveCultureBombTrigger(DistrictTypes eDistrict, bool bCapturesOwnedTiles) {
    for (auto it = m_aCultureBombTriggers.edit().begin(); it != m_aCultureBombTriggers.edit().end(); ++it) {
        if (it->m_eDistrict == eDistrict && it->m_bCapturesOwnedTerritory == bCapturesOwnedTiles) {
            m_aCultureBombTriggers.edit().erase(it);
            return;
        }
    }
}
}
namespace GameCore::Player {
inline void Culture::RemoveCultureBombTrigger(ImprovementTypes eImprovement, bool bCapturesOwnedTiles) {
    for (auto it = m_aCultureBombTriggers.edit().begin(); it != m_aCultureBombTriggers.edit().end(); ++it) {
        if (it->m_eImprovement == eImprovement && it->m_bCapturesOwnedTerritory == bCapturesOwnedTiles) {
            m_aCultureBombTriggers.edit().erase(it);
            return;
        }
    }
}
}
namespace GameCore::Player {
inline void Culture::SetGreatWorkObjectTourismModifier(GreatWorkObjectTypes eGreatWorkObjectType, int iMod) {
    if (eGreatWorkObjectType == GreatWorkObjectTypes(-1)) return;
    for (auto& row : m_aGreatWorkObjectTourismModifiers.edit()) {
        if (row.m_eGreatWorkObjectType == eGreatWorkObjectType) {
            row.m_iTourismMod = iMod;
            return;
        }
    }
}
}
namespace GameCore::Player {
inline bool Culture::CanFillAllPolicySlots() const {
    struct PolicySlotFillInfo {
        GameCore::GovernmentSlotTypes eSlotType;
        bool bAllowsAnyPolicy;
        int iNumSlots;
        int iNumUnlocked;
    };

    eastl::fixed_vector<PolicySlotFillInfo, 6, true, eastl::allocator> fillInfos;
    const auto& governmentSlots = GameCore::Definitions::GetGovernmentSlotDefinitions();
    for (const auto* slotInfo : governmentSlots) {
        if (!slotInfo) continue;
        PolicySlotFillInfo fillInfo;
        fillInfo.eSlotType = static_cast<GameCore::GovernmentSlotTypes>(
            slotInfo->GetCollectionIndex());
        fillInfo.bAllowsAnyPolicy = slotInfo->IsAllowsAnyPolicy();
        fillInfo.iNumSlots = GetNumPolicySlotsSpecificType(fillInfo.eSlotType);
        fillInfo.iNumUnlocked = GetNumPoliciesUnlockedOfType(fillInfo.eSlotType);
        fillInfos.push_back(fillInfo);
    }

    auto fillInfo = fillInfos.begin();
    const auto fillInfoEnd = fillInfos.end();
    for (; fillInfo != fillInfoEnd; ++fillInfo) {
        auto& currentInfo = *fillInfo;
        if (currentInfo.bAllowsAnyPolicy || currentInfo.iNumSlots <= 0) continue;
        int iNumToAssign = currentInfo.iNumSlots;
        if (currentInfo.iNumUnlocked < iNumToAssign)
            iNumToAssign = currentInfo.iNumUnlocked;
        currentInfo.iNumUnlocked -= iNumToAssign;
        currentInfo.iNumSlots -= iNumToAssign;
    }
    for (auto& fillInfo : fillInfos) {
        if (!fillInfo.bAllowsAnyPolicy || fillInfo.iNumSlots <= 0) continue;
        for (auto& availableInfo : fillInfos) {
            const int iNumToAssign = std::min(fillInfo.iNumSlots, availableInfo.iNumUnlocked);
            availableInfo.iNumUnlocked -= iNumToAssign;
            fillInfo.iNumSlots -= iNumToAssign;
            if (fillInfo.iNumSlots == 0) break;
        }
    }
    for (const auto& fillInfo : fillInfos)
        if (fillInfo.iNumSlots > 0) return false;
    return true;
}
}
namespace GameCore::Player {
inline bool Culture::HasGreatWork(GameCore::GreatWorkListIndex iIndex,
        GameCore::Player::CityID* pCityId, GameCore::BuildingTypes* pBuilding, int* pSlot) const {
    const auto& cities = GetPlayer().GetCities();
    for (auto city = cities.Begin(); city != cities.End(); ++city) {
        if (city->GetBuildings().IsInCity(iIndex)) {
            if (pCityId) {
                *pCityId = city->GetComponentID();
                if (pBuilding) {
                    for (const auto& building : city->GetBuildings().GetGreatWorkBuildings()) {
                        for (uint i = 0; i < building.m_kSlots.size(); ++i) {
                            if (building.m_kSlots[i].m_eGreatWorkIndex == iIndex) {
                                *pBuilding = building.m_eBuilding;
                                if (pSlot) *pSlot = static_cast<int>(i);
                                return true;
                            }
                        }
                    }
                }
            }
            return true;
        }
    }
    return false;
}
}
namespace GameCore::Player {
inline GameCore::Player::GovernmentSlot Culture::GetAppropriatePreviousGovernmentPolicy(
        GameCore::GovernmentSlotTypes eDesiredGovSlotType) {
    GameCore::Player::GovernmentSlot kSlot;
    kSlot.m_eSlotType = eDesiredGovSlotType;
    kSlot.m_ePolicyType = GameCore::PolicyTypes(-1);
    for (int iSlot = 0; iSlot < static_cast<int>(m_aPreviousGovernmentPolicies.get().size()); ++iSlot) {
        GameCore::Player::GovernmentSlot& govSlot = m_aPreviousGovernmentPolicies.edit()[iSlot];
        if (govSlot.m_eSlotType != eDesiredGovSlotType || govSlot.m_ePolicyType == GameCore::PolicyTypes(-1)) continue;
        const auto* policy = GameCore::Definitions::GetPolicyDefinitions().At(
            static_cast<unsigned int>(govSlot.m_ePolicyType));
        if (!policy) continue;
        const auto ePolicy = govSlot.m_ePolicyType;
        kSlot.m_ePolicyType = ePolicy;
        m_abPolicyIsInPlace.edit()[static_cast<int>(ePolicy)] = true;
        govSlot.m_eSlotType = GameCore::GovernmentSlotTypes(-1);
        govSlot.m_ePolicyType = GameCore::PolicyTypes(-1);
        break;
    }
    return kSlot;
}
}
namespace GameCore::Player {
inline int Culture::GetTurnsLeft(CivicTypes eCivic) const {
    return GetTurnsLeft(eCivic, GetCultureYield());
}
}
