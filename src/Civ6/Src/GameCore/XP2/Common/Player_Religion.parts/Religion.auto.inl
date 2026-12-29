#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BeliefClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"
namespace GameCore::Player {
inline GameCore::FixedPoint Religion::GetFaithBalance() const {
    return m_xFaithBalance.get();
}
}
namespace GameCore::Player {
inline void Religion::ChangeFaithRateChange(GameCore::FixedPoint xDelta) {
    SetFaithRateChange(GetFaithRateChange() + xDelta);
}
}
namespace GameCore::Player {
inline void Religion::CreateRelic(GameCore::PlotCoord kLocation, GameCore::RelicSource eRelicSource) {
    GameCore::BuildingTypes eBuilding = GameCore::BuildingTypes(-1);
    int iSlot = -1;
    GameCore::City::Instance* pkCity = GetNearestRelicSlot(kLocation, eBuilding, iSlot);
    if (!pkCity) return;
    const GameCore::GreatWorkTypes eGreatWork =
        GameCore::Game::Culture::Edit().AddRelic(pkCity, eBuilding, iSlot, eRelicSource);
    if (eGreatWork == GameCore::GreatWorkTypes(-1)) return;
    GameCore::Player::UnitID kPlayerID(m_pPlayer->GetID(), uint(-1));
    const GameCore::GreatWorkListIndex iWork = pkCity->GetBuildings().GetGreatWorkInSlot(eBuilding, iSlot);
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0x1a71e9f0u), kPlayerID, pkCity->GetLocation(), static_cast<int>(eBuilding),
        static_cast<int>(iWork));
}
}
namespace GameCore::Player {
inline bool Religion::GainsFounderBeliefOfMajorityReligion() const {
    return m_bFounderBeliefOfMajorityReligion.get();
}
}
namespace GameCore::Player {
inline int Religion::GetNumBeliefsEarned() const {
    return m_iNumBeliefsEarned.get();
}
}
namespace GameCore::Player {
inline void Religion::ChangeFaithPerPeacefulReligionFounder(int iValue) {
    m_iFaithPerPeacefulReligionFounder += iValue;
}
}
namespace GameCore::Player {
inline void Religion::SetFounderBeliefOfMajorityReligion(bool bNewValue) {
    m_bFounderBeliefOfMajorityReligion = bNewValue;
}
}
namespace GameCore::Player {
inline void Religion::ChangeFaithFromDispersal(int iChange) {
    m_iFaithFromDispersal += iChange;
}
}
namespace GameCore::Player {
inline void Religion::ChangeReligionBuildingDiscount(int iDelta) {
    m_iReligionBuildingDiscount += iDelta;
}
}
namespace GameCore::Player {
inline void Religion::ChangeCombatLoss(int iChange) {
    m_iCombatLoss += iChange;
}
}
namespace GameCore::Player {
inline void Religion::ChangeSpreadDistance(int iChange) {
    m_iSpreadDistance += iChange;
}
}
namespace GameCore::Player {
inline void Religion::ChangeEnableWallAttackWholeGameSameReligion(int iDelta) {
    m_aiEnableWallAttackWholeGameSameReligion.edit() += iDelta;
}
}
namespace GameCore::Player {
inline void Religion::ChangeFaithHarvestModifier(int iChange) {
    m_iAddFaithHarvestModifier += iChange;
}
}
namespace GameCore::Player {
inline void Religion::ChangeFaithChopModifier(int iChange) {
    m_iAddFaithChopModifier += iChange;
}
}
namespace GameCore::Player {
inline void Religion::ChangeReligiousPressurePerGreatPersonActivated(int iDelta) {
    m_iReligiousPressurePerGreatPersonActivated.edit() += iDelta;
}
}
namespace GameCore::Player {
inline void Religion::SetNaturalWonderRelic(int iChange) {
    m_iNaturalWonderRelic += iChange;
}
}
namespace GameCore::Player {
inline void Religion::SetStartInquisitionCharges(int iNewValue) {
    m_iStartInquisitionCharges = iNewValue;
}
}
namespace GameCore::Player {
inline void Religion::ChangeSpreadTradeRoutePressureDestinationModifier(int iDelta) {
    m_iSpreadTradeRoutePressureDestinationModifier += iDelta;
}
}
namespace GameCore::Player {
inline void Religion::ChangeSpreadTradeRoutePressureOriginModifier(int iDelta) {
    m_iSpreadTradeRoutePressureOriginModifier += iDelta;
}
}
namespace GameCore::Player {
inline void Religion::ChangeUnitsReligionStrengthByReligion(GameCore::ReligionTypes eReligion, int iDelta) {
    m_aUnitsReligionStrengthByReligion.edit()[static_cast<size_t>(eReligion)] += iDelta;
}
}
namespace GameCore::Player {
inline int Religion::GetFaithFromDispersal() const {
    return m_iFaithFromDispersal.get();
}
}
namespace GameCore::Player {
inline int Religion::GetReligionBuildingDiscount() const {
    return m_iReligionBuildingDiscount.get();
}
}
namespace GameCore::Player {
inline bool Religion::AdoptsAllyFoundedReligions() const {
    return m_bAdoptsAllyFoundedReligions.get() != 0;
}
}
namespace GameCore::Player {
inline bool Religion::TreatAllyCapitalAsHolyCity() const {
    return m_bTreatAllyCapitalAsHolyCity.get() != 0;
}
}
namespace GameCore::Player {
inline bool Religion::TreatHolySitesAsHolyCities() const {
    return m_bTreatHolySitesAsHolyCity.get() != 0;
}
}
namespace GameCore::Player {
inline GameCore::GreatPersonIndividualTypes Religion::GetGreatPersonFounder() const {
    return m_eGreatPersonFounder.get();
}
}
namespace GameCore::Player {
inline int Religion::GetNaturalWonderRelic() const {
    return m_iNaturalWonderRelic.get();
}
}
namespace GameCore::Player {
inline bool Religion::GetEnableWallAttackWholeGameSameReligion() const {
    return m_aiEnableWallAttackWholeGameSameReligion.get() > 0;
}
}
namespace GameCore::Player {
inline int Religion::GetSpreadTradeRoutePressureOriginModifier() const {
    return m_iSpreadTradeRoutePressureOriginModifier.get();
}
}
namespace GameCore::Player {
inline int Religion::GetSpreadTradeRoutePressureDestinationModifier() const {
    return m_iSpreadTradeRoutePressureDestinationModifier.get();
}
}
namespace GameCore::Player {
inline int Religion::GetFaithHarvestModifier() const {
    return m_iAddFaithHarvestModifier.get();
}
}
namespace GameCore::Player {
inline int Religion::GetStartInquisitionCharges() const {
    return m_iStartInquisitionCharges.get();
}
}
namespace GameCore::Player {
inline void Religion::ChangeEnableWallAttackWholeGameSameReligionPromotionClass(int iDelta, GameCore::UnitPromotionClassTypes ePromotionClass) {
    m_aiEnableWallAttackWholeGameSameReligionPromotionClass.edit()[uint(ePromotionClass)] += iDelta;
}
}
namespace GameCore::Player {
inline GameCore::Player::Instance & Religion::EditPlayer() {
    return *m_pPlayer;
}
}
namespace GameCore::Player {
inline GameCore::FixedPoint Religion::GetFaithRateChange() const {
    return m_xFaithRateChange.get();
}
}
namespace GameCore::Player {
inline bool Religion::CanAffordPlot(uint uiCityID, GameCore::PlotCoord & location) const {
    return false;
}
}
namespace GameCore::Player {
inline int Religion::GetReligiousPressurePerGreatPersonActivated() {
    return m_iReligiousPressurePerGreatPersonActivated.get();
}
}
namespace GameCore::Player {
inline int Religion::GetSpreadDistance() const {
    return m_iSpreadDistance.get();
}
}
namespace GameCore::Player {
inline int Religion::GetCombatLoss() const {
    return m_iCombatLoss.get();
}
}
