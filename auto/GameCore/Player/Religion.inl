#pragma once
#include "GameCore/Player/Religion.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Religion.inl"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Game/Religion.hpp"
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
    m_iFaithPerPeacefulReligionFounder = m_iFaithPerPeacefulReligionFounder.get() + iValue;
}
}
namespace GameCore::Player {
inline void Religion::SetFounderBeliefOfMajorityReligion(bool bNewValue) {
    m_bFounderBeliefOfMajorityReligion = bNewValue;
}
}
namespace GameCore::Player {
inline void Religion::ChangeFaithFromDispersal(int iChange) {
    m_iFaithFromDispersal = m_iFaithFromDispersal.get() + iChange;
}
}
namespace GameCore::Player {
inline void Religion::ChangeReligionBuildingDiscount(int iDelta) {
    m_iReligionBuildingDiscount = m_iReligionBuildingDiscount.get() + iDelta;
}
}
namespace GameCore::Player {
inline void Religion::ChangeCombatLoss(int iChange) {
    m_iCombatLoss = m_iCombatLoss.get() + iChange;
}
}
namespace GameCore::Player {
inline void Religion::ChangeSpreadDistance(int iChange) {
    m_iSpreadDistance = m_iSpreadDistance.get() + iChange;
}
}
namespace GameCore::Player {
inline void Religion::ChangeEnableWallAttackWholeGameSameReligion(int iDelta) {
    m_aiEnableWallAttackWholeGameSameReligion.edit() += iDelta;
}
}
namespace GameCore::Player {
inline void Religion::ChangeFaithHarvestModifier(int iChange) {
    m_iAddFaithHarvestModifier = m_iAddFaithHarvestModifier.get() + iChange;
}
}
namespace GameCore::Player {
inline void Religion::ChangeFaithChopModifier(int iChange) {
    m_iAddFaithChopModifier = m_iAddFaithChopModifier.get() + iChange;
}
}
namespace GameCore::Player {
inline void Religion::ChangeReligiousPressurePerGreatPersonActivated(int iDelta) {
    m_iReligiousPressurePerGreatPersonActivated.edit() += iDelta;
}
}
namespace GameCore::Player {
inline void Religion::SetNaturalWonderRelic(int iChange) {
    m_iNaturalWonderRelic = m_iNaturalWonderRelic.get() + iChange;
}
}
namespace GameCore::Player {
inline void Religion::SetStartInquisitionCharges(int iNewValue) {
    m_iStartInquisitionCharges = iNewValue;
}
}
namespace GameCore::Player {
inline void Religion::ChangeSpreadTradeRoutePressureDestinationModifier(int iDelta) {
    m_iSpreadTradeRoutePressureDestinationModifier = m_iSpreadTradeRoutePressureDestinationModifier.get() + iDelta;
}
}
namespace GameCore::Player {
inline void Religion::ChangeSpreadTradeRoutePressureOriginModifier(int iDelta) {
    m_iSpreadTradeRoutePressureOriginModifier = m_iSpreadTradeRoutePressureOriginModifier.get() + iDelta;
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
