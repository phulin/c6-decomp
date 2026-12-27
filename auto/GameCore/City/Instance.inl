#pragma once
#include "GameCore/City/Instance.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/Rules/Districts/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Economic/Shared/Instance.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Player/Trade.hpp"
#include "FAutoArchive.hpp"
namespace GameCore::City {
inline const GameCore::City::Citizens & Instance::GetCitizens() const {
    return m_kCitizens.get();
}
}
namespace GameCore::City {
inline GameCore::AI::CityBuild & Instance::EditCityBuildAI() {
    return *m_pCityBuildAI;
}
}
namespace GameCore::City {
inline bool Instance::HasCityBuildAI() const {
    return m_pCityBuildAI != nullptr;
}
}
namespace GameCore::City {
inline bool Instance::IsCapital() const {
    return m_bCapital.get();
}
}
namespace GameCore::City {
inline int Instance::GetLastBarbarianInvasionTurn() const {
    return m_iLastBarbarianInvasionTurn.get();
}
}
namespace GameCore::City {
inline void Instance::SetLastBarbarianInvasionTurn(int iNewValue) {
    m_iLastBarbarianInvasionTurn = iNewValue;
}
}
namespace GameCore::City {
inline int Instance::GetYieldModifier(GameCore::YieldTypes eYield) const {
    return m_aYieldModifiers.get()[int(eYield)];
}
}
namespace GameCore::City {
inline void Instance::ChangeUnitProductionBonus(int iValue) {
    m_iProductionUnitChanges.edit() += iValue;
}
}
namespace GameCore::City {
inline void Instance::ChangeBuildingProductionBonus(int iValue) {
    m_iProductionBuildingChanges.edit() += iValue;
}
}
namespace GameCore::City {
inline void Instance::ChangeDistrictProductionBonus(int iValue) {
    m_iProductionDistrictChanges.edit() += iValue;
}
}
namespace GameCore::City {
inline void Instance::ChangeHousingPerDistrict(int iDelta) {
    m_iHousingPerDistrict.edit() += iDelta;
}
}
namespace GameCore::City {
inline int Instance::GetHousingPerDistrict() const {
    return m_iHousingPerDistrict.get();
}
}
namespace GameCore::City {
inline void Instance::ChangeYieldPerDistrict(GameCore::YieldTypes eYield, int iDelta) {
    m_aYieldPerDistrict.edit()[int(eYield)] += iDelta;
}
}
namespace GameCore::City {
inline void Instance::ChangeExtraYieldPerPopulation(GameCore::YieldTypes eYield, GameCore::FixedPoint iDelta) {
    m_aExtraYieldPerPopulation.edit()[int(eYield)] += iDelta;
}
}
namespace GameCore::City {
inline void Instance::ChangeMaxUnitLevel(int iDelta) {
    m_iMaxUnitLevel = m_iMaxUnitLevel.get() + iDelta;
}
}
namespace GameCore::City {
inline void Instance::ChangeWonderGrantEnvoys(int iDelta) {
    m_iWonderEnvoy = m_iWonderEnvoy.get() + iDelta;
}
}
namespace GameCore::City {
inline int Instance::GetWonderGrantEnvoys() const {
    return m_iWonderEnvoy.get();
}
}
namespace GameCore::City {
inline void Instance::ChangeYieldPerUnitComplete(GameCore::YieldTypes eYield, int iDelta) {
    m_aYieldPerUnitComplete.edit()[int(eYield)] += iDelta;
}
}
namespace GameCore::City {
inline int Instance::GetYieldPerUnitComplete(GameCore::YieldTypes eYield) {
    return m_aYieldPerUnitComplete.get()[int(eYield)];
}
}
namespace GameCore::City {
inline void Instance::ChangeYieldPerBuildingComplete(GameCore::YieldTypes eYield, int iDelta) {
    m_aYieldPerBuildingComplete.edit()[int(eYield)] += iDelta;
}
}
namespace GameCore::City {
inline int Instance::GetYieldPerBuildingComplete(GameCore::YieldTypes eYield) {
    return m_aYieldPerBuildingComplete.get()[int(eYield)];
}
}
namespace GameCore::City {
inline void Instance::ChangeYieldPerWonderComplete(GameCore::YieldTypes eYield, int iDelta) {
    m_aYieldPerWonderComplete.edit()[int(eYield)] += iDelta;
}
}
namespace GameCore::City {
inline int Instance::GetYieldPerWonderComplete(GameCore::YieldTypes eYield) {
    return m_aYieldPerWonderComplete.get()[int(eYield)];
}
}
namespace GameCore::City {
inline void Instance::ChangeYieldModifierFromFaithCity(GameCore::YieldTypes eYield, int iDelta) {
    m_aYieldModifierFromFaithCity.edit()[int(eYield)] += iDelta;
}
}
namespace GameCore::City {
inline int Instance::GetYieldModifierFromFaithCity(GameCore::YieldTypes eYield) const {
    return m_aYieldModifierFromFaithCity.get()[int(eYield)];
}
}
namespace GameCore::City {
inline void Instance::ChangeAttacksPerTurn(int iDelta) {
    m_iAttacksPerTurn = m_iAttacksPerTurn.get() + iDelta;
}
}
namespace GameCore::City {
inline int Instance::GetAttacksPerTurn() const {
    return m_iAttacksPerTurn.get();
}
}
namespace GameCore::City {
inline void Instance::ChangeGreatPersonPointBonusPercent(int iDelta) {
    m_iGreatPersonPointBonusPercent = m_iGreatPersonPointBonusPercent.get() + iDelta;
}
}
namespace GameCore::City {
inline int Instance::GetGreatPersonPointBonusPercent() const {
    return m_iGreatPersonPointBonusPercent.get();
}
}
namespace GameCore::City {
inline void Instance::SetSettlerConsumePop(bool bConsume) {
    m_bSettlerConsumePop = bConsume;
}
}
namespace GameCore::City {
inline bool Instance::GetSettlerConsumePop() const {
    return m_bSettlerConsumePop.get();
}
}
namespace GameCore::City {
inline void Instance::ChangeYieldPerFlood(GameCore::YieldTypes eYield, int iDelta) {
    m_aYieldPerFlood.edit()[int(eYield)] += iDelta;
}
}
namespace GameCore::City {
inline int Instance::GetYieldPerFlood(GameCore::YieldTypes eYield) const {
    return m_aYieldPerFlood.get()[int(eYield)];
}
}
namespace GameCore::City {
inline void Instance::ChangeEspionageDefenseBonus(int iDelta) {
    m_iEspionageDefenseBonus = m_iEspionageDefenseBonus.get() + iDelta;
}
}
namespace GameCore::City {
inline int Instance::GetEspionageDefenseBonus() const {
    return m_iEspionageDefenseBonus.get();
}
}
namespace GameCore::City {
inline void Instance::ChangePopulationUnitCreated(int iDelta, GameCore::UnitTypes eUnit) {
    m_aPopulationChangeOnCreation.edit()[int(eUnit)] += iDelta;
}
}
namespace GameCore::City {
inline void Instance::ChangeYieldPerTerrainClassCities(GameCore::YieldTypes eYield, int iDelta) {
    m_aYieldPerTerrainClassCities.edit()[int(eYield)] += iDelta;
}
}
namespace GameCore::City {
inline void Instance::ChangeYieldChangesBonusWithPowerModifier(GameCore::YieldTypes eYield, int iDelta) {
    m_aYieldChangeBonusWithPowerModifier.edit()[int(eYield)] += iDelta;
}
}
namespace GameCore::City {
inline int Instance::GetYieldChangesBonusWithPowerModifier(GameCore::YieldTypes eYield) const {
    return m_aYieldChangeBonusWithPowerModifier.get()[int(eYield)];
}
}
namespace GameCore::City {
inline void Instance::SetPreventBypassOuterDefenses() {
    ++m_iPreventBypassOuterDefenses.edit();
}
}
namespace GameCore::City {
inline void Instance::RemovePreventBypassOuterDefenses() {
    --m_iPreventBypassOuterDefenses.edit();
}
}
namespace GameCore::City {
inline void Instance::SetPreventMeleeAttackOuterDefenses() {
    ++m_iPreventMeleeAttackOuterDefenses.edit();
}
}
namespace GameCore::City {
inline void Instance::RemovePreventMeleeAttackOuterDefenses() {
    --m_iPreventMeleeAttackOuterDefenses.edit();
}
}
namespace GameCore::City {
inline const GameCore::City::Districts & Instance::GetDistricts() const {
    return m_kDistricts.get();
}
}
namespace GameCore::City {
inline const GameCore::City::Culture & Instance::GetCulture() const {
    return m_kCulture.get();
}
}
namespace GameCore::City {
inline const GameCore::City::Gold & Instance::GetGold() const {
    return m_kGold.get();
}
}
namespace GameCore::City {
inline const GameCore::City::Growth & Instance::GetGrowth() const {
    return m_kGrowth.get();
}
}
namespace GameCore::City {
inline const GameCore::City::BuildQueue & Instance::GetBuildQueue() const {
    return m_kBuildQueue.get();
}
}
namespace GameCore::City {
inline const GameCore::City::Combat & Instance::GetCombat() const {
    return m_kCombat.get();
}
}
namespace GameCore::City {
inline const GameCore::City::Trade & Instance::GetTrade() const {
    return m_kTrade.get();
}
}
namespace GameCore::City {
inline const GameCore::City::Power & Instance::GetPower() const {
    return m_kPower.get();
}
}
namespace GameCore::City {
inline void Instance::SetCityBuildAI(GameCore::AI::CityBuild * ai) {
    m_pCityBuildAI = ai;
}
}
namespace GameCore::City {
inline GameCore::IDType Instance::GetAiController() const {
    return m_aiController.get();
}
}
namespace GameCore::City {
inline void Instance::SetAiController(GameCore::IDType controller) {
    m_aiController = controller;
}
}
namespace GameCore::City {
inline FAutoArchive & Instance::GetAutoArchive() {
    return m_syncArchive;
}
}
namespace GameCore::City {
inline bool Instance::HasDistrict() const {
    return m_kDistricts.get().GetDistrictAt(m_kLocation.get()) != nullptr;
}
}
inline GameCore::PlayerTypes GameCore::City::Instance::GetOwnerBeforeOccupation() const { return m_eOwnerBeforeOccupation.get(); }
inline bool GameCore::City::Instance::IsOriginalCapital() const { return m_bOriginalCapital.get(); }
inline GameCore::CityTransferTypes GameCore::City::Instance::GetLastTransferType() const { return m_eLastTransferType.get(); }
inline GameCore::PlayerTypes GameCore::City::Instance::GetJustConqueredFrom() const { return m_eJustConqueredFrom.get(); }
inline GameCore::PlayerTypes GameCore::City::Instance::GetJustRebelledFrom() const { return m_eJustRebelledFrom.get(); }
inline bool GameCore::City::Instance::IsTransferring() const { return m_bTransferring.get(); }
inline bool GameCore::City::Instance::GetProjectProduction() { return m_bProjectProduction.get(); }
namespace GameCore::City {
inline int Instance::GetPopulationUnitCreated(GameCore::UnitTypes eUnit) const {
    return m_aPopulationChangeOnCreation.get()[int(eUnit)];
}
}
namespace GameCore::City {
inline void Instance::SetJustConqueredFrom(GameCore::PlayerTypes eNewValue) {
    m_eJustConqueredFrom = eNewValue;
}
}
namespace GameCore::City {
inline void Instance::SetOwnerBeforeOccupation(GameCore::PlayerTypes ePreviousOwner) {
    m_eOwnerBeforeOccupation = ePreviousOwner;
}
}
namespace GameCore::City {
inline void Instance::SetJustRebelledFrom(GameCore::PlayerTypes eNewValue) {
    m_eJustRebelledFrom = eNewValue;
}
}
namespace GameCore::City {
inline void Instance::SetLiberator(GameCore::PlayerTypes eLiberator) {
    m_eLiberator = eLiberator;
}
}
namespace GameCore::City {
inline void Instance::SetLastTransferType(GameCore::CityTransferTypes eNewValue) {
    m_eLastTransferType = eNewValue;
}
}
namespace GameCore::City {
inline void Instance::SetProjectProduction(bool bChange) {
    m_bProjectProduction = bChange;
}
}
namespace GameCore::City {
inline void Instance::SetLastWarmongerPenalty(GameCore::PlayerTypes ePlayer, int iNewValue) {
    m_iLastWarmongerPenalty.edit()[int(ePlayer)] = iNewValue;
}
}
namespace GameCore::City {
inline int Instance::GetLastWarmongerPenalty(GameCore::PlayerTypes ePlayer) const {
    return m_iLastWarmongerPenalty.get()[int(ePlayer)];
}
}
