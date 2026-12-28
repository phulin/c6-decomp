#pragma once
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/BuildQueue.inl"
#include "GameCore/City/BuildQueueNode.hpp"
#include "AutoVariable/ToString.inl"
#include "GameCore/Map/Plot/RiverAccess.inl"
#include "GameCore/City/Operations/Build.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/City/BuildQueueCity.inl"
#include "Types/Vector.inl"
#include "Types/VectorAt.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Player/Initializer.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "GameCore/Definition/UnitUpgrade.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Context/Logging.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/City/FeatureOverride.hpp"
#include "GameCore/City/DistrictBuildingProductionModifier.hpp"
#include "GameCore/City/CManager.hpp"
#include "AutoVariableString.hpp"
#include "GameAttribute.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Combat.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/City/IInstance.inl"
#include "GameCore/City/Instance.inl"
#include "GameCore/City/Manager.hpp"
#include "GameCore/City/Placement.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Parameters.inl"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/City/Operations/Operation.hpp"
#include "GameCore/City/Operations/XP2/Build.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/Building_ResourceCost.inl"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Definition/MutuallyExclusiveDistrict.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Project_XP1.hpp"
#include "GameCore/Definition/ProjectReference.hpp"
#include "GameCore/Definition/Project_MODE.hpp"
#include "GameCore/Definition/Project_XP2.hpp"
#include "GameCore/Definition/ProjectPrereq.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/DistrictReplace.hpp"
#include "GameCore/Definition/Project_YieldConversion.hpp"
#include "GameCore/Definition/Project_ResourceCost.inl"
#include "GameCore/Definition/Project_BuildingCost.hpp"
#include "GameCore/Definition/Government.hpp"
#include "GameCore/Definition/GovernmentTier.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Resource.inl"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/UnitReference.hpp"
#include "GameCore/Definition/BuildingReference.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Game/DistrictPopulationParameters.inl"
#include "GameCore/Game/OuterDefenseCooldown.inl"
#include "GameCore/HashID.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Terrain/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Map/Resource/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Map/Terrain/CoastalLowlandDataModel.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Requirements/Results.hpp"
#include "GameCore/Rules/Economic/Shared/Instance.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Units/Functions.hpp"
#include "GameCore/Rules/Units/Instance.hpp"
#include "GameCore/Rules/Movement/Functions.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Rules/Appeal/Functions.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Rules/Cities/Functions.hpp"
#include "GameCore/Rules/Cities/Instance.hpp"
#include "GameCore/Rules/Cities/Shared/Instance.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuilding.inl"
#include "GameCore/Definition/BuildingExclusions.inl"
#include "Data/TypedVariant.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
namespace GameCore::City {
inline const bool BuildQueue::IsEmpty() const {
    return GetQueue().IsEmpty();
}
}
namespace GameCore::City {
inline const GameCore::City::BuildQueueNode * BuildQueue::Front() const {
    return GetQueue().Front();
}
}
namespace GameCore::City {
inline const GameCore::City::BuildQueueNode * BuildQueue::Front() {
    return GetQueue().Front();
}
}
namespace GameCore::City {
inline const GameCore::City::BuildQueueNode * BuildQueue::GetAt(uint uiIndex) const {
    return uiIndex < GetSize() ? GetQueue().GetAt(uiIndex) : nullptr;
}
}
namespace GameCore::City {
inline uint BuildQueue::GetSize() const {
    return GetQueue().GetSize();
}
}
namespace GameCore::City {
inline GameCore::FixedPoint BuildQueue::GetBuildingProductionModifier() const {
    return m_xBuildingProductionModifier;
}
}
namespace GameCore::City {
inline GameCore::FixedPoint BuildQueue::GetDistrictProductionModifier() const {
    return m_xDistrictProductionModifier;
}
}
namespace GameCore::City {
inline GameCore::FixedPoint BuildQueue::GetCityUnitProductionModifier() const {
    return m_xCityUnitProductionModifier;
}
}
namespace GameCore::City {
inline void BuildQueue::ChangeWonderProductionModifier(int iDelta) {
    m_xWonderProductionMultiplier += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::City {
inline void BuildQueue::ChangeRiverWonderProductionModifier(int iDelta) {
    m_xRiverWonderProductionMultiplier += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::City {
inline void BuildQueue::ChangeRiverDistrictProductionModifier(int iDelta) {
    m_xRiverDistrictProductionMultiplier += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::City {
inline void BuildQueue::ChangeBuildingProductionModifier(int iDelta) {
    m_xBuildingProductionModifier += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::City {
inline void BuildQueue::ChangeBuildingNonWonderProductionModifier(int iDelta) {
    m_xBuildingNonWonderProductionModifier += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::City {
inline void BuildQueue::ChangeCityUnitProductionModifier(int iDelta) {
    m_xCityUnitProductionModifier += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::City {
inline void BuildQueue::ChangeDistrictProductionModifier(int iDelta) {
    m_xDistrictProductionModifier += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::City {
inline void BuildQueue::ChangeAdjacentCityRiverBuildingProductionModifier(int iDelta) {
    m_xAdjacentCityRiverBuildingProductionMultiplier += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::City {
inline void BuildQueue::ChangeAdjacentCityRiverDistrictProductionModifier(int iDelta) {
    m_xAdjacentCityRiverDistrictProductionMultiplier += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::City {
inline void BuildQueue::SetIgnoreStrategicResourceRequirements(bool bIgnore) {
    m_bIgnoreStrategicResourceRequirements = bIgnore;
}
}
namespace GameCore::City {
inline const bool BuildQueue::CanIgnoreStrategicResourceRequirements() const {
    return m_bIgnoreStrategicResourceRequirements;
}
}
namespace GameCore::City {
inline void BuildQueue::ChangeStrategicResourceRequirementModifier(int iDelta) {
    m_xStrategicResourceRequirementModifier += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::City {
inline void BuildQueue::ChangeWonderAdjacentNaturalWonderProductionModifier(int iDelta, GameCore::FeatureTypes eFeature) {
    m_axWonderAdjacentNaturalWonderProductionModifier[int(eFeature)] += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::City {
inline void BuildQueue::ChangeDistrictAdjacentNaturalWonderProductionModifier(int iDelta, GameCore::FeatureTypes eFeature) {
    m_axDistrictAdjacentNaturalWonderProductionModifier[int(eFeature)] += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::City {
inline void BuildQueue::ChangeCorpsArmiesProductionDiscount(GameCore::UnitTypes eUnit, int iDelta) {
    m_axCorpsArmyDiscount[int(eUnit)] += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::City {
inline void BuildQueue::SetModifierValidFeatureWonders(GameCore::FeatureTypes eFeature, bool valid) {
    m_abFeaturesValidWonders[int(eFeature)] = valid;
}
}
namespace GameCore::City {
inline bool BuildQueue::PreCreateCanalConnection(const GameCore::Definition::District & districtDefinition,
    const GameCore::PlotCoord & kLocation, const GameCore::PlotCoord & kCanalLocation) {
    auto* map = GameCore::Context::Globals::EditMap();
    auto* pkPlot = map->EditPlot(kLocation);
    auto* pkCanalPlot = map->EditPlot(kCanalLocation);
    if (GameCore::Rules::Cities::Get().CanHaveCanal(pkPlot, pkCanalPlot, true) &&
        GameCore::Map::Resource::Manager::CanCityAutoHarvestResource(pkPlot, GetCity(), false)) {
        auto* resourceMap = GameCore::Context::Globals::EditMap();
        auto& resourceBuilder = resourceMap->GetResourceBuilder();
        auto* plot = GameCore::Context::Globals::EditMap()->EditPlot(kLocation);
        resourceBuilder.SetResourceType(plot,
            GameCore::ResourceTypes::NO_RESOURCE, 0);
    }
    return PreCreateDistrict(districtDefinition, kLocation);
}
}
inline void GameCore::City::BuildQueue::DoTurnDeactivate() {}
namespace GameCore::City {
inline GameCore::FixedPoint BuildQueue::GetCurrentBuildProgress() const {
    FixedPoint progress(0);
    const auto* node = Front();
    if (!node) return progress;
    switch (node->eDirective) {
    case OrderTypes::ORDER_TRAIN: progress = m_axUnitProgress[int(node->GetUnitType())]; break;
    case OrderTypes::ORDER_CONSTRUCT: progress = m_axBuildingProgress[int(node->GetBuildingType())]; break;
    case OrderTypes::ORDER_ZONE: progress = m_axDistrictProgress[int(node->GetDistrictType())]; break;
    case OrderTypes::ORDER_ADVANCE: progress = m_axProjectProgress[int(node->GetProjectType())]; break;
    default: break;
    }
    return progress;
}
}
namespace GameCore::City {
inline int BuildQueue::GetCurrentBuildProgressRequired() const {
    Context::Globals::GetPlayer(GetCity().GetOwner());
    const auto* node = Front();
    if (!node) return 0;
    switch (node->eDirective) {
    case OrderTypes::ORDER_TRAIN: {
        const auto formation = node->GetMilitaryFormationType();
        return GetUnitProductionCost(node->GetUnitType(), formation);
    }
    case OrderTypes::ORDER_CONSTRUCT:
        return GetBuildingProductionCost(node->GetBuildingType(), FeatureTypes(-1), ResourceTypes(-1));
    case OrderTypes::ORDER_ZONE:
        return GetDistrictProductionCost(node->GetDistrictType(), FeatureTypes(-1), ResourceTypes(-1));
    case OrderTypes::ORDER_ADVANCE:
        return GetProjectProductionCost(node->GetProjectType());
    default: return 0;
    }
}
}
namespace GameCore::City {
inline bool BuildQueue::IsBuildingQueued(GameCore::BuildingTypes eBuilding) const {
    for (auto it = Begin(); it != End(); ++it)
        if (it->GetOrderType() == OrderTypes::ORDER_CONSTRUCT && it->GetBuildingType() == eBuilding) return true;
    return false;
}
}
inline void GameCore::City::BuildQueue::DoFoundCity() {
}
inline void GameCore::City::BuildQueue::RestoreVisibility() {
}
namespace GameCore::City {
inline bool BuildQueue::IsEmpty() {
    return GetQueue().IsEmpty();
}
}
namespace GameCore::City {
inline GameCore::FixedPoint BuildQueue::GetBuildingNonWonderProductionModifier() const {
    return m_xBuildingNonWonderProductionModifier;
}
}
namespace GameCore::City {
inline GameCore::FixedPoint BuildQueue::GetAdjacentCityRiverBuildingProductionMultiplier() const {
    return m_xAdjacentCityRiverBuildingProductionMultiplier;
}
}
namespace GameCore::City {
inline GameCore::FixedPoint BuildQueue::GetAdjacentCityRiverDistrictProductionMultiplier() const {
    return m_xAdjacentCityRiverDistrictProductionMultiplier;
}
}
namespace GameCore::City {
inline void BuildQueue::ChangeProductionModifier(GameCore::BuildingTypes eBuilding, int iDelta) {
    m_axBuildingProductionMultiplier[int(eBuilding)] += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::City {
inline void BuildQueue::ChangeProductionModifier(GameCore::UnitTypes eUnit, int iDelta) {
    m_axUnitProductionMultiplier[int(eUnit)] += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::City {
inline void BuildQueue::ChangeProductionModifier(GameCore::DistrictTypes eDistrict, int iDelta) {
    m_axDistrictProductionMultiplier[int(eDistrict)] += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::City {
inline void BuildQueue::ChangeProductionModifier(GameCore::ProjectTypes eProject, int iDelta) {
    if (eProject == ProjectTypes::NO_PROJECT) return;
    m_axProjectProductionMultiplier[int(eProject)] += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::City {
inline GameCore::FixedPoint BuildQueue::GetBuildingProductionMultiplier(GameCore::BuildingTypes eBuilding) const {
    return m_axBuildingProductionMultiplier[int(eBuilding)];
}
}
namespace GameCore::City {
inline GameCore::FixedPoint BuildQueue::GetDistrictProductionMultiplier(GameCore::DistrictTypes eDistrict) const {
    return m_axDistrictProductionMultiplier[int(eDistrict)];
}
}
namespace GameCore::City {
inline void BuildQueue::SetConstructionPlot(GameCore::BuildingTypes eBuilding, int plotID) {
    if (static_cast<uint>(eBuilding) < m_aiConstructionPlot.size())
        m_aiConstructionPlot[int(eBuilding)] = static_cast<short>(plotID);
}
}
namespace GameCore::City {
inline void BuildQueue::SetZoningPlot(GameCore::DistrictTypes eDistrict, int plotID) {
    if (static_cast<uint>(eDistrict) < m_aiZoningPlot.size())
        m_aiZoningPlot[int(eDistrict)] = static_cast<short>(plotID);
}
}
namespace GameCore::City {
inline GameCore::FixedPoint BuildQueue::GetCorpsArmiesProductionDiscount(GameCore::UnitTypes eUnit) const {
    return m_axCorpsArmyDiscount[int(eUnit)];
}
}
namespace GameCore::City {
inline GameCore::City::FeatureOverrideList BuildQueue::GetModifierValidFeatureDistricts() const {
    return m_aFeatureOverrides;
}
}
namespace GameCore::City {
inline bool BuildQueue::CheckIfBuildFinished(GameCore::City::BuildQueue::BuildProgressStatus & kCompletetionStatus) {
    const auto* node = Front();
    if (!node) return false;
    switch (node->eDirective) {
    case OrderTypes::ORDER_TRAIN: return CheckIfUnitFinished(node, kCompletetionStatus);
    case OrderTypes::ORDER_CONSTRUCT: return CheckIfBuildingFinished(node, kCompletetionStatus);
    case OrderTypes::ORDER_ZONE: return CheckIfDistrictFinished(node, kCompletetionStatus);
    case OrderTypes::ORDER_ADVANCE: return CheckIfProjectFinished(node, kCompletetionStatus);
    default: break;
    }
    return false;
}
}
namespace GameCore::City {
inline GameCore::FixedPoint BuildQueue::GetUnitProductionMultiplier(GameCore::UnitTypes eUnit) const {
    const auto base = Context::Globals::GetPlayer(GetCity().GetOwner()).GetUnits().GetUnitProductionMultiplier(eUnit);
    return base + m_axUnitProductionMultiplier[int(eUnit)];
}
}
namespace GameCore::City {
inline GameCore::FixedPoint BuildQueue::GetProductionYield(GameCore::City::ProductionKind eProductionKind) const {
    return GetCity().GetYield(m_eYield, eProductionKind);
}
}
namespace GameCore::City {
inline GameCore::DistrictTypes BuildQueue::GetRequiredDistrict(GameCore::BuildingTypes eBuildingType) {
    const auto* def = Definitions::GetBuildingDefinitions().At(uint(eBuildingType));
    const auto* district = def ? def->GetPrereqDistrictReference() : nullptr;
    return district ? DistrictTypes(district->GetCollectionIndex()) : DistrictTypes::NO_DISTRICT;
}
}
namespace GameCore::City {
inline void BuildQueue::PushFront(const GameCore::City::Operations::Operation & kNode) {
    OnRemoveFrontEntry();
    BuildQueueNode node;
    CopyFromOperationNode(node, kNode);
    GetQueue().PushFront(node);
    m_bRequiresFrontCheck = true;
    DoNewFrontCheck();
}
}
namespace GameCore::City {
inline void BuildQueue::CopyFromOperationNode(GameCore::City::BuildQueueNode & kDestNode, const GameCore::City::Operations::Operation & kSourceNode) {
    const auto* params = Operations::Build::GetParameters(kSourceNode);
    kDestNode.eDirective = OrderTypes(kSourceNode.eDirective);
    kDestNode.eUnitType = params->eUnitType;
    kDestNode.eBuildingType = params->eBuildingType;
    kDestNode.eDistrictType = params->eDistrictType;
    kDestNode.eProjectType = params->eProjectType;
    kDestNode.eMilitaryFormationType = params->eMilitaryFormationType;
    kDestNode.uiModifiers = params->uiModifiers;
    kDestNode.kLocation = params->kLocation;
}
}
inline void GameCore::City::BuildQueue::RestoreVisualState() {}
namespace GameCore::City {
inline bool BuildQueue::Add(const GameCore::City::Operations::Request & kRequest) {
    return Add(kRequest, kRequest.eInsertMode, kRequest.iQueueDestinationLocation,
               kRequest.iQueueSourceLocation);
}
}
namespace GameCore::City {
inline int BuildQueue::NumEntries(GameCore::UnitTypes eUnit) const {
    const auto index = Types::GetIndex(eUnit);
    if (GetSize() == 0) return 0;
    uint i = 0;
    int count = 0;
    do {
        const auto* node = GetAt(i);
        if (node->eDirective == OrderTypes::ORDER_TRAIN && node->GetUnitType() == index) ++count;
        ++i;
    } while (i < GetSize());
    return count;
}
}
namespace GameCore::City {
inline int BuildQueue::NumEntries(GameCore::DistrictTypes eDistrict) const {
    const auto index = Types::GetIndex(eDistrict);
    if (GetSize() == 0) return 0;
    uint i = 0;
    int count = 0;
    do {
        const auto* node = GetAt(i);
        if (node->eDirective == OrderTypes::ORDER_ZONE && node->GetDistrictType() == index) ++count;
        ++i;
    } while (i < GetSize());
    return count;
}
}
namespace GameCore::City {
inline int BuildQueue::NumEntries(GameCore::ProjectTypes eProject) const {
    const auto index = Types::GetIndex(eProject);
    if (GetSize() == 0) return 0;
    uint i = 0;
    int count = 0;
    do {
        const auto* node = GetAt(i);
        if (node->eDirective == OrderTypes::ORDER_ADVANCE && node->GetProjectType() == index) ++count;
        ++i;
    } while (i < GetSize());
    return count;
}
}
namespace GameCore::City {
inline int BuildQueue::NumEntries(GameCore::HashID eProductionHash) const {
    if (!eProductionHash.IsHash()) return 0;
    if (const auto* def = Definitions::GetBuildingDefinitions().Find(eProductionHash))
        return NumEntries(BuildingTypes(def->GetCollectionIndex()));
    if (const auto* def = Definitions::GetUnitDefinitions().Find(eProductionHash))
        return NumEntries(UnitTypes(def->GetCollectionIndex()));
    if (const auto* def = Definitions::GetDistrictDefinitions().Find(eProductionHash))
        return NumEntries(DistrictTypes(def->GetCollectionIndex()));
    if (const auto* def = Definitions::GetProjectDefinitions().Find(eProductionHash))
        return NumEntries(ProjectTypes(def->GetCollectionIndex()));
    return 0;
}
}
namespace GameCore::City {
inline void BuildQueue::RemoveDistrict(GameCore::District::Instance * pkDistrict) {
    if (!pkDistrict || pkDistrict->IsComplete()) return;
    const auto type = pkDistrict->GetType();
    RemoveDistrictProgress(pkDistrict);
    EditCity().EditDistricts().Destroy(pkDistrict);
    JustRemoveDistrict(type);
}
}
