#pragma once
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.parts/Build.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Bonuses.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Initializer.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitUpgrade.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/XP2/CityOperations/XP2_City_Operations_Build.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_ResourceCost.parts/Building_ResourceCost.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveDistrict.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_MODE.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProjectPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_YieldConversion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_ResourceCost.parts/Project_ResourceCost.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_BuildingCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/DistrictPopulationParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/OuterDefenseCooldown.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Resource_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Economic_Shared.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Reconstruction/inc/GameCore/Rules/Movement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Reconstruction/inc/GameCore/Rules/Appeal/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Appeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Reconstruction/inc/GameCore/Rules/Cities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Cities.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Cities_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveBuilding.parts/MutuallyExclusiveBuilding.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingExclusions.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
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
