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
