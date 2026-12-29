#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.parts/Improvement_ValidResource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSourceSummary.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.parts/Resource_Consumption.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Resource_Manager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingRegionalRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.parts/ResourcePower.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/BuildingPower.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Condition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.parts/Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_ResourceCost.parts/Building_ResourceCost.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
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
