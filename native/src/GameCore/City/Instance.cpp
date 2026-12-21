#include "GameCore/AI/CityManager.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "FixedPointT.inl"
#include "GameCore/CachedValue.inl"
#include "Types/Vector.inl"
#include "String/BasicT.inl"
#include <algorithm>
#include "GameCore/Rules/Districts/Functions.hpp"
#include "GameCore/Rules/Districts/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/City/Instance.hpp"
#include "Data/TypedVariantMap.hpp"
#include "Data/VariantMap.hpp"
#include "FAutoArchive.hpp"
#include "GameAttribute.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/IInitializationParameters.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/Rules/Placement/ExpelOptions.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/FoundCity.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/Validation.hpp"
#include "TrackedValue.hpp"

namespace GameCore { extern int NUM_YIELD_TYPES; }

namespace GameCore::City {

// Linux XP2 RVA 0x1fcd170
const GameCore::AI::CityBuild & Instance::GetCityBuildAI() const {
    return *m_pCityBuildAI;
}

// Linux XP2 RVA 0x21274c0
GameCore::AI::CityBuild & Instance::EditCityBuildAI() {
    return *m_pCityBuildAI;
}

// Linux XP2 RVA 0x2420510
GameCore::City::Trade & Instance::EditTrade() { return m_kTrade.edit(); }

// Linux XP2 RVA 0x2717930
bool Instance::HasCityBuildAI() const {
    return m_pCityBuildAI != nullptr;
}

// Linux XP2 RVA 0x2894370
bool Instance::IsKindOf(uint uiType) const {
    return uiType == 0;
}

// Linux XP2 RVA 0x2894380
bool Instance::IsFinalKindOf(uint uiType) const {
    return uiType == 0;
}

// Linux XP2 RVA 0x2420350
Data::TypedVariantMap & Instance::EditDynamicProperties() {
    return m_kProperties.edit();
}

// Linux XP2 RVA 0x2894b30
const char * Instance::GetName() const {
    return m_szName.get().c_str();
}

// Linux XP2 RVA 0x2894940
bool Instance::IsStateLocked() const {
    return Game::GetInstance().IsGameStateLocked();
}

// Linux XP2 RVA 0x1fe56d0
bool Instance::IsCapital() const {
    return m_bCapital.get();
}

// Linux XP2 RVA 0x2bf0ec0
int Instance::GetLastBarbarianInvasionTurn() const {
    return m_iLastBarbarianInvasionTurn.get();
}

// Linux XP2 RVA 0x2bf0ed0
void Instance::SetLastBarbarianInvasionTurn(int iNewValue) {
    m_iLastBarbarianInvasionTurn = iNewValue;
}

// Linux XP2 RVA 0x21d5240
int Instance::GetYieldModifier(GameCore::YieldTypes eYield) const {
    return m_aYieldModifiers.get()[int(eYield)];
}

// Linux XP2 RVA 0x2420320
void Instance::ChangeUnitProductionBonus(int iValue) {
    m_iProductionUnitChanges.edit() += iValue;
}

// Linux XP2 RVA 0x289c260
int Instance::GetUnitProductionBonus() const {
    return m_iProductionUnitChanges.get();
}

// Linux XP2 RVA 0x24202c0
void Instance::ChangeBuildingProductionBonus(int iValue) {
    m_iProductionBuildingChanges.edit() += iValue;
}

// Linux XP2 RVA 0x289c2c0
int Instance::GetBuildingProductionBonus() const {
    return m_iProductionBuildingChanges.get();
}

// Linux XP2 RVA 0x24202f0
void Instance::ChangeDistrictProductionBonus(int iValue) {
    m_iProductionDistrictChanges.edit() += iValue;
}

// Linux XP2 RVA 0x289c290
int Instance::GetDistrictProductionBonus() const {
    return m_iProductionDistrictChanges.get();
}

// Linux XP2 RVA 0x2428590
void Instance::ChangeHousingPerDistrict(int iDelta) {
    m_iHousingPerDistrict.edit() += iDelta;
}

// Linux XP2 RVA 0x288c6c0
int Instance::GetHousingPerDistrict() const {
    return m_iHousingPerDistrict.get();
}

// Linux XP2 RVA 0x2420810
void Instance::ChangeYieldPerDistrict(GameCore::YieldTypes eYield, int iDelta) {
    m_aYieldPerDistrict.edit()[int(eYield)] += iDelta;
}

// Linux XP2 RVA 0x2428740
void Instance::ChangeExtraYieldPerPopulation(GameCore::YieldTypes eYield, GameCore::FixedPoint iDelta) {
    m_aExtraYieldPerPopulation.edit()[int(eYield)] += iDelta;
}

// Linux XP2 RVA 0x289c490
GameCore::FixedPoint Instance::GetExtraYieldPerPopulation(GameCore::YieldTypes eYield) const {
    return m_aExtraYieldPerPopulation.get()[int(eYield)];
}

// Linux XP2 RVA 0x2422c30
void Instance::ChangeMaxUnitLevel(int iDelta) {
    m_iMaxUnitLevel = m_iMaxUnitLevel.get() + iDelta;
}

// Linux XP2 RVA 0x2423b00
void Instance::ChangeWonderGrantEnvoys(int iDelta) {
    m_iWonderEnvoy = m_iWonderEnvoy.get() + iDelta;
}

// Linux XP2 RVA 0x2bd7b60
int Instance::GetWonderGrantEnvoys() const {
    return m_iWonderEnvoy.get();
}

// Linux XP2 RVA 0x2423bc0
void Instance::ChangeYieldPerUnitComplete(GameCore::YieldTypes eYield, int iDelta) {
    m_aYieldPerUnitComplete.edit()[int(eYield)] += iDelta;
}

// Linux XP2 RVA 0x285fe40
int Instance::GetYieldPerUnitComplete(GameCore::YieldTypes eYield) {
    return m_aYieldPerUnitComplete.get()[int(eYield)];
}

// Linux XP2 RVA 0x2423b50
void Instance::ChangeYieldPerBuildingComplete(GameCore::YieldTypes eYield, int iDelta) {
    m_aYieldPerBuildingComplete.edit()[int(eYield)] += iDelta;
}

// Linux XP2 RVA 0x2860280
int Instance::GetYieldPerBuildingComplete(GameCore::YieldTypes eYield) {
    return m_aYieldPerBuildingComplete.get()[int(eYield)];
}

// Linux XP2 RVA 0x2423b80
void Instance::ChangeYieldPerWonderComplete(GameCore::YieldTypes eYield, int iDelta) {
    m_aYieldPerWonderComplete.edit()[int(eYield)] += iDelta;
}

// Linux XP2 RVA 0x2860260
int Instance::GetYieldPerWonderComplete(GameCore::YieldTypes eYield) {
    return m_aYieldPerWonderComplete.get()[int(eYield)];
}

// Linux XP2 RVA 0x24207d0
void Instance::ChangeYieldModifierFromFaithCity(GameCore::YieldTypes eYield, int iDelta) {
    m_aYieldModifierFromFaithCity.edit()[int(eYield)] += iDelta;
}

// Linux XP2 RVA 0x26adbc0
int Instance::GetYieldModifierFromFaithCity(GameCore::YieldTypes eYield) const {
    return m_aYieldModifierFromFaithCity.get()[int(eYield)];
}

// Linux XP2 RVA 0x24284d0
void Instance::ChangeAttacksPerTurn(int iDelta) {
    m_iAttacksPerTurn = m_iAttacksPerTurn.get() + iDelta;
}

// Linux XP2 RVA 0x291cc00
int Instance::GetAttacksPerTurn() const {
    return m_iAttacksPerTurn.get();
}

// Linux XP2 RVA 0x2428560
void Instance::ChangeGreatPersonPointBonusPercent(int iDelta) {
    m_iGreatPersonPointBonusPercent = m_iGreatPersonPointBonusPercent.get() + iDelta;
}

// Linux XP2 RVA 0x2b146b0
int Instance::GetGreatPersonPointBonusPercent() const {
    return m_iGreatPersonPointBonusPercent.get();
}

// Linux XP2 RVA 0x24286e0
void Instance::SetSettlerConsumePop(bool bConsume) {
    m_bSettlerConsumePop = bConsume;
}

// Linux XP2 RVA 0x28214a0
bool Instance::GetSettlerConsumePop() const {
    return m_bSettlerConsumePop.get();
}

// Linux XP2 RVA 0x242b550
void Instance::ChangeYieldPerFlood(GameCore::YieldTypes eYield, int iDelta) {
    m_aYieldPerFlood.edit()[int(eYield)] += iDelta;
}

// Linux XP2 RVA 0x2bf6b70
int Instance::GetYieldPerFlood(GameCore::YieldTypes eYield) const {
    return m_aYieldPerFlood.get()[int(eYield)];
}

// Linux XP2 RVA 0x2420490
void Instance::ChangeEspionageDefenseBonus(int iDelta) {
    m_iEspionageDefenseBonus = m_iEspionageDefenseBonus.get() + iDelta;
}

// Linux XP2 RVA 0x2bea3e0
int Instance::GetEspionageDefenseBonus() const {
    return m_iEspionageDefenseBonus.get();
}

// Linux XP2 RVA 0x242b3b0
void Instance::ChangePopulationUnitCreated(int iDelta, GameCore::UnitTypes eUnit) {
    m_aPopulationChangeOnCreation.edit()[int(eUnit)] += iDelta;
}

// Linux XP2 RVA 0x242b590
void Instance::ChangeYieldPerTerrainClassCities(GameCore::YieldTypes eYield, int iDelta) {
    m_aYieldPerTerrainClassCities.edit()[int(eYield)] += iDelta;
}

// Linux XP2 RVA 0x242b510
void Instance::ChangeYieldChangesBonusWithPowerModifier(GameCore::YieldTypes eYield, int iDelta) {
    m_aYieldChangeBonusWithPowerModifier.edit()[int(eYield)] += iDelta;
}

// Linux XP2 RVA 0x289c340
int Instance::GetYieldChangesBonusWithPowerModifier(GameCore::YieldTypes eYield) const {
    return m_aYieldChangeBonusWithPowerModifier.get()[int(eYield)];
}

// Linux XP2 RVA 0x242b3f0
void Instance::SetPreventBypassOuterDefenses() {
    ++m_iPreventBypassOuterDefenses.edit();
}

// Linux XP2 RVA 0x242b410
void Instance::RemovePreventBypassOuterDefenses() {
    --m_iPreventBypassOuterDefenses.edit();
}

// Linux XP2 RVA 0x242b440
void Instance::SetPreventMeleeAttackOuterDefenses() {
    ++m_iPreventMeleeAttackOuterDefenses.edit();
}

// Linux XP2 RVA 0x242b460
void Instance::RemovePreventMeleeAttackOuterDefenses() {
    --m_iPreventMeleeAttackOuterDefenses.edit();
}

// Linux XP2 RVA 0x24200c0
GameCore::City::Districts & Instance::EditDistricts() {
    return m_kDistricts.edit();
}

// Linux XP2 RVA 0x1fe24a0
const GameCore::City::Districts & Instance::GetDistricts() const {
    return m_kDistricts.get();
}

// Linux XP2 RVA 0x2819910
GameCore::City::Citizens & Instance::EditCitizens() {
    return m_kCitizens.edit();
}

// Linux XP2 RVA 0x1fe4bd0
const GameCore::City::Citizens & Instance::GetCitizens() const {
    return m_kCitizens.get();
}

// Linux XP2 RVA 0x241f8b0
GameCore::City::Culture & Instance::EditCulture() {
    return m_kCulture.edit();
}

// Linux XP2 RVA 0x20de150
const GameCore::City::Culture & Instance::GetCulture() const {
    return m_kCulture.get();
}

// Linux XP2 RVA 0x241fea0
GameCore::City::Gold & Instance::EditGold() {
    return m_kGold.edit();
}

// Linux XP2 RVA 0x200de00
const GameCore::City::Gold & Instance::GetGold() const {
    return m_kGold.get();
}

// Linux XP2 RVA 0x241f9a0
GameCore::City::Growth & Instance::EditGrowth() {
    return m_kGrowth.edit();
}

// Linux XP2 RVA 0x1fe4ba0
const GameCore::City::Growth & Instance::GetGrowth() const {
    return m_kGrowth.get();
}

// Linux XP2 RVA 0x1fe4890
GameCore::City::BuildQueue & Instance::EditBuildQueue() {
    return m_kBuildQueue.edit();
}

// Linux XP2 RVA 0x1fcd0d0
const GameCore::City::BuildQueue & Instance::GetBuildQueue() const {
    return m_kBuildQueue.get();
}

// Linux XP2 RVA 0x241ff00
GameCore::City::Buildings & Instance::EditBuildings() {
    return m_kBuildings.edit();
}

// Linux XP2 RVA 0x1fe26d0
const GameCore::City::Buildings & Instance::GetBuildings() const {
    return m_kBuildings.get();
}

// Linux XP2 RVA 0x241f750
GameCore::City::Combat & Instance::EditCombat() {
    return m_kCombat.edit();
}

// Linux XP2 RVA 0x21d52f0
const GameCore::City::Combat & Instance::GetCombat() const {
    return m_kCombat.get();
}

// Linux XP2 RVA 0x2420430
GameCore::City::Religion & Instance::EditReligion() {
    return m_kReligion.edit();
}

// Linux XP2 RVA 0x2002a70
const GameCore::City::Religion & Instance::GetReligion() const {
    return m_kReligion.get();
}

// Linux XP2 RVA 0x24222e0
GameCore::City::Resources & Instance::EditResources() {
    return m_kResources.edit();
}

// Linux XP2 RVA 0x2002be0
const GameCore::City::Resources & Instance::GetResources() const {
    return m_kResources.get();
}

// Linux XP2 RVA 0x20e0360
const GameCore::City::Trade & Instance::GetTrade() const {
    return m_kTrade.get();
}

// Linux XP2 RVA 0x1fe5be0
const GameCore::City::CulturalIdentity & Instance::GetCulturalIdentity() const {
    return m_kCulturalIdentity;
}

// Linux XP2 RVA 0x2428490
GameCore::City::CulturalIdentity & Instance::EditCulturalIdentity() {
    return m_kCulturalIdentity;
}

// Linux XP2 RVA 0x1fe5080
const GameCore::City::Power & Instance::GetPower() const {
    return m_kPower.get();
}

// Linux XP2 RVA 0x242b310
GameCore::City::Power & Instance::EditPower() {
    return m_kPower.edit();
}

// Linux XP2 RVA 0x28bdee0
GameCore::City::TurnManager & Instance::EditTurnManager() {
    return m_kTurnManager;
}

// Linux XP2 RVA 0x1fe4b70
void Instance::SetCityBuildAI(GameCore::AI::CityBuild * ai) {
    m_pCityBuildAI = ai;
}

// Linux XP2 RVA 0x20214b0
GameCore::IDType Instance::GetAiController() const {
    return m_aiController.get();
}

// Linux XP2 RVA 0x20216e0
void Instance::SetAiController(GameCore::IDType controller) {
    m_aiController = controller;
}

// Linux XP2 RVA 0x28bcfb0
FAutoArchive & Instance::GetAutoArchive() {
    return m_syncArchive;
}

// Linux XP2 RVA 0x2898eb0
void Instance::AddCityAllowedImprovement(GameCore::ImprovementTypes eImprovement) {
    m_aAllowedImprovements.edit().push_back(eImprovement);
}

// Linux XP2 RVA 0x2898710
const GameCore::District::Instance & Instance::GetDistrict() const {
    return *m_kDistricts.get().GetDistrictAt(m_kLocation.get());
}

// Linux XP2 RVA 0x2898730
GameCore::District::Instance & Instance::EditDistrict() {
    return *m_kDistricts.edit().EditDistrictAt(m_kLocation.get());
}

// Linux XP2 RVA 0x2898760
bool Instance::HasDistrict() const {
    return m_kDistricts.get().GetDistrictAt(m_kLocation.get()) != nullptr;
}

// Linux XP2 RVA 0x2899300
GameEffects::ModifierObjectReference Instance::GetModifierObject() const {
    return m_ModifierObject;
}

// Linux XP2 RVA 0x28942c0
void Instance::UnsubscribeFromSignals() {
    if (!Context::Globals::GetGame()) return;
    m_kOnPlayerGaveInfluenceTokenHandle.Unsubscribe();
    m_kOnGreatPersonActivatedHandle.Unsubscribe();
    m_kOnBuildingConstructedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x28992e0
bool Instance::IsCityState() const {
    return Context::Globals::GetPlayer(m_eOwner.get()).GetLevel() ==
           CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x206e2e0
GameCore::PlayerTypes GameCore::City::Instance::GetOwnerBeforeOccupation() const { return m_eOwnerBeforeOccupation.get(); }

// Linux XP2 RVA 0x2713030
GameCore::PlayerTypes GameCore::City::Instance::GetLiberator() const { return m_eLiberator.get(); }

// Linux XP2 RVA 0x1fe4bc0
int GameCore::City::Instance::GetPopulation() const { return m_iPopulation.get(); }

// Linux XP2 RVA 0x2002a40
bool GameCore::City::Instance::IsOriginalCapital() const { return m_bOriginalCapital.get(); }

// Linux XP2 RVA 0x2424f70
GameCore::CityTransferTypes GameCore::City::Instance::GetLastTransferType() const { return m_eLastTransferType.get(); }

// Linux XP2 RVA 0x206e2d0
GameCore::PlayerTypes GameCore::City::Instance::GetJustConqueredFrom() const { return m_eJustConqueredFrom.get(); }

// Linux XP2 RVA 0x206e2f0
GameCore::PlayerTypes GameCore::City::Instance::GetJustRebelledFrom() const { return m_eJustRebelledFrom.get(); }

// Linux XP2 RVA 0x242a030
bool GameCore::City::Instance::IsTransferring() const { return m_bTransferring.get(); }

// Linux XP2 RVA 0x2d8f8e0
bool GameCore::City::Instance::GetProjectProduction() { return m_bProjectProduction.get(); }

// Linux XP2 RVA 0x1fe5950
int GameCore::City::Instance::GetTurnCityFounded() const { return m_iTurnCityFounded.get(); }

namespace GameCore::City {

// Linux XP2 RVA 0x26f92d0
bool Instance::GetPreventBypassOuterDefenses() const {
    return m_iPreventBypassOuterDefenses.get() > 0;
}

// Linux XP2 RVA 0x26f92e0
bool Instance::GetPreventMeleeAttackOuterDefenses() const {
    return m_iPreventMeleeAttackOuterDefenses.get() > 0;
}

// Linux XP2 RVA 0x2705c90
int Instance::GetPopulationUnitCreated(GameCore::UnitTypes eUnit) const {
    return m_aPopulationChangeOnCreation.get()[int(eUnit)];
}

// Linux XP2 RVA 0x281a2b0
void Instance::SetJustConqueredFrom(GameCore::PlayerTypes eNewValue) {
    m_eJustConqueredFrom = eNewValue;
}

// Linux XP2 RVA 0x281a2d0
void Instance::SetOwnerBeforeOccupation(GameCore::PlayerTypes ePreviousOwner) {
    m_eOwnerBeforeOccupation = ePreviousOwner;
}

// Linux XP2 RVA 0x2820600
void Instance::SetJustRebelledFrom(GameCore::PlayerTypes eNewValue) {
    m_eJustRebelledFrom = eNewValue;
}

// Linux XP2 RVA 0x2820620
void Instance::SetLiberator(GameCore::PlayerTypes eLiberator) {
    m_eLiberator = eLiberator;
}

// Linux XP2 RVA 0x2891fc0
void Instance::ResetCache() {
    m_aCachedYields.assign(Definitions::GetYieldDefinitions().GetCount(), CachedValue<FixedPoint>());
}

// Linux XP2 RVA 0x2894950
void Instance::OnGameStateLocked(bool bState) {
    if (bState) for (auto& value : m_aCachedYields) value.Reset();
}

// Linux XP2 RVA 0x2894ea0
GameAttribute Instance::CalculateYield(GameCore::YieldTypes eYield, bool bIncludeSteps) const {
    return CalculateYield(eYield, m_kBuildQueue.get().GetCurrentProductionKind(), bIncludeSteps);
}

// Linux XP2 RVA 0x2896290
GameCore::FixedPoint Instance::GetYieldFromOutgoingTradeRoutes(GameCore::YieldTypes eYield) const {
    return GameCore::Trade::Manager::Get().CalculateYieldFromOutgoingRoutes(GetComponentID(), eYield);
}

// Linux XP2 RVA 0x28962e0
GameCore::FixedPoint Instance::GetYieldFromIncomingTradeRoutes(GameCore::YieldTypes eYield) const {
    return GameCore::Trade::Manager::Get().CalculateYieldFromIncomingRoutes(GetComponentID(), eYield);
}

// Linux XP2 RVA 0x2897370
GameCore::FixedPoint Instance::GetYield(GameCore::YieldTypes eYield, GameCore::City::ProductionKind eProductionType) const {
    return CalculateYield(eYield, eProductionType, false).Value();
}

// Linux XP2 RVA 0x28973c0
GameCore::FixedPoint Instance::GetYieldFromBuildings(GameCore::YieldTypes eYield) const {
    return CalculateYieldFromBuildings(eYield, false).Value();
}

// Linux XP2 RVA 0x2897410
GameCore::FixedPoint Instance::GetYieldFromDistricts(GameCore::YieldTypes eYield) const {
    return CalculateYieldFromDistricts(eYield, false).Value();
}

// Linux XP2 RVA 0x289bd60
void Instance::SetLastTransferType(GameCore::CityTransferTypes eNewValue) {
    m_eLastTransferType = eNewValue;
}

// Linux XP2 RVA 0x289bd90
void Instance::SetTurnCityFounded(int iNewTurn) {
    m_iTurnCityFounded = iNewTurn;
}

// Linux XP2 RVA 0x289c200
GameCore::FixedPoint Instance::GetYieldModifierPerGovernorTitle(GameCore::YieldTypes eYield) const {
    return m_aYieldModifiersPerGovernorTitle.get()[int(eYield)];
}

// Linux XP2 RVA 0x28c9010
void Instance::SetProjectProduction(bool bChange) {
    m_bProjectProduction = bChange;
}

// Linux XP2 RVA 0x2ab7820
void Instance::SetLastWarmongerPenalty(GameCore::PlayerTypes ePlayer, int iNewValue) {
    m_iLastWarmongerPenalty.edit()[int(ePlayer)] = iNewValue;
}

// Linux XP2 RVA 0x2ab7860
int Instance::GetLastWarmongerPenalty(GameCore::PlayerTypes ePlayer) const {
    return m_iLastWarmongerPenalty.get()[int(ePlayer)];
}

// Linux XP2 RVA 0x2898d10
void Instance::AddYieldPerTerrainType(GameCore::TerrainTypes eTerrain, GameCore::YieldTypes eYield, GameCore::FixedPoint xValue) {
    YieldPerTerrainType value;
    value.m_eTerrainType = eTerrain;
    value.m_eYieldType = eYield;
    value.m_xAmount = xValue;
    m_aYieldPerTerrainType.edit().push_back(value);
}

// Linux XP2 RVA 0x28949a0
void Instance::SetComponentID(GameCore::PlayerTypes eOwner, GameCore::IDType id) {
    m_id = id;
    m_eOwner = eOwner;
    m_syncArchive.SetID(GetComponentID().GetBits());
}

// Linux XP2 RVA 0x2894a10
bool Instance::IsOccupied(bool ignoreNoPenalty) const {
    if (!ignoreNoPenalty && Context::Globals::GetPlayer(GetOwner()).GetDiplomacy().IsNoOccupationPenalties())
        return false;
    return m_bOccupied.get();
}

// Linux XP2 RVA 0x2894a50
void Instance::SetOccupied(bool bNewValue) {
    const bool old = IsOccupied(true);
    m_bOccupied = bNewValue;
    if (old != m_bOccupied.get()) Reporting::Event::Send(Reporting::Event::Type(0xde2d2813), GetComponentID());
}

// Linux XP2 RVA 0x2896330
GameCore::FixedPoint Instance::GetYieldFromMajorTradePartners(GameCore::YieldTypes eYield) const {
    FixedPoint total(0);
    const auto rate = GetTrade().GetYieldPerMajorTradePartner(eYield);
    if (rate > FixedPoint(0))
        total += rate * FixedPoint(GameCore::Trade::Manager::Get().CountOutgoingMajorTradingPartners(GetComponentID()));
    return total;
}

// Linux XP2 RVA 0x2896ff0
bool Instance::IsAllowIncomingRegionalStacking(GameCore::YieldTypes eYield) const {
    return eYield != YieldTypes::NO_YIELD && int(eYield) < NUM_YIELD_TYPES &&
           m_aAllowIncomingRegionalStackingCounts.get()[int(eYield)] > 0;
}

// Linux XP2 RVA 0x2898800
void Instance::ChangeAllowIncomingRegionalStackingCount(GameCore::YieldTypes eYield, int iDelta) {
    if (eYield == YieldTypes::NO_YIELD || int(eYield) >= NUM_YIELD_TYPES) return;
    auto& count = m_aAllowIncomingRegionalStackingCounts.edit()[int(eYield)];
    count = static_cast<int>(unsigned(count) + iDelta);
}

// Linux XP2 RVA 0x2897460
void Instance::SetYieldModifier(GameCore::YieldTypes eYield, int iValue) {
    m_aYieldModifiers.edit()[int(eYield)] = iValue;
    Reporting::Event::Send(Reporting::Event::Type(0xef1e2348), GetComponentID(), int(eYield));
}

// Linux XP2 RVA 0x28974c0
void Instance::ChangeYieldModifier(GameCore::YieldTypes eYield, int iDelta) {
    auto& value = m_aYieldModifiers.edit()[int(eYield)];
    value = static_cast<int>(unsigned(value) + iDelta);
    Reporting::Event::Send(Reporting::Event::Type(0xef1e2348), GetComponentID(), int(eYield));
}

// Linux XP2 RVA 0x2897520
void Instance::SetFollowerYieldModifier(GameCore::YieldTypes eYield, int iValue) {
    m_aFollowerYieldModifiers.edit()[int(eYield)] = iValue;
    Reporting::Event::Send(Reporting::Event::Type(0xef1e2348), GetComponentID(), int(eYield));
}

// Linux XP2 RVA 0x2897580
void Instance::ChangeFollowerYieldModifier(GameCore::YieldTypes eYield, int iDelta) {
    auto& value = m_aFollowerYieldModifiers.edit()[int(eYield)];
    value = static_cast<int>(unsigned(value) + iDelta);
    Reporting::Event::Send(Reporting::Event::Type(0xef1e2348), GetComponentID(), int(eYield));
}

// Linux XP2 RVA 0x28975e0
void Instance::SetYieldModifierPerGovernorTitle(GameCore::YieldTypes eYield, GameCore::FixedPoint xValue) {
    m_aYieldModifiersPerGovernorTitle.edit()[int(eYield)] = xValue;
    Reporting::Event::Send(Reporting::Event::Type(0xef1e2348), GetComponentID(), int(eYield));
}

// Linux XP2 RVA 0x2897650
void Instance::ChangeYieldModifierPerGovernorTitle(GameCore::YieldTypes eYield, GameCore::FixedPoint xDelta) {
    m_aYieldModifiersPerGovernorTitle.edit()[int(eYield)] += xDelta;
    Reporting::Event::Send(Reporting::Event::Type(0xef1e2348), GetComponentID(), int(eYield));
}

// Linux XP2 RVA 0x28976c0
void Instance::SetYieldChange(GameCore::YieldTypes eYield, int iValue) {
    m_aYieldChanges.edit()[int(eYield)] = iValue;
    Reporting::Event::Send(Reporting::Event::Type(0xef1e2348), GetComponentID(), int(eYield));
}

// Linux XP2 RVA 0x2897720
void Instance::ChangeYieldChange(GameCore::YieldTypes eYield, int iDelta) {
    auto& value = m_aYieldChanges.edit()[int(eYield)];
    value = static_cast<int>(unsigned(value) + iDelta);
    Reporting::Event::Send(Reporting::Event::Type(0xef1e2348), GetComponentID(), int(eYield));
}

// Linux XP2 RVA 0x2897cf0
void Instance::AddCityHappinessModifier(GameCore::HappinessTypes eHappiness, GameCore::YieldTypes eYield, GameCore::GreatPersonClassTypes eGreatPersonClass, int iYieldChange, int iGreatPersonChange) {
    if (iYieldChange > 0 || iGreatPersonChange > 0) {
        HappinessModifiers modifier;
        modifier.m_eHappinessType = eHappiness;
        modifier.m_eYieldType = eYield;
        modifier.m_eGreatPersonClassType = eGreatPersonClass;
        modifier.iYieldAmount = iYieldChange;
        modifier.iGreatPersonAmount = iGreatPersonChange;
        m_aCityHappinessModifierList.edit().push_back(modifier);
    }
}

// Linux XP2 RVA 0x2897d40
void Instance::RemoveCityHappinessModifier(GameCore::HappinessTypes eHappiness, GameCore::YieldTypes eYield, GameCore::GreatPersonClassTypes eGreatPersonClass, int iYieldChange, int iGreatPersonChange) {
    if (iYieldChange >= 0 && iGreatPersonChange >= 0) return;
    // The first matching key stops the copy of the remaining rows.
    auto previous = m_aCityHappinessModifierList.edit();
    m_aCityHappinessModifierList.edit().clear();
    bool removed = false;
    for (const auto& row : previous) {
        if (removed) continue;
        if (row.m_eHappinessType == eHappiness || row.m_eYieldType == eYield ||
            row.m_eGreatPersonClassType == eGreatPersonClass) {
            removed = true;
            continue;
        }
        if (row.iYieldAmount == iYieldChange || row.iGreatPersonAmount == iGreatPersonChange) continue;
        m_aCityHappinessModifierList.edit().push_back(row);
    }
}

// Linux XP2 RVA 0x2897f90
void Instance::AddCityTerrainModifier(GameCore::TerrainTypes eTerrain, GameCore::ImprovementTypes eAdjacentImprovement, GameCore::YieldTypes eYield, int iYieldChange) {
    if (int(eAdjacentImprovement) != -1 && iYieldChange > 0) {
        TerrainModifiers modifier;
        modifier.m_eTerrainType = eTerrain;
        modifier.m_eYieldType = eYield;
        modifier.m_eAdjacentImprovementType = eAdjacentImprovement;
        modifier.iYieldAmount = iYieldChange;
        m_aCityTerrainModifierList.edit().push_back(modifier);
    }
}

// Linux XP2 RVA 0x2897fd0
void Instance::RemoveCityTerrainModifier(GameCore::TerrainTypes eTerrain, GameCore::ImprovementTypes eAdjacentImprovement, GameCore::YieldTypes eYield, int iYieldChange) {
    if (!(int(eAdjacentImprovement) != -1 && iYieldChange > 0)) return;
    // The first matching key stops the copy of the remaining rows.
    auto previous = m_aCityTerrainModifierList.edit();
    m_aCityTerrainModifierList.edit().clear();
    bool removed = false;
    for (const auto& row : previous) {
        if (removed) continue;
        if (row.m_eTerrainType == eTerrain || row.m_eAdjacentImprovementType == eAdjacentImprovement ||
            row.iYieldAmount == iYieldChange) {
            removed = true;
            continue;
        }
        m_aCityTerrainModifierList.edit().push_back(row);
    }
}

// Linux XP2 RVA 0x28981d0
void Instance::AddCityValidTerrainImprovement(GameCore::ImprovementTypes eImprovement, GameCore::TerrainTypes eTerrain) {
    if (int(eImprovement) != -1 && int(eTerrain) != -1) {
        const ImprovementValidTerrain modifier{eTerrain, eImprovement};
        m_aCityImprovementValidTerrainList.edit().push_back(modifier);
    }
}

// Linux XP2 RVA 0x2898200
void Instance::RemoveCityValidTerrainImprovement(GameCore::ImprovementTypes eImprovement, GameCore::TerrainTypes eTerrain) {
    if (!(int(eImprovement) != -1 && int(eTerrain) != -1)) return;
    // The first matching key stops the copy of the remaining rows.
    auto previous = m_aCityImprovementValidTerrainList.edit();
    m_aCityImprovementValidTerrainList.edit().clear();
    bool removed = false;
    for (const auto& row : previous) {
        if (removed) continue;
        if (row.m_eTerrainType == eTerrain || row.m_eImprovementType == eImprovement) {
            removed = true;
            continue;
        }
        m_aCityImprovementValidTerrainList.edit().push_back(row);
    }
}

// Linux XP2 RVA 0x2898350
void Instance::AddYieldPerTerrainClassCitiesImprovement(GameCore::YieldTypes eYield, GameCore::ImprovementTypes eImprovement, int iDelta) {
    if (int(eYield) != -1 && int(eImprovement) != -1) {
        TerrainClassYieldImprovementModifiers modifier;
        modifier.m_eYieldType = eYield;
        modifier.m_eImprovementType = eImprovement;
        modifier.m_iAmount = iDelta;
        m_aCityYieldPerTerrainClassCitiesImprovementList.edit().push_back(modifier);
    }
}

// Linux XP2 RVA 0x2898390
void Instance::RemoveYieldPerTerrainClassCitiesImprovement(GameCore::YieldTypes eYield, GameCore::ImprovementTypes eImprovement, int iDelta) {
    if (!(int(eYield) != -1 && int(eImprovement) != -1)) return;
    // The first matching key stops the copy of the remaining rows.
    auto previous = m_aCityYieldPerTerrainClassCitiesImprovementList.edit();
    m_aCityYieldPerTerrainClassCitiesImprovementList.edit().clear();
    bool removed = false;
    for (const auto& row : previous) {
        if (removed) continue;
        if (row.m_eYieldType == eYield || row.m_eImprovementType == eImprovement || row.m_iAmount == iDelta) {
            removed = true;
            continue;
        }
        m_aCityYieldPerTerrainClassCitiesImprovementList.edit().push_back(row);
    }
}

// Linux XP2 RVA 0x2897e70
GameCore::FixedPoint Instance::GetCityHappinessYieldModifier(GameCore::HappinessTypes eHappiness, GameCore::YieldTypes eYield) const {
    FixedPoint total(0);
    for (const auto& row : m_aCityHappinessModifierList.get())
        if (row.m_eHappinessType == eHappiness && row.m_eYieldType == eYield) total += FixedPoint(row.iYieldAmount);
    return total;
}

// Linux XP2 RVA 0x2897f00
GameCore::FixedPoint Instance::GetCityHappinessGreatPersonModifier(GameCore::HappinessTypes eHappiness, GameCore::GreatPersonClassTypes eGreatPerson) const {
    FixedPoint total(0);
    for (const auto& row : m_aCityHappinessModifierList.get())
        if (row.m_eHappinessType == eHappiness && row.m_eGreatPersonClassType == eGreatPerson) total += FixedPoint(row.iGreatPersonAmount);
    return total;
}

// Linux XP2 RVA 0x28980d0
GameCore::FixedPoint Instance::GetCityTerrainAdjacentImprovementModifier(GameCore::TerrainTypes eTerrain, GameCore::ImprovementTypes eAdjacentImprovement, GameCore::YieldTypes eYield) const {
    FixedPoint total(0);
    for (const auto& row : m_aCityTerrainModifierList.get())
        if (row.m_eTerrainType == eTerrain && row.m_eAdjacentImprovementType == eAdjacentImprovement &&
            row.m_eYieldType == eYield) total += FixedPoint(row.iYieldAmount);
    return total;
}

// Linux XP2 RVA 0x2898170
bool Instance::HasCityTerrainAdjacentImprovementModifier(GameCore::TerrainTypes eTerrain, GameCore::YieldTypes eYield) const {
    for (const auto& row : m_aCityTerrainModifierList.get())
        if (row.m_eTerrainType == eTerrain && row.m_eYieldType == eYield) return true;
    return false;
}

// Linux XP2 RVA 0x28982f0
bool Instance::HasCityValidTerrainImprovement(GameCore::ImprovementTypes eImprovement, GameCore::TerrainTypes eTerrain) const {
    for (const auto& row : m_aCityImprovementValidTerrainList.get())
        if (row.m_eTerrainType == eTerrain && row.m_eImprovementType == eImprovement) return true;
    return false;
}

// Linux XP2 RVA 0x2898490
int Instance::GetYieldPerTerrainClassCitiesImprovement(GameCore::YieldTypes eYield, GameCore::ImprovementTypes eImprovement) const {
    unsigned total = 0;
    for (const auto& row : m_aCityYieldPerTerrainClassCitiesImprovementList.get())
        if (row.m_eYieldType == eYield && row.m_eImprovementType == eImprovement) total += row.m_iAmount;
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x2898fb0
bool Instance::GetCityAllowedImprovement(GameCore::ImprovementTypes eImprovement) const {
    const auto& allowed = m_aAllowedImprovements.get();
    auto iter = allowed.begin();
    while (iter != allowed.end()) {
        if (*iter == eImprovement) return true;
        ++iter;
    }
    return false;
}

// Linux XP2 RVA 0x2898ed0
void Instance::RemoveCityAllowedImprovement(GameCore::ImprovementTypes eImprovement) {
    ::Types::Vector<ImprovementTypes, ::Types::LinearAlloc::Default<1, 0>> kept;
    bool removed = false;
    const auto& allowed = m_aAllowedImprovements.get();
    auto iter = allowed.begin();
    while (iter != allowed.end()) {
        const auto type = *iter;
        if (!removed) {
            if (type == eImprovement) removed = true;
            else kept.push_back(type);
        }
        ++iter;
    }
    m_aAllowedImprovements.edit() = kept;
}

// Linux XP2 RVA 0x2898840
void Instance::AddDynamicAdjacencyBonus(GameCore::DistrictTypes eDistrict, GameCore::TerrainTypes eTerrain, GameCore::FeatureTypes eFeature, bool bIsRiver, int iAppeal, bool bAdjacentDistrict, GameCore::YieldTypes eYield, int iTilesRequired, int iValue, GameCore::LocalizationString szString) {
    DynamicAdjacencyBonus bonus;
    bonus.m_eDistrict = eDistrict;
    bonus.m_eTerrainType = eTerrain;
    bonus.m_eFeatureType = eFeature;
    bonus.m_eImprovementType = ImprovementTypes(-1);
    bonus.m_bRiver = bIsRiver;
    bonus.m_iAppeal = iAppeal;
    bonus.m_bAdjacentDistrict = bAdjacentDistrict;
    bonus.m_eYield = eYield;
    bonus.m_iTilesRequired = iTilesRequired;
    bonus.m_iAmount = iValue;
    bonus.m_szDescription = szString;
    m_aDynamicBonuses.edit().push_back(bonus);
}

// Linux XP2 RVA 0x2898a90
void Instance::AddImprovementAdjacencyBonus(GameCore::DistrictTypes eDistrict, GameCore::ImprovementTypes eImprovement, GameCore::YieldTypes eYield, int iTilesRequired, int iValue, GameCore::LocalizationString szString) {
    DynamicAdjacencyBonus bonus;
    bonus.m_eDistrict = eDistrict;
    bonus.m_eTerrainType = TerrainTypes(-1);
    bonus.m_eFeatureType = FeatureTypes(-1);
    bonus.m_eImprovementType = eImprovement;
    bonus.m_iAppeal = -1;
    bonus.m_eYield = eYield;
    bonus.m_iTilesRequired = iTilesRequired;
    bonus.m_bRiver = false;
    bonus.m_bAdjacentDistrict = false;
    bonus.m_iAmount = iValue;
    bonus.m_szDescription = szString;
    m_aDynamicBonuses.edit().push_back(bonus);
}

// Linux XP2 RVA 0x2898c80
GameCore::City::DynamicBonusList Instance::GetDynamicAdjacencyBonuses(GameCore::DistrictTypes eDistrict, GameCore::YieldTypes eYield) const {
    DynamicBonusList result;
    const auto& bonuses = m_aDynamicBonuses.get();
    for (auto iter = bonuses.begin(); iter != bonuses.end(); ++iter) {
        const auto& row = *iter;
        if (Rules::Districts::Get().AreSameOrReplacement(row.m_eDistrict, eDistrict) &&
            (eYield == YieldTypes::NO_YIELD || row.m_eYield == eYield))
            result.push_back(row);
    }
    return result;
}

// Linux XP2 RVA 0x2898d70
void Instance::RemoveYieldPerTerrainType(GameCore::TerrainTypes eTerrain, GameCore::YieldTypes eYield, GameCore::FixedPoint xValue) {
    auto first = m_aYieldPerTerrainType.edit().begin();
    auto last = m_aYieldPerTerrainType.edit().end();
    const auto newEnd = std::remove_if(first, last, [eTerrain, eYield, xValue](const auto& row) {
        return row.m_eTerrainType == eTerrain && row.m_eYieldType == eYield && row.m_xAmount == xValue;
    });
    m_aYieldPerTerrainType.edit().erase(newEnd, m_aYieldPerTerrainType.edit().end());
}

// Linux XP2 RVA 0x2898b50
void Instance::RemoveImprovementAdjacencyBonus(GameCore::DistrictTypes eDistrict, GameCore::ImprovementTypes eImprovement, GameCore::YieldTypes eYield) {
    auto first = m_aDynamicBonuses.edit().begin();
    auto last = m_aDynamicBonuses.edit().end();
    const auto newEnd = std::remove_if(first, last, [eDistrict, eImprovement, eYield](const auto& row) {
        return row.m_eDistrict == eDistrict && row.m_eImprovementType == eImprovement && row.m_eYield == eYield;
    });
    m_aDynamicBonuses.edit().erase(newEnd, m_aDynamicBonuses.edit().end());
}

// Linux XP2 RVA 0x2898910
void Instance::RemoveDynamicAdjacencyBonus(GameCore::DistrictTypes eDistrict, GameCore::TerrainTypes eTerrain, GameCore::FeatureTypes eFeature, bool bIsRiver, int iAppeal, bool bAdjacentDistrict, GameCore::YieldTypes eYield) {
    auto first = m_aDynamicBonuses.edit().begin();
    auto last = m_aDynamicBonuses.edit().end();
    const auto newEnd = std::remove_if(first, last,
        [eDistrict, eTerrain, eFeature, bIsRiver, iAppeal, bAdjacentDistrict, eYield](const auto& row) {
            return row.m_eDistrict == eDistrict && row.m_eTerrainType == eTerrain &&
                   row.m_eFeatureType == eFeature && row.m_bRiver == bIsRiver && row.m_iAppeal == iAppeal &&
                   row.m_bAdjacentDistrict == bAdjacentDistrict && row.m_eYield == eYield;
        });
    m_aDynamicBonuses.edit().erase(newEnd, m_aDynamicBonuses.edit().end());
}

} // namespace GameCore::City

namespace GameCore::City {

// Linux XP2 RVA 0x2894300
void Instance::SetModifierObject(GameEffects::ModifierObjectReference o) const {
    const_cast<Instance*>(this)->m_ModifierObject = std::move(o);
}

// Linux XP2 RVA 0x2894ac0
bool Instance::CanBuildUnitsOfDomain(GameCore::DomainTypes domain) const {
    bool canBuild = true;
    if (!m_kDistricts.get().HasDistrictOfMilitaryDomain(domain) && domain != DomainTypes::DOMAIN_LAND) {
        canBuild = false;
        if (domain == DomainTypes::DOMAIN_SEA) {
            const auto* plot = GetPlot();
            canBuild = plot->HasCityAttributes() &&
                       plot->GetCityAttributes().IsDomainValid(DomainMask::DOMAIN_MASK_SEA);
        }
    }
    return canBuild;
}

// Linux XP2 RVA 0x2894cf0
void Instance::ChangePopulation(int iChange) {
    int population = static_cast<int>(unsigned(m_iPopulation.get()) + iChange);
    if (population <= 0) return;
    m_iPopulation = static_cast<int>(population);
    EditCitizens().ChangeNumCitizens(iChange);
    EditReligion().DoPopulationChange(iChange);
    Context::Globals::GetGame()->GetSignals().OnCityPopulationChanged.Dispatch(this, iChange);
    Reporting::Event::Send(Reporting::Event::Type(0x10419f1f), GetComponentID(), m_iPopulation.get());
}

// Linux XP2 RVA 0x2894da0
void Instance::SetAsCapital(bool bNewValue) {
    if (m_bCapital != bNewValue) {
        m_bCapital = bNewValue;
        Context::Globals::GetGame()->GetSignals().OnCapitalCityChanged.Dispatch(this);
        Reporting::Event::Send(Reporting::Event::Type(0x7bbbe6e0), GetComponentID());
    }
}

// Linux XP2 RVA 0x2894e30
void Instance::SetAsOriginalCapital(bool bNewValue) {
    m_bOriginalCapital = bNewValue;
    Context::Globals::GetGame()->GetSignals().OnCapitalCityChanged.Dispatch(this);
    Reporting::Event::Send(Reporting::Event::Type(0x7bbbe6e0), GetComponentID());
}

// Linux XP2 RVA 0x28968f0
GameAttribute Instance::CalculateProductionSpecificYield(GameCore::YieldTypes eYield, GameCore::City::ProductionKind eProductionKind, bool bIncludeSteps) const {
    GameAttribute attr(bIncludeSteps, FixedPoint(0), FixedPoint(0));
    attr.Modifier().SetMinValue(FixedPoint(-100));
    attr.Base().ReserveSteps(4);
    attr.Modifier().ReserveSteps(4);
    AddProductionSpecificYield(attr, eYield, eProductionKind);
    attr.Base().ShrinkToFit();
    attr.Modifier().ShrinkToFit();
    return attr;
}

// Linux XP2 RVA 0x2897270
GameCore::FixedPoint Instance::GetYield(GameCore::YieldTypes eYield) const {
    const auto index = Types::GetIndex(eYield);
    if (index == YieldTypes::NO_YIELD) return FixedPoint(0);
    if (!IsStateLocked()) return CalculateYield(index, false).Value();
    const auto& cached = m_aCachedYields[int(index)];
    if (cached.IsCached()) return cached.Get();
    return cached.Set(CalculateYield(index, false).Value());
}

// Linux XP2 RVA 0x2897780
void Instance::GetCityYields(GameCore::City::Instance::CityYieldsArray & yields) const {
    yields.resize(Definitions::GetYieldDefinitions().GetCount());
    for (uint i = 0; i < yields.size(); ++i) yields[i] = CalculateYield(YieldTypes(i), true);
}

// Linux XP2 RVA 0x2898780
void Instance::PostAutoArchiveCreate() {
    m_syncArchive.SetID(GetComponentID().GetBits());
    m_pCityBuildAI = Context::Globals::GetPlayer(m_eOwner.get()).GetCityManager().Find(m_cityAiId.get());
    if (m_pCityBuildAI) m_pCityBuildAI->m_pCity = this;
}

// Linux XP2 RVA 0x2894c30
void Instance::SetLocalizedName(const GameCore::LocalizationString & szName) {
    const bool renamed = m_szName.get().GetLength() && m_szName.get() != szName;
    CopyAssignment(m_szName, szName);
    if (renamed) Context::Globals::GetGame()->GetSignals().OnCityRenamed.Dispatch(*this);
    if (GetLocation().IsValid())
        Reporting::Event::Send(Reporting::Event::Type(0xd4820ab3), GetComponentID());
}

} // namespace GameCore::City
