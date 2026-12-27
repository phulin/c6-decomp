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
    m_iOtherGovernmentIntoleranceModifier = m_iOtherGovernmentIntoleranceModifier.get() + iDelta;
}
}
namespace GameCore::Player {
inline void Culture::ChangeReligiousTourismReduction(int iDelta) {
    m_iReligiousTourismReduction = m_iReligiousTourismReduction.get() + iDelta;
}
}
namespace GameCore::Player {
inline void Culture::ChangeExtraTradeRouteTourismModifier(int iDelta) {
    m_iExtraTradeRouteTourismModifier = m_iExtraTradeRouteTourismModifier.get() + iDelta;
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
    m_iOverallTourismReduction = m_iOverallTourismReduction.get() + iDelta;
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
