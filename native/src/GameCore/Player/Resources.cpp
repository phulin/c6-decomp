#include "FixedPointT.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Map/Resource/Manager.hpp"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Player/Resources.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b74740
const GameCore::Player::Instance & Resources::GetPlayer() const {
    return *m_pPlayer;
}

// Linux XP2 RVA 0x2b74b50
GameCore::Player::Instance & Resources::EditPlayer() {
    return *m_pPlayer;
}

} // namespace GameCore::Player
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/CityResource.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_ValidResource.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Units.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b6c440
Resources::~Resources() { Uninitialize(); }

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2421670
void Resources::SetFullAccessOneStrategic(bool bNewValue) {
    m_bFullAccessOneStrategic = bNewValue;
}

// Linux XP2 RVA 0x242c590
void Resources::ChangePreventHarvestResource(int iChange) {
    m_iPreventHarvestResource = m_iPreventHarvestResource.get() + iChange;
}

// Linux XP2 RVA 0x27e84a0
const GameCore::Player::CityResourceAllocationArray & Resources::GetCityResourceAllocation() const {
    return m_aLuxuryAllocations.get();
}

// Linux XP2 RVA 0x2b6c640
void Resources::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
}

// Linux XP2 RVA 0x2b6da40
void Resources::ChangeFreeResources(GameCore::ResourceTypes resource, int amount) {
    ChangeResourceAmount(resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, amount);
}

// Linux XP2 RVA 0x2b74cb0
int Resources::GetExtraAmenitiesPerOwnedLuxuryResource() const {
    return m_iExtraAmenitiesPerOwnedLuxuryResource.get();
}

// Linux XP2 RVA 0x2b74cc0
int Resources::GetExtraAmenitiesPerOwnedBonusResource() const {
    return m_iExtraAmenitiesPerOwnedBonusResource.get();
}

// Linux XP2 RVA 0x2bcd3c0
int Resources::IsFullAccessOneStrategic() const {
    return m_bFullAccessOneStrategic.get();
}

// Linux XP2 RVA 0x20a12c0
GameCore::FixedPoint Resources::GetResourceAccumulationPerTurn(GameCore::ResourceTypes resource) const {
    return m_aAccumulatedResourcePerTurn.get()[static_cast<int>(resource)];
}

// Linux XP2 RVA 0x21c1450
GameCore::FixedPoint Resources::GetPowerResourceDemandPerTurn(GameCore::ResourceTypes resource) const {
    return m_aPowerResourceDemandPerTurn.get()[static_cast<int>(resource)];
}

// Linux XP2 RVA 0x2b6cf50
bool Resources::HasResource(GameCore::ResourceTypes resource, GameCore::ResourceOwnershipTypes ownership) const {
    return GetResourceAmount(resource, ownership, true) > 0;
}

// Linux XP2 RVA 0x2b6eeb0
void Resources::DoTurnResourceMaintenance() {
    m_aPowerResourceDemandPerTurn.edit().Reset();
    PayResourceMaintenanceCosts();
    SupplementCityPowerWithResources();
}

// Linux XP2 RVA 0x2b70450
int Resources::GetExtraAccumulationModifier(GameCore::ResourceTypes eResource) const {
    return eResource == ResourceTypes::NO_RESOURCE ? 0 : m_aiExtraAccumulationModifier.get()[static_cast<uint>(eResource)];
}

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2b6c8b0
ResourceTypes Resources::GetVisibleResource(ResourceTypes resource) const {
    return IsResourceVisible(resource) ? resource : ResourceTypes(-1);
}

// Linux XP2 RVA 0x2b6cc40
bool Resources::IsResourceExtractableAt(const Map::Plot::Instance * plot) const {
    return GetResourceExtractableAt(plot) != ResourceTypes(-1);
}

// Linux XP2 RVA 0x2b6cf70
int Resources::GetResourceAmount(ResourceTypes resource, ResourceOwnershipTypes ownership, bool bSubtractReserved) const {
    const int index = static_cast<int>(resource);
    const auto kind = static_cast<uint>(ownership);
    if (index < 0) return 0;
    const int count = Definitions::GetResourceDefinitions().GetCount();
    if (kind >= 3 || count <= index) return 0;
    const int amount = m_aResourceOwnership.get()[index][static_cast<int>(ownership)];
    if (kind == 0 && bSubtractReserved && GetReservedResourceAmount(resource) > 0) {
        return static_cast<int>(static_cast<uint>(amount) - GetReservedResourceAmount(resource));
    }
    return amount;
}

// Linux XP2 RVA 0x2b6d030
int Resources::GetAvailableResourceAmount(ResourceTypes resource, bool bSubtractReserved) const {
    const int index = static_cast<int>(resource);
    if (index < 0) return 0;
    if (index >= static_cast<int>(Definitions::GetResourceDefinitions().GetCount())) return 0;
    int owned = GetResourceAmount(resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, bSubtractReserved);
    owned += GetResourceAmount(resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_IMPORTED, bSubtractReserved);
    return owned;
}

// Linux XP2 RVA 0x2b6d090
void Resources::ChangeAccumulatedResourcesPerTurn(ResourceTypes eResource, int iDelta) {
    if (eResource == ResourceTypes(-1)) return;
    const int index = static_cast<int>(eResource);
    if (index >= static_cast<int>(Definitions::GetResourceDefinitions().GetCount())) return;
    m_aAccumulatedResourcePerTurn.edit()[index] += FixedPoint(iDelta);
}

// Linux XP2 RVA 0x2b6d5a0
FixedPoint Resources::GetUnitResourceDemandPerTurn(ResourceTypes resource) const {
    if (resource == ResourceTypes(-1) || static_cast<uint>(resource) >= Definitions::GetResourceDefinitions().size()) return FixedPoint(0);
    return FixedPoint(GetPlayer().GetUnits().GetResourceDemandPerTurn(resource));
}

// Linux XP2 RVA 0x2b6d6c0
void Resources::ChangePowerResourceDemandPerTurn(ResourceTypes resource, int iDelta) {
    m_pPlayer->GetID();
    m_aPowerResourceDemandPerTurn.edit()[static_cast<int>(resource)] += FixedPoint(iDelta);
}

// Linux XP2 RVA 0x2b6da30
void Resources::EndImportResource(ResourceTypes resource, int amount) {
    ChangeResourceAmount(resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_IMPORTED, static_cast<int>(0u - amount));
}

// Linux XP2 RVA 0x2b70350
int Resources::GetLuxuries(const City::Instance * pkCity) const {
    int count = 0;
    for (const auto& row : m_aLuxuryAllocations.get()) count += row.m_cityID == pkCity->GetID();
    return count;
}

// Linux XP2 RVA 0x2b70470
void Resources::ChangeExtraAmenitiesPerOwnedLuxuryResource(int iChange) {
    m_iExtraAmenitiesPerOwnedLuxuryResource = static_cast<int>(static_cast<uint>(m_iExtraAmenitiesPerOwnedLuxuryResource.get()) + iChange);
    AllocateLuxuries();
}

// Linux XP2 RVA 0x2b704b0
void Resources::ChangeExtraAmenitiesPerOwnedBonusResource(int iChange) {
    m_iExtraAmenitiesPerOwnedBonusResource = static_cast<int>(static_cast<uint>(m_iExtraAmenitiesPerOwnedBonusResource.get()) + iChange);
    AllocateLuxuries();
}

// Linux XP2 RVA 0x2b711e0
void Resources::ChangeExtraAccumulationModifier(ResourceTypes eResource, int iDelta) {
    if (eResource == ResourceTypes(-1)) return;
    auto& value = m_aiExtraAccumulationModifier.edit()[static_cast<int>(eResource)];
    value = static_cast<int>(static_cast<uint>(value) + iDelta);
}

// Linux XP2 RVA 0x2b6d7f0
void Resources::BeginExportResource(ResourceTypes resource, int amount) {
    ChangeResourceAmount(resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, static_cast<int>(0u - amount));
    ChangeResourceAmount(resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_EXPORTED, amount);
}

// Linux XP2 RVA 0x2b6d9a0
void Resources::EndExportResource(ResourceTypes resource, int amount) {
    ChangeResourceAmount(resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_EXPORTED, static_cast<int>(0u - amount));
    ChangeResourceAmount(resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, amount);
}

// Linux XP2 RVA 0x2b6d560
int Resources::GetResourceImportedExtracted(ResourceTypes resource) const {
    if (resource == ResourceTypes(-1)) return 0;
    const auto index = Definitions::GetResourceDefinitions().FindIndex(static_cast<uint>(resource));
    return m_iImportResourceExtracted.get()[index];
}

// Linux XP2 RVA 0x2b6dae0
void Resources::ChangeImportResourceExtracted(ResourceTypes resource, int amount) {
    if (resource == ResourceTypes(-1)) return;
    const auto index = Definitions::GetResourceDefinitions().FindIndex(static_cast<uint>(resource));
    auto& value = m_iImportResourceExtracted.edit()[index];
    value = static_cast<int>(static_cast<uint>(value) + amount);
}

// Linux XP2 RVA 0x2b6daa0
int Resources::GetResourceExportedExtracted(ResourceTypes resource) const {
    if (resource == ResourceTypes(-1)) return 0;
    const auto index = Definitions::GetResourceDefinitions().FindIndex(static_cast<uint>(resource));
    return m_iExportResourceExtracted.get()[index];
}

// Linux XP2 RVA 0x2b6da50
void Resources::ChangeExportResourceExtracted(ResourceTypes resource, int amount) {
    if (resource == ResourceTypes(-1)) return;
    const auto index = Definitions::GetResourceDefinitions().FindIndex(static_cast<uint>(resource));
    auto& value = m_iExportResourceExtracted.edit()[index];
    value = static_cast<int>(static_cast<uint>(value) + amount);
}

// Linux XP2 RVA 0x2b6db80
int Resources::GetFreeResourcesExtracted(ResourceTypes resource) const {
    if (resource == ResourceTypes(-1)) return 0;
    const auto index = Definitions::GetResourceDefinitions().FindIndex(static_cast<uint>(resource));
    return m_iFreeResourcesExtracted.get()[index];
}

// Linux XP2 RVA 0x2b6db30
void Resources::ChangeFreeResourcesExtracted(ResourceTypes resource, int amount) {
    if (resource == ResourceTypes(-1)) return;
    const auto index = Definitions::GetResourceDefinitions().FindIndex(static_cast<uint>(resource));
    auto& value = m_iFreeResourcesExtracted.edit()[index];
    value = static_cast<int>(static_cast<uint>(value) + amount);
}

// Linux XP2 RVA 0x2b6cff0
int Resources::GetReservedResourceAmount(ResourceTypes eResource) const {
    const int index = static_cast<int>(eResource);
    if (index < 0) return 0;
    const auto& resources = m_aiReservedResources.get();
    return static_cast<uint>(index) < resources.size() ? resources[index] : 0;
}

// Linux XP2 RVA 0x2b710b0
void Resources::ChangeReservedResourceAmount(ResourceTypes eResource, int iDelta) {
    const int index = static_cast<int>(eResource);
    if (index < 0) return;
    if (static_cast<uint>(index) >= m_aiReservedResources.get().size()) return;
    auto& value = m_aiReservedResources.edit()[index];
    value = std::max(0, static_cast<int>(static_cast<uint>(iDelta) + static_cast<uint>(value)));
}

// Linux XP2 RVA 0x2b71100
int Resources::IsBannedResource(ResourceTypes eResource) const {
    const int index = static_cast<int>(eResource);
    if (index < 0) return 0;
    const auto& resources = m_aiBannedResources.get();
    return static_cast<uint>(index) < resources.size() ? resources[index] > 0 : 0;
}

// Linux XP2 RVA 0x2b71140
void Resources::ChangeBannedResource(ResourceTypes eResource, int iDelta) {
    const int index = static_cast<int>(eResource);
    if (index < 0) return;
    if (static_cast<uint>(index) >= m_aiBannedResources.get().size()) return;
    auto& value = m_aiBannedResources.edit()[index];
    value = static_cast<int>(static_cast<uint>(value) + iDelta);
}

// Linux XP2 RVA 0x2b6ffc0
int Resources::IsNoCapResource(ResourceTypes eResource) const {
    const int index = static_cast<int>(eResource);
    if (index < 0) return 0;
    const auto& resources = m_aiNoCapResources.get();
    return static_cast<uint>(index) < resources.size() ? resources[index] > 0 : 0;
}

// Linux XP2 RVA 0x2b71190
void Resources::ChangeNoCapResource(ResourceTypes eResource, int iDelta) {
    const int index = static_cast<int>(eResource);
    if (index < 0) return;
    if (static_cast<uint>(index) >= m_aiNoCapResources.get().size()) return;
    auto& value = m_aiNoCapResources.edit()[index];
    value = static_cast<int>(static_cast<uint>(value) + iDelta);
}

// Linux XP2 RVA 0x2b6cd30
ResourceTypes Resources::GetResourceExtractableAt(const Map::Plot::Instance * plot, ImprovementTypes assumedImprovement, DistrictTypes assumedDistrict) const {
    if (!plot || plot->GetResourceType() == ResourceTypes(-1) || plot->GetResourceCount() <= 0 ||
        plot->GetOwner() != GetPlayer().GetID()) return ResourceTypes(-1);
    const auto resource = plot->GetResourceType();
    if (!IsResourceVisible(resource)) return ResourceTypes(-1);
    if (assumedDistrict != DistrictTypes(-1)) return resource;
    if (assumedImprovement == ImprovementTypes(-1)) return ResourceTypes(-1);
    const auto* improvement = Definitions::GetImprovementDefinitions().At(static_cast<uint>(assumedImprovement));
    if (improvement) {
        for (const auto* entry : improvement->GetValidResources()) {
            const auto* valid = entry ? entry->GetResourceReference() : nullptr;
            if (valid && resource == ResourceTypes(valid->GetCollectionIndex())) return resource;
        }
    }
    return ResourceTypes(-1);
}

// Linux XP2 RVA 0x2b6cc50
ResourceTypes Resources::GetResourceExtractableAt(const Map::Plot::Instance * plot) const {
    if (!plot) return ResourceTypes(-1);
    auto assumedImprovement = ImprovementTypes(-1);
    if (plot->GetImprovementType() != ImprovementTypes(-1) && !plot->IsImprovementPillaged()) {
        assumedImprovement = plot->GetImprovementType();
    }
    auto assumedDistrict = DistrictTypes(-1);
    if (plot->GetCityAttributes().GetDistrictType() != DistrictTypes(-1) && plot->GetCityAttributes().IsDistrictComplete()) {
        const auto* district = City::CManager::GetDistrictAt(plot->GetLocation());
        if (district && !district->IsPillaged()) assumedDistrict = district->GetType();
    }
    return GetResourceExtractableAt(plot, assumedImprovement, assumedDistrict);
}

// Linux XP2 RVA 0x2b6ce30
ResourceTypes Resources::GetResourceExtractableAt(const Map::Plot::Instance * plot, ImprovementTypes assumedImprovement) const {
    if (!plot) return ResourceTypes(-1);
    auto assumedDistrict = DistrictTypes(-1);
    if (plot->GetCityAttributes().GetDistrictType() != DistrictTypes(-1) && plot->GetCityAttributes().IsDistrictComplete()) {
        const auto* district = City::CManager::GetDistrictAt(plot->GetLocation());
        if (district && !district->IsPillaged()) assumedDistrict = district->GetType();
    }
    return GetResourceExtractableAt(plot, assumedImprovement, assumedDistrict);
}

// Linux XP2 RVA 0x2b6cee0
ResourceTypes Resources::GetResourceExtractableAt(const Map::Plot::Instance * plot, DistrictTypes assumedDistrict) const {
    if (!plot) return ResourceTypes(-1);
    auto assumedImprovement = ImprovementTypes(-1);
    // This overload retains only pillaged improvements in XP2.
    if (plot->GetImprovementType() != ImprovementTypes(-1) && plot->IsImprovementPillaged()) {
        assumedImprovement = plot->GetImprovementType();
    }
    return GetResourceExtractableAt(plot, assumedImprovement, assumedDistrict);
}

// Linux XP2 RVA 0x2b71320
int Resources::CalculateExcessLuxuries() const {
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

// Linux XP2 RVA 0x2b703c0
int Resources::GetNumOwnedLuxuries() const {
    int count = 0;
    for (const auto* resource : Definitions::GetResourceDefinitions()) {
        if (resource->GetResourceClassTypeHash() == 0xa9f06a65u &&
            HasResource(static_cast<ResourceTypes>(resource->GetCollectionIndex()),
                        ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED))
            ++count;
    }
    return count;
}

} // namespace GameCore::Player
