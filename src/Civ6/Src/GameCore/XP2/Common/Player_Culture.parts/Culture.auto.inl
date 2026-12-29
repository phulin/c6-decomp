#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Reconstruction/src/FAutoVariableArithmetic.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.parts/ImprovementTourismSource.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ErasAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "CivTech/Libs/Types/Types_ptr64.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/CultureTourism.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.parts/ImprovementTourismPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ObsoletePolicy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_GovernmentExclusive_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.parts/GreatWorkObjectType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PreviousGovernmentPolicySort.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.parts/Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_SlotCount.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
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
inline void Culture::ChangeCultureRateChange(FixedPoint xDelta) {
    SetCultureRateChange(GetCultureRateChange() + xDelta);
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
inline int Culture::GetTurnsLeft(CivicTypes eCivic) const {
    return GetTurnsLeft(eCivic, GetCultureYield());
}
}
