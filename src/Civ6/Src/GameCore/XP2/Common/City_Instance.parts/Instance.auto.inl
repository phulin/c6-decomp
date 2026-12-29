#pragma once
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Appeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Economic_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/GameCore/InvalidID.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityAIManager.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/inc/GameCore/Rules/Districts/Functions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingRegionalRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldPerEra.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChangeBonusWithPower.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_YieldsOutsideTerritory.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_LoyaltyLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveBuilding.parts/MutuallyExclusiveBuilding.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingExclusions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/InstanceEstablished.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Reconstruction/inc/GameCore/City/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceYieldAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantMap.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttributeModifier.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInitializationParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/City_InitializationParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundCity.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Validation.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Reconstruction/inc/AutoVariableBodies.hpp"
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
