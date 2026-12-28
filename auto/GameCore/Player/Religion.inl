#pragma once
#include "GameCore/Player/Religion.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Religion.inl"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Game/Religion.hpp"
#include "FixedPointT.inl"
#include "c6elems.hpp"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Player/ComponentID.inl"
#include "RecycledIDContainer.inl"
#include "GameCore/Player/Techs.hpp"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/PlotCoordOperations.inl"
#include "Types/Vector.inl"
#include "GameCore/Game/Signals.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameAttribute.inl"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/CityReligiousPressure.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/BeliefClass.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Requirements/Results.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "AutoVariable/Functions.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "String/BasicT.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"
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
inline bool Religion::GetEnableWallAttackWholeGameSameReligionPromotionClass(
    GameCore::UnitPromotionClassTypes ePromotionClass) const {
    const int iIndex = static_cast<int>(GameCore::Types::GetIndex(ePromotionClass));
    const int iSize = static_cast<int>(m_aiEnableWallAttackWholeGameSameReligionPromotionClass.get().size());
    if (iIndex == -1 || iSize <= iIndex) return false;
    return m_aiEnableWallAttackWholeGameSameReligionPromotionClass.get()[static_cast<uint>(iIndex)] > 0;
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
