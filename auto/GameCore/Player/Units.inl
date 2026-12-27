#pragma once
#include "GameCore/Player/Units.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Units.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Combat/Instance.hpp"
#include "RecycledIDContainer.inl"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Rules/Improvements/Instance.hpp"
namespace GameCore::Player {
inline void Units::AddEmbarkUnitPass(UnitTypes eUnit) {
    if (eUnit != UnitTypes(-1)) m_aUnitEmbarkationPass.edit().push_back(eUnit);
}
}
namespace GameCore::Player {
inline bool Units::FindFreePass(UnitTypes eUnit) const {
    const auto& entries = m_aUnitFreePass.get();
    for (auto it = entries.begin(); it != entries.end(); ++it) {
        if (*it == eUnit) return true;
    }
    return false;
}
}
namespace GameCore::Player {
inline bool Units::HasEmbarkUnitPass(UnitTypes eUnit) const {
    for (auto type : m_aUnitEmbarkationPass.get()) {
        if (type == eUnit) return true;
    }
    return false;
}
}
namespace GameCore::Player {
inline RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::iterator Units::begin() {
    return m_kUnits.begin();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::iterator Units::end() {
    return m_kUnits.end();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::const_iterator Units::begin() const {
    return m_kUnits.begin();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::const_iterator Units::end() const {
    return m_kUnits.end();
}
}
namespace GameCore::Player {
inline void Units::ChangeExtraSpreadCharges(int iChange) {
    m_iExtraSpreadCharges = m_iExtraSpreadCharges.get() + iChange;
}
}
inline bool GameCore::Player::Units::IsSettlingDisabled() const { return m_bNoSettlingCities.get(); }
inline bool GameCore::Player::Units::IsNoForeignHeal() const { return m_bNoForeignHeal.get(); }
inline bool GameCore::Player::Units::IsNoNeutralHeal() const { return m_bNoNeutralHeal.get(); }
inline GameCore::YieldTypes GameCore::Player::Units::GetBannedProductionYield() const { return m_eBannedProductionYield.get(); }
inline GameCore::YieldTypes GameCore::Player::Units::GetFavoredProductionYield() const { return m_eFavoredProductionYield.get(); }
inline int GameCore::Player::Units::GetEmbarkedMovementModifier() const { return m_iEmbarkedMovementModifier.get(); }
inline int GameCore::Player::Units::GetRockBandAlbumSalesModifier() const { return m_iRockBandAlbumSalesModifier.get(); }
namespace GameCore::Player {
inline uint Units::GetCount() const {
    return m_kUnits.Size();
}
}
namespace GameCore::Player {
inline void Units::SetNoForeignHeal(bool bNewValue) {
    m_bNoForeignHeal = bNewValue;
}
}
namespace GameCore::Player {
inline void Units::SetNoNeutralHeal(bool bNewValue) {
    m_bNoNeutralHeal = bNewValue;
}
}
namespace GameCore::Player {
inline void Units::SetSettlingDisabled(bool bNewValue) {
    m_bNoSettlingCities = bNewValue;
}
}
namespace GameCore::Player {
inline void Units::SetFavoredProductionYield(YieldTypes eNewYield) {
    m_eFavoredProductionYield = eNewYield;
}
}
namespace GameCore::Player {
inline void Units::SetBuildDisabled(UnitTypes eUnit, bool bNewValue) {
    m_bUnitBuildDisabled.edit()[static_cast<int>(eUnit)] = bNewValue;
}
}
namespace GameCore::Player {
inline FixedPoint Units::GetFavoredProductionYieldModifier() const {
    return m_xFavoredProductionModifier.get();
}
}
namespace GameCore::Player {
inline FixedPoint Units::GetUpgradeCostModifier() const {
    return m_xUpgradeCostModifier.get();
}
}
namespace GameCore::Player {
inline bool Units::IsUpgradeMilitaryFormationOnCityConquest() const {
    return m_iUpgradeMilitaryFormationOnCityConquestCount.get() > 0;
}
}
namespace GameCore::Player {
inline FixedPoint Units::GetUnitProductionMultiplier(UnitTypes eUnit) const {
    return m_axUnitProductionMultiplier.get()[static_cast<int>(eUnit)];
}
}
namespace GameCore::Player {
inline int Units::GetExtraUnitCopy(UnitTypes eUnit) const {
    return m_aiExtraUnitCopy.get()[static_cast<int>(eUnit)];
}
}
namespace GameCore::Player {
inline bool Units::GetEnableWallAttackWholeGamePromotionClass(UnitPromotionClassTypes ePromotionClass) const {
    return m_aiEnableWallAttackWholeGamePromotionClass.get()[static_cast<int>(ePromotionClass)] > 0;
}
}
namespace GameCore::Player {
inline int Units::GetResourceDemandPerTurn(ResourceTypes eResource) const {
    return m_aiUnitFuelDemands.get()[static_cast<int>(eResource)];
}
}
namespace GameCore::Player {
inline void Units::ChangeExtraUnitCopy(UnitTypes eUnit, int iChange) {
    auto& copies = m_aiExtraUnitCopy.edit()[static_cast<int>(eUnit)];
    copies = static_cast<int>(static_cast<uint>(copies) + iChange);
}
}
namespace GameCore::Player {
inline void Units::ChangeEnableWallAttackWholeGamePromotionClass(UnitPromotionClassTypes ePromotionClass, int iNewValue) {
    auto& count = m_aiEnableWallAttackWholeGamePromotionClass.edit()[static_cast<int>(ePromotionClass)];
    count = static_cast<int>(static_cast<uint>(count) + iNewValue);
}
}
namespace GameCore::Player {
inline void Units::ChangeExtraBuildCharges(UnitTypes eUnit, int iChange) {
    const auto& charges = m_aiExtraBuildCharges.get();
    const int size = static_cast<int>(charges.size());
    const int index = static_cast<int>(eUnit);
    if (index < 0 || index >= size) return;
    const int next = static_cast<int>(static_cast<uint>(charges[index]) + iChange);
    m_aiExtraBuildCharges.edit()[index] = next < 0 ? 0 : next;
}
}
namespace GameCore::Player {
inline RecycledIDContainer<Unit::Instance, 8, 16>::iterator Units::Begin() {
    return m_kUnits.Begin();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<Unit::Instance, 8, 16>::iterator Units::End() {
    return m_kUnits.End();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<Unit::Instance, 8, 16>::const_iterator Units::Begin() const {
    return m_kUnits.Begin();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<Unit::Instance, 8, 16>::const_iterator Units::End() const {
    return m_kUnits.End();
}
}
namespace GameCore::Player {
inline void Units::ChangeEmbarkedMovementModifier(int iDelta) {
    m_iEmbarkedMovementModifier = static_cast<int>(
        static_cast<uint>(m_iEmbarkedMovementModifier.get()) + iDelta);
}
}
namespace GameCore::Player {
inline void Units::ChangeUpgradeMilitaryFormationOnCityConquestCount(int iChange) {
    m_iUpgradeMilitaryFormationOnCityConquestCount = static_cast<int>(
        static_cast<uint>(m_iUpgradeMilitaryFormationOnCityConquestCount.get()) + iChange);
}
}
namespace GameCore::Player {
inline void Units::ChangeRockBandAlbumSalesModifier(int iDelta) {
    m_iRockBandAlbumSalesModifier = static_cast<int>(
        static_cast<uint>(m_iRockBandAlbumSalesModifier.get()) + iDelta);
}
}
namespace GameCore::Player {
inline void Units::ChangeEnableWallAttackWholeGame(int iNewValue) {
    m_iEnableWallAttackWholeGame = static_cast<int>(
        static_cast<uint>(m_iEnableWallAttackWholeGame.get()) + iNewValue);
}
}
namespace GameCore::Player {
inline UnitTypes Units::GetBuildUnit(UnitTypes eUnit) const {
    const int index = static_cast<int>(eUnit);
    return index < 0 ? UnitTypes(-1) : m_unitBuildMap.get()[index];
}
}
namespace GameCore::Player {
inline bool Units::CanEverTrain(UnitTypes eUnit) const {
    const int index = static_cast<int>(eUnit);
    return index >= 0 && m_unitBuildMap.get()[index] == eUnit;
}
}
namespace GameCore::Player {
inline int Units::GetExtraBuildCharges(UnitTypes eUnit) const {
    const auto& charges = m_aiExtraBuildCharges.get();
    const int size = static_cast<int>(charges.size());
    const int index = static_cast<int>(eUnit);
    return index >= 0 && index < size ? charges[index] : 0;
}
}
namespace GameCore::Player {
inline bool Units::IsBuildDisabled(UnitTypes eUnit) const {
    const int index = static_cast<int>(eUnit);
    return index >= 0 ? m_bUnitBuildDisabled.get()[index] : false;
}
}
namespace GameCore::Player {
inline uint Units::GetUnitIDs(Units::UnitIDArray & kIDs) const {
    kIDs.clear();
    if (m_kUnits.Size()) {
        for (auto it = m_kUnits.Begin(); it != m_kUnits.End(); ++it) kIDs.push_back((*it).GetID());
    }
    return kIDs.size();
}
}
