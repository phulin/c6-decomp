#pragma once
#include "GameCore/Player/Resources.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/City/Resources.inl"
#include "GameCore/Player/ComponentIDNotEqual.inl"
#include "GameCore/Map/Player/Visibility/PlayerTypeCount.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "GameCore/Definition/Improvement_ValidResource.inl"
#include "GameCore/Definition/Improvement.inl"
#include "Types/Vector.inl"
#include "GameCore/Player/ResourceSource.inl"
#include "GameCore/Player/ResourceSourceSummary.inl"
#include "GameCore/Definition/Resource_Consumption.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Resource.inl"
#include "RecycledIDContainer.inl"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Map/Plot/TerrainAccess.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "FixedPointT.inl"
#include "ASL/StdLib/Sort.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Map/Resource/Manager.hpp"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Player/ResourcesAccess.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/BuildingRegionalRange.inl"
#include "GameCore/Definition/ResourcePower.inl"
#include "GameCore/Definition/BuildingPower.inl"
#include "GameCore/City/IInstance.inl"
#include "GameCore/City/IInstanceID.inl"
#include "GameCore/Definition/Building.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/City/Instance.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Interfaces/IScriptSystem1.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Definition/Resource_Condition.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/IndexList.inl"
#include "FAutoArchiveClassContainer.inl"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/CityResource.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Player/Visibility/VisibilityMask.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Eras.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Definition/Building_ResourceCost.inl"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/ResourceUsageType.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "AutoVariableString.hpp"
#include "AutoVariable/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Unit/RockBand.hpp"
namespace GameCore::Player {
inline bool Resources::IsPreventHarvestResource() const {
    return m_iPreventHarvestResource.get() > 0;
}
}
namespace GameCore::Player {
inline bool Resources::IsObsolete(ResourceTypes resource) const {
    if (resource != ResourceTypes(-1)) {
        const auto * const pkResourceInfo = GameCore::Definitions::GetResourceDefinitions().Find(static_cast<uint>(resource));
        if (pkResourceInfo != nullptr) {
            const auto * const pkConsumption = GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(pkResourceInfo->GetTypeHash());
            if (pkConsumption != nullptr) {
                const GameCore::Definition::Technology * const pkTechInfo = pkConsumption->GetTechnologyReference();
                if (pkTechInfo != nullptr) {
                    const TechTypes eTech = static_cast<TechTypes>(pkTechInfo->GetCollectionIndex());
                    (void)m_pPlayer->GetTechs().HasTech(eTech);
                }
            }
        }
    }
    return false;
}
}
namespace GameCore::Player {
inline void Resources::OnImprovementDestroyed(GameCore::Map::Plot::Instance * plot, GameCore::PlayerTypes previousOwner, ImprovementTypes improvement, bool wasPillaged) {
    (void)previousOwner;
    if (plot == nullptr || plot->GetOwner() != GetPlayer().GetID() || wasPillaged) return;
    const ResourceTypes newResource = GetResourceExtractableAt(plot, ImprovementTypes(-1));
    const ResourceTypes oldResource = GetResourceExtractableAt(plot, improvement);
    HandleResourceChangeOnTile(plot, oldResource, newResource);
}
}
namespace GameCore::Player {
inline void Resources::SetFullAccessOneStrategic(bool bNewValue) {
    m_bFullAccessOneStrategic = bNewValue;
}
}
namespace GameCore::Player {
inline void Resources::ChangePreventHarvestResource(int iChange) {
    m_iPreventHarvestResource += iChange;
}
}
namespace GameCore::Player {
inline const GameCore::Player::CityResourceAllocationArray & Resources::GetCityResourceAllocation() const {
    return m_aLuxuryAllocations.get();
}
}
namespace GameCore::Player {
inline int Resources::IsFullAccessOneStrategic() const {
    return m_bFullAccessOneStrategic.get();
}
}
namespace GameCore::Player {
inline GameCore::FixedPoint Resources::GetResourceAccumulationPerTurn(GameCore::ResourceTypes resource) const {
    return m_aAccumulatedResourcePerTurn.get()[static_cast<int>(resource)];
}
}
namespace GameCore::Player {
inline GameCore::FixedPoint Resources::GetPowerResourceDemandPerTurn(GameCore::ResourceTypes resource) const {
    return m_aPowerResourceDemandPerTurn.get()[static_cast<int>(resource)];
}
}
namespace GameCore::Player {
inline void Resources::ChangeAccumulatedResourcesPerTurn(ResourceTypes eResource, int iDelta) {
    if (eResource == ResourceTypes(-1)) return;
    const int index = static_cast<int>(eResource);
    if (index >= static_cast<int>(Definitions::GetResourceDefinitions().GetCount())) return;
    m_aAccumulatedResourcePerTurn.edit()[index] += FixedPoint(iDelta);
}
}
namespace GameCore::Player {
inline int Resources::IsNoCapResource(ResourceTypes eResource) const {
    const int index = static_cast<int>(eResource);
    if (index < 0) return 0;
    const auto& resources = m_aiNoCapResources.get();
    return static_cast<uint>(index) < resources.size() ? resources[index] > 0 : 0;
}
}
namespace GameCore::Player {
inline int Resources::CalculateExcessLuxuries() const {
    int excess = 0;
    const auto& resources = Definitions::GetResourceDefinitions();
    for (auto it = resources.begin(); it != resources.end(); ++it) {
        const auto type = static_cast<ResourceTypes>((*it)->GetCollectionIndex());
        if (Definition::Utility::IsResourceLuxury(type) &&
            Map::Resource::Manager::CanAccessResourceForAmenities(GetPlayer(), type) &&
            GetAvailableResourceAmount(type, true) >= 2)
            excess += GetAvailableResourceAmount(type, true) - 1;
    }
    return excess < 0 ? 0 : excess;
}
}
namespace GameCore::Player {
inline void Resources::GetImportedResourcesPerTurn(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & amounts) const {
    amounts.clear();
    amounts.resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    for (const auto * const pkResourceInfo : GameCore::Definitions::GetResourceDefinitions()) {
        if (pkResourceInfo == nullptr) continue;
        const ResourceTypes resource = static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex());
        amounts[static_cast<int>(resource)] += GetResourceImportedExtracted(resource);
    }
}
}
namespace GameCore::Player {
inline int Resources::GetExtraAmenitiesPerOwnedLuxuryResource() const {
    return m_iExtraAmenitiesPerOwnedLuxuryResource.get();
}
}
namespace GameCore::Player {
inline int Resources::GetExtraAmenitiesPerOwnedBonusResource() const {
    return m_iExtraAmenitiesPerOwnedBonusResource.get();
}
}
namespace GameCore::Player {
inline int Resources::GetExtraAccumulationModifier(GameCore::ResourceTypes eResource) const {
    return eResource == ResourceTypes::NO_RESOURCE ? 0 : m_aiExtraAccumulationModifier.get()[static_cast<uint>(eResource)];
}
}
namespace GameCore::Player {
inline int Resources::GetResourceExportedExtracted(ResourceTypes resource) const {
    if (resource == ResourceTypes(-1)) return 0;
    const auto index = Definitions::GetResourceDefinitions().FindIndex(static_cast<uint>(resource));
    return m_iExportResourceExtracted.get()[index];
}
}
namespace GameCore::Player {
inline void Resources::ChangeExportResourceExtracted(ResourceTypes resource, int amount) {
    if (resource == ResourceTypes(-1)) return;
    const auto index = Definitions::GetResourceDefinitions().FindIndex(static_cast<uint>(resource));
    auto& value = m_iExportResourceExtracted.edit()[index];
    value = static_cast<int>(static_cast<uint>(value) + amount);
}
}
namespace GameCore::Player {
inline int Resources::GetReservedResourceAmount(ResourceTypes eResource) const {
    const int index = static_cast<int>(eResource);
    if (index < 0) return 0;
    const auto& resources = m_aiReservedResources.get();
    return static_cast<uint>(index) < resources.size() ? resources[index] : 0;
}
}
namespace GameCore::Player {
inline ResourceTypes Resources::GetResourceExtractableAt(const Map::Plot::Instance * plot, DistrictTypes assumedDistrict) const {
    if (!plot) return ResourceTypes(-1);
    auto assumedImprovement = ImprovementTypes(-1);
    // This overload retains only pillaged improvements in XP2.
    if (plot->GetImprovementType() != ImprovementTypes(-1) && plot->IsImprovementPillaged()) {
        assumedImprovement = plot->GetImprovementType();
    }
    return GetResourceExtractableAt(plot, assumedImprovement, assumedDistrict);
}
}
