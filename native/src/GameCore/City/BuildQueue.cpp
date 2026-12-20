#include "GameCore/Types/Functions.hpp"
#include "GameCore/City/FeatureOverride.hpp"
#include "GameCore/City/DistrictBuildingProductionModifier.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueueNode.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/City/Operations/Operation.hpp"
#include "GameCore/City/Operations/XP2/Build.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/ProjectPrereq.hpp"
#include "GameCore/Definition/Project_YieldConversion.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Requirements/Results.hpp"
#include "GameCore/Rules/Economic/Shared/Instance.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x284de90
void GameCore::City::BuildQueue::DoFoundCity() {
}

// Linux XP2 RVA 0x285ce20
void GameCore::City::BuildQueue::RestoreVisibility() {
}

namespace GameCore::City {

// Linux XP2 RVA 0x284d880
void BuildQueue::RemoveAll() {
    if (GetSize()) Clear();
}

// Linux XP2 RVA 0x284db60
void BuildQueue::PopFront() {
    JustPopFront();
    DoNewFrontCheck();
}

// Linux XP2 RVA 0x285f510
GameCore::City::Instance & BuildQueue::EditCity() {
    return *m_pCity;
}

// Linux XP2 RVA 0x285f450
const GameCore::City::Instance & BuildQueue::GetCity() const {
    return *m_pCity;
}

// Linux XP2 RVA 0x285fe90
bool BuildQueue::IsEmpty() {
    return GetQueue().IsEmpty();
}

// Linux XP2 RVA 0x1fe2420
const bool BuildQueue::IsEmpty() const {
    return GetQueue().IsEmpty();
}

// Linux XP2 RVA 0x1fe5090
const GameCore::City::BuildQueueNode * BuildQueue::Front() const {
    return GetQueue().Front();
}

// Linux XP2 RVA 0x1fe48a0
const GameCore::City::BuildQueueNode * BuildQueue::Front() {
    return GetQueue().Front();
}

// Linux XP2 RVA 0x285e980
const GameCore::City::BuildQueueNode * BuildQueue::GetAt(uint uiIndex) const {
    return uiIndex < GetSize() ? GetQueue().GetAt(uiIndex) : nullptr;
}

// Linux XP2 RVA 0x285e970
uint BuildQueue::GetSize() const {
    return GetQueue().GetSize();
}

// Linux XP2 RVA 0x2854b20
uint BuildQueue::GetPreviousProductionTypeHash() const {
    return m_uiPreviousProductionTypeHash;
}

// Linux XP2 RVA 0x289c2d0
GameCore::FixedPoint BuildQueue::GetBuildingProductionModifier() const {
    return m_xBuildingProductionModifier;
}

// Linux XP2 RVA 0x285f5e0
GameCore::FixedPoint BuildQueue::GetBuildingNonWonderProductionModifier() const {
    return m_xBuildingNonWonderProductionModifier;
}

// Linux XP2 RVA 0x289c2a0
GameCore::FixedPoint BuildQueue::GetDistrictProductionModifier() const {
    return m_xDistrictProductionModifier;
}

// Linux XP2 RVA 0x289c270
GameCore::FixedPoint BuildQueue::GetCityUnitProductionModifier() const {
    return m_xCityUnitProductionModifier;
}

// Linux XP2 RVA 0x285f880
GameCore::FixedPoint BuildQueue::GetAdjacentCityRiverBuildingProductionMultiplier() const {
    return m_xAdjacentCityRiverBuildingProductionMultiplier;
}

// Linux XP2 RVA 0x285f940
GameCore::FixedPoint BuildQueue::GetAdjacentCityRiverDistrictProductionMultiplier() const {
    return m_xAdjacentCityRiverDistrictProductionMultiplier;
}

// Linux XP2 RVA 0x2855c90
int BuildQueue::GetProgress(GameCore::UnitTypes eUnit) const {
    return m_axUnitProgress[int(eUnit)].AsInt();
}

// Linux XP2 RVA 0x2855c70
int BuildQueue::GetProgress(GameCore::BuildingTypes eBuilding) const {
    return m_axBuildingProgress[int(eBuilding)].AsInt();
}

// Linux XP2 RVA 0x2855cb0
int BuildQueue::GetProgress(GameCore::DistrictTypes eDistrict) const {
    return m_axDistrictProgress[int(eDistrict)].AsInt();
}

// Linux XP2 RVA 0x2855cd0
int BuildQueue::GetProgress(GameCore::ProjectTypes eProject) const {
    return m_axProjectProgress[int(eProject)].AsInt();
}

// Linux XP2 RVA 0x241f940
void BuildQueue::ChangeProductionModifier(GameCore::BuildingTypes eBuilding, int iDelta) {
    m_axBuildingProductionMultiplier[int(eBuilding)] += FixedPoint(iDelta * 0.01f);
}

// Linux XP2 RVA 0x241ff60
void BuildQueue::ChangeProductionModifier(GameCore::UnitTypes eUnit, int iDelta) {
    m_axUnitProductionMultiplier[int(eUnit)] += FixedPoint(iDelta * 0.01f);
}

// Linux XP2 RVA 0x241fa20
void BuildQueue::ChangeProductionModifier(GameCore::DistrictTypes eDistrict, int iDelta) {
    m_axDistrictProductionMultiplier[int(eDistrict)] += FixedPoint(iDelta * 0.01f);
}

// Linux XP2 RVA 0x241fa80
void BuildQueue::ChangeProductionModifier(GameCore::ProjectTypes eProject, int iDelta) {
    if (eProject == ProjectTypes::NO_PROJECT) return;
    m_axProjectProductionMultiplier[int(eProject)] += FixedPoint(iDelta * 0.01f);
}

// Linux XP2 RVA 0x24232e0
void BuildQueue::ChangeWonderProductionModifier(int iDelta) {
    m_xWonderProductionMultiplier += FixedPoint(iDelta * 0.01f);
}

// Linux XP2 RVA 0x2422360
void BuildQueue::ChangeRiverWonderProductionModifier(int iDelta) {
    m_xRiverWonderProductionMultiplier += FixedPoint(iDelta * 0.01f);
}

// Linux XP2 RVA 0x2422310
void BuildQueue::ChangeRiverDistrictProductionModifier(int iDelta) {
    m_xRiverDistrictProductionMultiplier += FixedPoint(iDelta * 0.01f);
}

// Linux XP2 RVA 0x2428300
void BuildQueue::ChangeBuildingProductionModifier(int iDelta) {
    m_xBuildingProductionModifier += FixedPoint(iDelta * 0.01f);
}

// Linux XP2 RVA 0x2428340
void BuildQueue::ChangeBuildingNonWonderProductionModifier(int iDelta) {
    m_xBuildingNonWonderProductionModifier += FixedPoint(iDelta * 0.01f);
}

// Linux XP2 RVA 0x24283a0
void BuildQueue::ChangeCityUnitProductionModifier(int iDelta) {
    m_xCityUnitProductionModifier += FixedPoint(iDelta * 0.01f);
}

// Linux XP2 RVA 0x241f9d0
void BuildQueue::ChangeDistrictProductionModifier(int iDelta) {
    m_xDistrictProductionModifier += FixedPoint(iDelta * 0.01f);
}

// Linux XP2 RVA 0x242ad80
void BuildQueue::ChangeAdjacentCityRiverBuildingProductionModifier(int iDelta) {
    m_xAdjacentCityRiverBuildingProductionMultiplier += FixedPoint(iDelta * 0.01f);
}

// Linux XP2 RVA 0x242add0
void BuildQueue::ChangeAdjacentCityRiverDistrictProductionModifier(int iDelta) {
    m_xAdjacentCityRiverDistrictProductionMultiplier += FixedPoint(iDelta * 0.01f);
}

// Linux XP2 RVA 0x2428600
void BuildQueue::SetIgnoreStrategicResourceRequirements(bool bIgnore) {
    m_bIgnoreStrategicResourceRequirements = bIgnore;
}

// Linux XP2 RVA 0x2705c70
const bool BuildQueue::CanIgnoreStrategicResourceRequirements() const {
    return m_bIgnoreStrategicResourceRequirements;
}

// Linux XP2 RVA 0x242b4a0
void BuildQueue::ChangeStrategicResourceRequirementModifier(int iDelta) {
    m_xStrategicResourceRequirementModifier += FixedPoint(iDelta * 0.01f);
}

// Linux XP2 RVA 0x1fe6ee0
GameCore::City::BuildQueueType & BuildQueue::GetQueue() {
    return *this;
}

// Linux XP2 RVA 0x1fe6b80
const GameCore::City::BuildQueueType & BuildQueue::GetQueue() const {
    return *this;
}

// Linux XP2 RVA 0x285d290
uint BuildQueue::GetConstructionLocationListSize() const {
    return m_aiConstructionPlot.size();
}

// Linux XP2 RVA 0x285d300
uint BuildQueue::GetUnitListSize() const {
    return m_axUnitProgress.size();
}

// Linux XP2 RVA 0x285d630
uint BuildQueue::GetBuildingListSize() const {
    return m_axBuildingProgress.size();
}

// Linux XP2 RVA 0x285d700
uint BuildQueue::GetDistrictListSize() const {
    return m_axDistrictProgress.size();
}

// Linux XP2 RVA 0x285d7d0
uint BuildQueue::GetProjectListSize() const {
    return m_axProjectProgress.size();
}

// Linux XP2 RVA 0x284d8a0
void BuildQueue::Initialize(GameCore::City::Instance * pCity, GameCore::YieldTypes eYield) {
    m_pCity = pCity;
    m_eYield = eYield;
    Reset();
}

// Linux XP2 RVA 0x285e1b0
void BuildQueue::DoTurnActivate() {
    m_xProductionOverflow += m_xProductionSalvage;
    m_xProductionSalvage = 0;
    DoBuilds();
}

// Linux XP2 RVA 0x284e390
void BuildQueue::AddProgress(GameCore::FixedPoint xProgress) {
    AddProgress(xProgress, xProgress, true);
}

// Linux XP2 RVA 0x2850fc0
void BuildQueue::ClearOverflow() {
    m_xProductionOverflow = 0;
}

// Linux XP2 RVA 0x284e3e0
GameCore::BuildingTypes BuildQueue::GetCurrentProductionBuilding() const {
    const auto* node = Front();
    return node && node->eDirective == OrderTypes::ORDER_CONSTRUCT
        ? node->GetBuildingType() : BuildingTypes::NO_BUILDING;
}

// Linux XP2 RVA 0x2854ca0
GameCore::DistrictTypes BuildQueue::GetCurrentProductionDistrict() const {
    const auto* node = Front();
    return node && node->eDirective == OrderTypes::ORDER_ZONE
        ? node->GetDistrictType() : DistrictTypes::NO_DISTRICT;
}

// Linux XP2 RVA 0x2854cd0
GameCore::UnitTypes BuildQueue::GetCurrentProductionUnit() const {
    const auto* node = Front();
    return node && node->eDirective == OrderTypes::ORDER_TRAIN
        ? node->GetUnitType() : UnitTypes::NO_UNIT;
}

// Linux XP2 RVA 0x2854d00
GameCore::ProjectTypes BuildQueue::GetCurrentProductionProject() const {
    const auto* node = Front();
    return node && node->eDirective == OrderTypes::ORDER_ADVANCE
        ? node->GetProjectType() : ProjectTypes::NO_PROJECT;
}

// Linux XP2 RVA 0x2854d30
uint BuildQueue::GetCurrentProductionTypeModifier() const {
    const auto* node = Front();
    return node && node->eDirective == OrderTypes::ORDER_TRAIN
        ? static_cast<uint>(node->GetMilitaryFormationType()) : static_cast<uint>(-1);
}

// Linux XP2 RVA 0x285f600
GameCore::FixedPoint BuildQueue::GetBuildingProductionMultiplier(GameCore::BuildingTypes eBuilding) const {
    return m_axBuildingProductionMultiplier[int(eBuilding)];
}

// Linux XP2 RVA 0x285f640
GameCore::FixedPoint BuildQueue::GetDistrictProductionMultiplier(GameCore::DistrictTypes eDistrict) const {
    return m_axDistrictProductionMultiplier[int(eDistrict)];
}

// Linux XP2 RVA 0x2855980
void BuildQueue::AddDistrictBuildingModifier(GameCore::DistrictTypes eDistrictType, int iModifier) {
    m_aDistrictBuildingProductionModifiers.push_back({eDistrictType, iModifier});
}

// Linux XP2 RVA 0x28570f0
bool BuildQueue::HasBeenPlaced(GameCore::BuildingTypes eBuilding) const {
    return static_cast<uint>(eBuilding) < m_aiConstructionPlot.size() && m_aiConstructionPlot[int(eBuilding)] >= 0;
}

// Linux XP2 RVA 0x2857740
bool BuildQueue::HasBeenPlaced(GameCore::DistrictTypes eDistrict) const {
    return static_cast<uint>(eDistrict) < m_aiZoningPlot.size() && m_aiZoningPlot[int(eDistrict)] >= 0;
}

// Linux XP2 RVA 0x28525e0
bool BuildQueue::Add(const GameCore::City::Operations::Request & kRequest) {
    return Add(kRequest, kRequest.eInsertMode, kRequest.iQueueDestinationLocation,
               kRequest.iQueueSourceLocation);
}

// Linux XP2 RVA 0x285a170
void BuildQueue::CheckActiveProduction() {
    if (GetCity().IsDelayedDeath()) return;
    DoNewFrontCheck();
    CheckProduction();
}

// Linux XP2 RVA 0x2855900
int BuildQueue::GetConstructionPlot(GameCore::BuildingTypes eBuilding) const {
    return static_cast<uint>(eBuilding) < m_aiConstructionPlot.size() ? m_aiConstructionPlot[int(eBuilding)] : -1;
}

// Linux XP2 RVA 0x2858710
void BuildQueue::SetConstructionPlot(GameCore::BuildingTypes eBuilding, int plotID) {
    if (static_cast<uint>(eBuilding) < m_aiConstructionPlot.size())
        m_aiConstructionPlot[int(eBuilding)] = static_cast<short>(plotID);
}

// Linux XP2 RVA 0x2855940
int BuildQueue::GetZoningPlot(GameCore::DistrictTypes eDistrict) const {
    return static_cast<uint>(eDistrict) < m_aiZoningPlot.size() ? m_aiZoningPlot[int(eDistrict)] : -1;
}

// Linux XP2 RVA 0x28587e0
void BuildQueue::SetZoningPlot(GameCore::DistrictTypes eDistrict, int plotID) {
    if (static_cast<uint>(eDistrict) < m_aiZoningPlot.size())
        m_aiZoningPlot[int(eDistrict)] = static_cast<short>(plotID);
}

// Linux XP2 RVA 0x242d020
void BuildQueue::ChangeWonderAdjacentNaturalWonderProductionModifier(int iDelta, GameCore::FeatureTypes eFeature) {
    m_axWonderAdjacentNaturalWonderProductionModifier[int(eFeature)] += FixedPoint(iDelta * 0.01f);
}

// Linux XP2 RVA 0x242b630
void BuildQueue::ChangeDistrictAdjacentNaturalWonderProductionModifier(int iDelta, GameCore::FeatureTypes eFeature) {
    m_axDistrictAdjacentNaturalWonderProductionModifier[int(eFeature)] += FixedPoint(iDelta * 0.01f);
}

// Linux XP2 RVA 0x285fb30
GameCore::FixedPoint BuildQueue::GetCorpsArmiesProductionDiscount(GameCore::UnitTypes eUnit) const {
    return m_axCorpsArmyDiscount[int(eUnit)];
}

// Linux XP2 RVA 0x2420040
void BuildQueue::ChangeCorpsArmiesProductionDiscount(GameCore::UnitTypes eUnit, int iDelta) {
    m_axCorpsArmyDiscount[int(eUnit)] += FixedPoint(iDelta * 0.01f);
}

// Linux XP2 RVA 0x285c160
void BuildQueue::SetModifierValidFeatureDistricts(GameCore::DistrictTypes eNewDistrict, GameCore::FeatureTypes eNewFeature) {
    m_aFeatureOverrides.push_back({eNewDistrict, eNewFeature});
}

// Linux XP2 RVA 0x285c180
GameCore::City::FeatureOverrideList BuildQueue::GetModifierValidFeatureDistricts() const {
    return m_aFeatureOverrides;
}

// Linux XP2 RVA 0x2423210
void BuildQueue::SetModifierValidFeatureWonders(GameCore::FeatureTypes eFeature, bool valid) {
    m_abFeaturesValidWonders[int(eFeature)] = valid;
}

// Linux XP2 RVA 0x2857130
bool BuildQueue::GetValidFeatureForWonder(GameCore::FeatureTypes eFeature) const {
    return static_cast<uint>(eFeature) < m_abFeaturesValidWonders.size() && m_abFeaturesValidWonders[int(eFeature)];
}

// Linux XP2 RVA 0x285c270
bool BuildQueue::RemoveBuilding(GameCore::BuildingTypes eBuilding) {
    if (!JustRemoveBuilding(eBuilding)) return false;
    DoNewFrontCheck();
    return true;
}

// Linux XP2 RVA 0x28588b0
void BuildQueue::ChangeExtraUnitCopy(GameCore::UnitTypes eUnit, int iChange) {
    if (static_cast<uint>(eUnit) < m_aiExtraUnitCopy.size())
        m_aiExtraUnitCopy[int(eUnit)] += iChange;
}

// Linux XP2 RVA 0x284db80
void BuildQueue::JustPopFront() {
    OnRemoveFrontEntry();
    GetQueue().PopFront();
    if (GetQueue().GetSize()) m_bRequiresFrontCheck = true;
}

// Linux XP2 RVA 0x284dff0
GameCore::City::ProductionKind BuildQueue::GetCurrentProductionKind() const {
    if (GetCurrentProductionBuilding() != BuildingTypes::NO_BUILDING) return ProductionKind::BUILDING;
    if (GetCurrentProductionUnit() != UnitTypes::NO_UNIT) return ProductionKind::UNIT;
    if (GetCurrentProductionDistrict() != DistrictTypes::NO_DISTRICT) return ProductionKind::DISTRICT;
    return static_cast<ProductionKind>(-1);
}

// Linux XP2 RVA 0x285b610
int BuildQueue::GetConstructionPlot(GameCore::DistrictTypes eDistrict) const {
    const auto index = GameCore::Types::GetIndex(eDistrict);
    return index == DistrictTypes::NO_DISTRICT ? -1 : GetZoningPlot(index);
}

} // namespace GameCore::City

// Linux XP2 RVA 0x285e1f0
void GameCore::City::BuildQueue::DoTurnDeactivate() {}
