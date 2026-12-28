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
    m_iMaxUnitLevel += iDelta;
}
}
namespace GameCore::City {
inline void Instance::ChangeWonderGrantEnvoys(int iDelta) {
    m_iWonderEnvoy += iDelta;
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
    m_iAttacksPerTurn += iDelta;
}
}
namespace GameCore::City {
inline int Instance::GetAttacksPerTurn() const {
    return m_iAttacksPerTurn.get();
}
}
namespace GameCore::City {
inline void Instance::ChangeGreatPersonPointBonusPercent(int iDelta) {
    m_iGreatPersonPointBonusPercent += iDelta;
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
    m_iEspionageDefenseBonus += iDelta;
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
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Game/Signals.hpp"
#include "FAutoArchivePriority.inl"
#include "c6elems.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/Optional.inl"
#include "GameCore/InvalidID.hpp"
#include "GameCore/AI/CityManager.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Types/Functions.hpp"
#include "FixedPointT.inl"
#include "GameCore/CachedValue.inl"
#include "Types/Vector.inl"
#include "Types/StaticArray.inl"
#include "GameCore/IndexList.inl"
#include "GameCore/ParentPtr.inl"
#include "String/BasicT.inl"
#include "GameCore/Rules/Districts/Functions.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Improvements.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/Building.inl"
#include "GameCore/Definition/BuildingRegionalRange.inl"
#include "GameCore/Definition/Building_YieldPerEra.hpp"
#include "GameCore/Definition/Building_YieldChange.hpp"
#include "GameCore/Definition/Building_YieldChangeBonusWithPower.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_YieldsOutsideTerritory.hpp"
#include "GameCore/Definition/LoyaltyLevel.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuilding.inl"
#include "GameCore/Definition/BuildingExclusions.inl"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Governor/InstanceEstablished.inl"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Functions.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "AutoVariableString.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "FAutoVariableDestructor.inl"
#include "FAutoVariableConstructor.inl"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/City/InstanceCulturalIdentity.inl"
#include "GameCore/City/InstanceYieldAccess.inl"
#include "GameCore/City/InstanceLiberator.inl"
#include "GameCore/City/Population.inl"
#include "Data/TypedVariantMap.hpp"
#include "Data/VariantMap.hpp"
#include "GameAttribute.inl"
#include "GameAttributeModifier.inl"
#include "TrackedValueShrinkToFit.inl"
#include "GameCore/City/Religion.inl"
#include "GameCore/Player/ReligionAccess.inl"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/IInitializationParameters.hpp"
#include "GameCore/City/InitializationParameters.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Rules/Placement/ExpelOptions.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/FoundCity.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/Validation.hpp"
#include "TrackedValue.hpp"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "AutoVariableBodies.hpp"
namespace GameCore::City {
inline GameCore::FixedPoint Instance::GetExtraYieldPerPopulation(GameCore::YieldTypes eYield) const {
    return m_aExtraYieldPerPopulation.get()[int(eYield)];
}
}
namespace GameCore::City {
inline bool Instance::IsStateLocked() const {
    return Game::GetInstance().IsGameStateLocked();
}
}
namespace GameCore::City {
inline int Instance::GetUnitProductionBonus() const {
    return m_iProductionUnitChanges.get();
}
}
namespace GameCore::City {
inline int Instance::GetBuildingProductionBonus() const {
    return m_iProductionBuildingChanges.get();
}
}
namespace GameCore::City {
inline int Instance::GetDistrictProductionBonus() const {
    return m_iProductionDistrictChanges.get();
}
}
namespace GameCore::City {
inline void Instance::UnsubscribeFromSignals() {
    if (!Context::Globals::GetGame()) return;
    m_kOnPlayerGaveInfluenceTokenHandle.Unsubscribe();
    m_kOnGreatPersonActivatedHandle.Unsubscribe();
    m_kOnBuildingConstructedHandle.Unsubscribe();
}
}
namespace GameCore::City {
inline GameCore::FixedPoint Instance::GetYieldFromIncomingTradeRoutes(GameCore::YieldTypes eYield) const {
    return GameCore::Trade::Manager::Get().CalculateYieldFromIncomingRoutes(GetComponentID(), eYield);
}
}
namespace GameCore::City {
inline void Instance::SetTurnCityFounded(int iNewTurn) {
    m_iTurnCityFounded = iNewTurn;
}
}
namespace GameCore::City {
inline GameCore::FixedPoint Instance::GetYieldModifierPerGovernorTitle(GameCore::YieldTypes eYield) const {
    return m_aYieldModifiersPerGovernorTitle.get()[int(eYield)];
}
}
namespace GameCore::City {
inline void Instance::SetYieldModifier(GameCore::YieldTypes eYield, int iValue) {
    m_aYieldModifiers.edit()[int(eYield)] = iValue;
    Reporting::Event::Send(0xef1e2348, GetComponentID(), int(eYield));
}
}
namespace GameCore::City {
inline void Instance::SetFollowerYieldModifier(GameCore::YieldTypes eYield, int iValue) {
    m_aFollowerYieldModifiers.edit()[int(eYield)] = iValue;
    Reporting::Event::Send(0xef1e2348, GetComponentID(), int(eYield));
}
}
namespace GameCore::City {
inline void Instance::SetYieldModifierPerGovernorTitle(GameCore::YieldTypes eYield, GameCore::FixedPoint xValue) {
    m_aYieldModifiersPerGovernorTitle.edit()[int(eYield)] = xValue;
    Reporting::Event::Send(0xef1e2348, GetComponentID(), int(eYield));
}
}
namespace GameCore::City {
inline void Instance::SetYieldChange(GameCore::YieldTypes eYield, int iValue) {
    m_aYieldChanges.edit()[int(eYield)] = iValue;
    Reporting::Event::Send(0xef1e2348, GetComponentID(), int(eYield));
}
}
namespace GameCore::City {
inline GameAttribute Instance::CalculateProductionSpecificYield(GameCore::YieldTypes eYield, GameCore::City::ProductionKind eProductionKind, bool bIncludeSteps) const {
    GameAttribute attr(bIncludeSteps, FixedPoint(0), FixedPoint(0));
    attr.Modifier().SetMinValue(FixedPoint(-100));
    attr.Base().ReserveSteps(4);
    attr.Modifier().ReserveSteps(4);
    AddProductionSpecificYield(attr, eYield, eProductionKind);
    attr.Base().ShrinkToFit();
    attr.Modifier().ShrinkToFit();
    return attr;
}
}
namespace GameCore::City {
inline void Instance::SetLocalizedName(const GameCore::LocalizationString & szName) {
    const bool renamed = m_szName.get().GetLength() && m_szName.get() != szName;
    CopyAssignment(m_szName, szName);
    if (renamed) Context::Globals::GetGame()->GetSignals().OnCityRenamed.Dispatch(*this);
    if (GetLocation().IsValid())
        Reporting::Event::Send(0xd4820ab3, GetComponentID());
}
}
