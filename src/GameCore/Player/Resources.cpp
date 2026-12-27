#include "GameCore/Player/ComponentIDNotEqual.inl"
#include "GameCore/Map/Player/Visibility/PlayerTypeCount.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "GameCore/City/Resources.inl"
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
#include <EASTL/sort.h>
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

// XP2 reads the city ID without an exception edge while visiting purchased plots.
template const uint& FAutoVariable<uint, GameCore::City::IInstance>::get() const;

// XP2 looks up Resource definitions without an exception cleanup.
template GameCore::Definition::Resource* const& std::vector<GameCore::Definition::Resource*>::operator[](size_t) const;

namespace GameCore::Player {

// Linux XP2 RVA 0x2b6bd70
Resources::Resources(const GameCore::Player::Instance *)
    : m_syncArchive(*this, AutoVariableString("Player::Resources"), AutoVariable::GetSyncManager()),
      m_aFreeResourceVisibility(AutoVariableString("m_aFreeResourceVisibility"), m_syncArchive),
      m_iExtraAmenitiesPerOwnedLuxuryResource(AutoVariableString("m_iExtraAmenitiesPerOwnedLuxuryResource"), m_syncArchive),
      m_iExtraAmenitiesPerOwnedBonusResource(AutoVariableString("m_iExtraAmenitiesPerOwnedBonusResource"), m_syncArchive),
      m_bFullAccessOneStrategic(AutoVariableString("m_bFullAccessOneStrategic"), m_syncArchive),
      m_iPreventHarvestResource(AutoVariableString("m_iPreventHarvestResource"), m_syncArchive),
      m_aResourceOwnership(AutoVariableString("m_aResourceOwnership"), m_syncArchive),
      m_aAccumulatedResourcePerTurn(AutoVariableString("m_aAccumulatedResourcePerTurn"), m_syncArchive),
      m_aUnitResourceDemandPerTurn(AutoVariableString("m_aUnitResourceDemandPerTurn"), m_syncArchive),
      m_aPowerResourceDemandPerTurn(AutoVariableString("m_aPowerResourceDemandPerTurn"), m_syncArchive),
      m_aLuxuryAllocations(AutoVariableString("m_aLuxuryAllocations"), m_syncArchive),
      m_aiReservedResources(AutoVariableString("m_aiReservedResources"), m_syncArchive),
      m_aiBannedResources(AutoVariableString("m_aiBannedResources"), m_syncArchive),
      m_aiNoCapResources(AutoVariableString("m_aiNoCapResources"), m_syncArchive),
      m_iExportResourceExtracted(AutoVariableString("m_iExportResourceExtracted"), m_syncArchive),
      m_iImportResourceExtracted(AutoVariableString("m_iImportResourceExtracted"), m_syncArchive),
      m_iFreeResourcesExtracted(AutoVariableString("m_iFreeResourcesExtracted"), m_syncArchive),
      m_aiExtraAccumulationModifier(AutoVariableString("m_aiExtraAccumulationModifier"), m_syncArchive),
      m_aiResourceStockpileCapModifier(AutoVariableString("m_aiResourceStockpileCapModifier"), m_syncArchive),
      m_pPlayer() {}

// Linux XP2 RVA 0x2b6b890
void Resources::Reset() {
    m_aFreeResourceVisibility.edit().clear();
    m_aFreeResourceVisibility.edit().resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), false);
    m_iExtraAmenitiesPerOwnedLuxuryResource = 0;
    m_iExtraAmenitiesPerOwnedBonusResource = 0;
    m_bFullAccessOneStrategic = false;
    m_iPreventHarvestResource = 0;

    m_aResourceOwnership.edit().clear();
    m_aAccumulatedResourcePerTurn.edit().Reset(FixedPoint(0));
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > ownership;
    ownership.resize(3, 0);
    m_aResourceOwnership.edit().resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), ownership);
    m_aiReservedResources.edit().clear();
    m_aiReservedResources.edit().resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    m_aiBannedResources.edit().clear();
    m_aiBannedResources.edit().resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    m_aiNoCapResources.edit().clear();
    m_aiNoCapResources.edit().resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    m_iExportResourceExtracted.edit().clear();
    m_iExportResourceExtracted.edit().resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    m_iImportResourceExtracted.edit().clear();
    m_iImportResourceExtracted.edit().resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    m_iFreeResourcesExtracted.edit().clear();
    m_iFreeResourcesExtracted.edit().resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    m_aiExtraAccumulationModifier.edit().clear();
    m_aiExtraAccumulationModifier.edit().resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    m_aiResourceStockpileCapModifier.edit().clear();
    m_aiResourceStockpileCapModifier.edit().resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);

    m_aUnitResourceDemandPerTurn.edit().Reset(FixedPoint(0));
    m_aPowerResourceDemandPerTurn.edit().Reset(FixedPoint(0));
}

// Linux XP2 RVA 0x2b6c650
void Resources::Initialize(GameCore::Player::Instance * player) {
    m_pPlayer = GameCore::ParentPtr<GameCore::Player::Instance>(player);
    Reset();
    const GameCore::PlayerTypes ePlayer = GetPlayer().GetID();
    const GameCore::Player::ComponentID kComponentID(ePlayer, 0, GameCore::Player::ComponentID::PLAYER_RESOURCES);
    m_syncArchive.SetID(kComponentID.GetBits());
}

// Linux XP2 RVA 0x2b6d0f0
void Resources::GetAvailableResourceAmounts(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & amounts) const {
    amounts.clear();
    amounts.resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    for (const auto * const pkResourceInfo : GameCore::Definitions::GetResourceDefinitions()) {
        if (pkResourceInfo == nullptr) continue;
        const ResourceTypes resource = static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex());
        amounts[static_cast<int>(resource)] += GetAvailableResourceAmount(resource, true);
        const int cap = GetResourceStockpileCap(resource);
        if (cap > 0 && amounts[static_cast<int>(resource)] > cap) amounts[static_cast<int>(resource)] = cap;
    }
}

// Linux XP2 RVA 0x2b6d200
int Resources::GetResourceStockpileCap(ResourceTypes resource) const {
    int cap = 0;
    if (resource != ResourceTypes(-1)) {
        const auto * const pkResourceInfo = GameCore::Definitions::GetResourceDefinitions().At(static_cast<uint>(resource));
        const auto * const pkConsumption = GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(pkResourceInfo->GetTypeHash());
        if (pkConsumption != nullptr) {
            const int baseCap = pkConsumption->GetStockpileCap();
            cap = GameCore::Rules::Economic::Get().AdjustForGameSpeed(baseCap);
            cap += m_aiResourceStockpileCapModifier.get()[static_cast<uint>(resource)];
        }
    }
    return cap;
}

// Linux XP2 RVA 0x2b6d290
void Resources::GetExportedResourceAmounts(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & amounts) const {
    amounts.clear();
    amounts.resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    for (const auto * const pkResourceInfo : GameCore::Definitions::GetResourceDefinitions()) {
        if (pkResourceInfo == nullptr) continue;
        const ResourceTypes resource = static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex());
        amounts[static_cast<int>(resource)] += GetResourceAmount(resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_EXPORTED, true);
    }
}

// Linux XP2 RVA 0x2b6d340
void Resources::GetReservedResourceAmounts(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & amounts) const {
    amounts.clear();
    amounts.resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    for (const auto * const pkResourceInfo : GameCore::Definitions::GetResourceDefinitions()) {
        if (pkResourceInfo == nullptr) continue;
        const ResourceTypes resource = static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex());
        amounts[static_cast<int>(resource)] += GetReservedResourceAmount(resource);
    }
}

// Linux XP2 RVA 0x2b6d3f0
void Resources::GetAccumulatedResourcesPerTurn(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & amounts) const {
    amounts.clear();
    amounts.resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    for (const auto * const pkResourceInfo : GameCore::Definitions::GetResourceDefinitions()) {
        if (pkResourceInfo == nullptr) continue;
        const ResourceTypes resource = static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex());
        amounts[static_cast<int>(resource)] += GetResourceAccumulationPerTurn(resource).AsInt();
    }
}

// Linux XP2 RVA 0x2b6d4b0
void Resources::GetImportedResourcesPerTurn(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & amounts) const {
    amounts.clear();
    amounts.resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    for (const auto * const pkResourceInfo : GameCore::Definitions::GetResourceDefinitions()) {
        if (pkResourceInfo == nullptr) continue;
        const ResourceTypes resource = static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex());
        amounts[static_cast<int>(resource)] += GetResourceImportedExtracted(resource);
    }
}

// Linux XP2 RVA 0x2b6d600
void Resources::GetUnitResourceDemandsPerTurn(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & amounts) const {
    amounts.clear();
    amounts.resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    const auto & resources = GameCore::Definitions::GetResourceDefinitions();
    const GameCore::Player::Units & kPlayerUnits = GetPlayer().GetUnits();
    for (const auto * const pkResourceInfo : resources) {
        const ResourceTypes resource = static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex());
        amounts[static_cast<int>(resource)] = kPlayerUnits.GetResourceDemandPerTurn(resource);
    }
}

// Linux XP2 RVA 0x2b6d720
void Resources::GetPowerResourceDemandsPerTurn(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & amounts) const {
    amounts.clear();
    amounts.resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    const GameCore::PlayerTypes ePlayer = m_pPlayer->GetID();
    (void)ePlayer;
    for (const auto * const pkResourceInfo : GameCore::Definitions::GetResourceDefinitions()) {
        const ResourceTypes resource = static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex());
        amounts[static_cast<int>(resource)] = m_aPowerResourceDemandPerTurn.get()[static_cast<int>(resource)].AsInt();
    }
}

// Linux XP2 RVA 0x2b6d9d0
void Resources::BeginImportResource(ResourceTypes resource, int amount) {
    GameCore::Game::Instance * const pkGame = GameCore::Context::Globals::GetGame();
    pkGame->GetSignals().OnImportResource.Dispatch(GetPlayer(), resource, amount);
    ChangeResourceAmount(resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_IMPORTED, amount);
}

// Linux XP2 RVA 0x2b6dbc0
void Resources::GetCityStateResourcesPerTurn(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & amounts) const {
    amounts.clear();
    amounts.resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    const auto & minors = GameCore::Context::Globals::GetPlayerManager().GetAliveMinors();
    for (GameCore::Player::Instance * const & minorCiv : minors) {
        if (minorCiv->GetInfluence().GetSuzerain() != GetPlayer().GetID()) continue;
        const auto & resources = GameCore::Definitions::GetResourceDefinitions();
        for (const auto * const pkResourceInfo : resources) {
            if (pkResourceInfo == nullptr) continue;
            const auto * const pResourceConsumption = GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(pkResourceInfo->GetTypeHash());
            if (pResourceConsumption == nullptr || !pResourceConsumption->IsAccumulate()) continue;
            const ResourceTypes resource = static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex());
            const int iAmount = minorCiv->GetResources().GetResourceAccumulationPerTurn(resource).AsInt();
            amounts[static_cast<int>(resource)] += iAmount;
            if (minorCiv->GetInfluence().GetCopyStrategicsCount(m_pPlayer->GetID()) > 0)
                amounts[static_cast<int>(resource)] += iAmount;
        }
    }
}

// Linux XP2 RVA 0x2b6de60
void Resources::GetResourcesExtractedByCity(uint cityID, GameCore::Player::ResourceSourceArray & kList) const {
    const GameCore::Map::Instance & kMap = GameCore::Map::GetInstance();
    GameCore::Player::CityID kCityID(GetPlayer().GetID(), cityID);
    const GameCore::Map::CityPlots & kMapCityPlots = kMap.GetCityPlots();
    GameCore::Map::CityPlotArray kPlots;
    kMapCityPlots.GetPurchasedPlots(kCityID, kPlots);
    for (int iPlot : kPlots) {
        const GameCore::Map::Plot::Instance * pkPlot = kMap.GetPlot(iPlot);
        if (pkPlot != nullptr) {
            ResourceTypes eResource = GetResourceExtractableAt(pkPlot);
            if (eResource != ResourceTypes(-1)) {
                GameCore::Player::ResourceSource kSource;
                kSource.m_eResource = eResource;
                kSource.m_uiPlotIndex = static_cast<uint>(iPlot);
                kSource.m_bPillaged = pkPlot->IsImprovementPillaged();
                const auto pkResourceInfo = GameCore::Definitions::GetResourceDefinitions().At(static_cast<uint>(eResource));
                if (pkResourceInfo != nullptr) {
                    const auto pkResourceConsumption = GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(pkResourceInfo->GetTypeHash());
                    if (pkResourceConsumption != nullptr && pkResourceConsumption->IsAccumulate()) {
                        int iExtractionRate = pkResourceConsumption->GetBaseExtractionRate();
                        ImprovementTypes eImprovement = pkPlot->GetImprovementType();
                        if (eImprovement != ImprovementTypes(-1) && !pkPlot->IsImprovementPillaged())
                            iExtractionRate += pkResourceConsumption->GetImprovedExtractionRate();
                        kSource.m_iResourceAmount = iExtractionRate;
                    } else {
                        kSource.m_iResourceAmount = pkPlot->GetResourceCount();
                    }
                }
                kList.push_back(kSource);
            }
        }
    }
}

// Linux XP2 RVA 0x2b6e020
void Resources::GetResourcesExtractedByCity(uint cityID, GameCore::Player::ResourceSourceSummaryArray & kList) const {
    const GameCore::Map::Instance & kMap = GameCore::Map::GetInstance();
    GameCore::Player::CityID kCityID(GetPlayer().GetID(), cityID);
    const GameCore::Map::CityPlots & kMapCityPlots = kMap.GetCityPlots();
    GameCore::Map::CityPlotArray kPlots;
    kMapCityPlots.GetPurchasedPlots(kCityID, kPlots);
    for (int iPlot : kPlots) {
        const GameCore::Map::Plot::Instance * pkPlot = kMap.GetPlot(iPlot);
        if (pkPlot != nullptr) {
            ResourceTypes eResource = GetResourceExtractableAt(pkPlot);
            if (eResource != ResourceTypes(-1)) {
                auto itr = std::find_if(kList.begin(), kList.end(), [&eResource](const GameCore::Player::ResourceSourceSummary & entry) {
                    return entry.m_eResource == eResource;
                });
                int iResourceAmount = 0;
                const auto pkResourceInfo = GameCore::Definitions::GetResourceDefinitions().At(static_cast<uint>(eResource));
                if (pkResourceInfo != nullptr) {
                    const auto pkResourceConsumption = GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(
                        pkResourceInfo->GetTypeHash());
                    if (pkResourceConsumption != nullptr && pkResourceConsumption->IsAccumulate()) {
                        int iExtractionRate = pkResourceConsumption->GetBaseExtractionRate();
                        ImprovementTypes eImprovement = pkPlot->GetImprovementType();
                        if (eImprovement != ImprovementTypes(-1) && !pkPlot->IsImprovementPillaged()) {
                            iExtractionRate += pkResourceConsumption->GetImprovedExtractionRate();
                        } else if (eImprovement == ImprovementTypes(-1)) {
                            const GameCore::District::Instance * pkDistrict =
                                GameCore::City::CManager::GetDistrictAt(static_cast<uint>(iPlot));
                            if (pkDistrict != nullptr && pkDistrict->IsComplete() && !pkDistrict->IsPillaged())
                                iExtractionRate += pkResourceConsumption->GetImprovedExtractionRate();
                        }
                        iResourceAmount = iExtractionRate;
                    } else {
                        iResourceAmount = pkPlot->GetResourceCount();
                    }
                }
                if (itr != kList.end()) {
                    itr->m_iResourceAmount += iResourceAmount;
                    itr->m_bAnyPillaged |= pkPlot->IsImprovementPillaged();
                } else {
                    GameCore::Player::ResourceSourceSummary kSource;
                    kSource.m_eResource = eResource;
                    kSource.m_bAnyPillaged = pkPlot->IsImprovementPillaged();
                    kSource.m_iResourceAmount = iResourceAmount;
                    kList.push_back(kSource);
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2b6dda0
void Resources::GetBonusResourcesPerTurn(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & amounts) const {
    amounts.clear();
    amounts.resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    for (const auto * const pkResourceInfo : GameCore::Definitions::GetResourceDefinitions()) {
        if (pkResourceInfo == nullptr) continue;
        const ResourceTypes resource = static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex());
        amounts[static_cast<int>(resource)] += GetResourceImportedExtracted(resource);
        amounts[static_cast<int>(resource)] += GetFreeResourcesExtracted(resource);
    }
}

// Linux XP2 RVA 0x2bcd360
bool Resources::IsPreventHarvestResource() const {
    return m_iPreventHarvestResource.get() > 0;
}

// Linux XP2 RVA 0x2b6c6c0
bool Resources::IsResourceVisible(ResourceTypes resource) const {
    if (resource != ResourceTypes(-1)) {
        const auto * const pkResourceInfo = GameCore::Definitions::GetResourceDefinitions().Find(static_cast<uint>(resource));
        if (pkResourceInfo != nullptr) {
            if (m_aFreeResourceVisibility.get()[pkResourceInfo->GetCollectionIndex()]) return true;

            if (GetPlayer().GetInfluence().HasSuzerain()) {
                const GameCore::Player::Instance & kSuzerain =
                    GameCore::Context::Globals::GetPlayer(GetPlayer().GetInfluence().GetSuzerain());
                if (kSuzerain.GetResources().IsResourceVisible(resource)) return true;
            }

            for (auto* const pkResourceConditionInfo : GameCore::Definitions::GetResource_ConditionDefinitions()) {
                if (pkResourceConditionInfo == nullptr) continue;
                if (pkResourceConditionInfo->GetResourceTypeHash() == pkResourceInfo->GetResourceTypeHash()) {
                    if (pkResourceConditionInfo->IsUnlocksFromEffect()) return false;
                }
            }

            const GameCore::Definition::Technology * const pkTechInfo = pkResourceInfo->GetPrereqTechReference();
            const GameCore::Definition::Civic * const pkCivicInfo = pkResourceInfo->GetPrereqCivicReference();
            if (pkTechInfo != nullptr && !GetPlayer().GetTechs().HasTech(static_cast<TechTypes>(pkTechInfo->GetCollectionIndex()))) return false;
            if (pkCivicInfo != nullptr && !GetPlayer().GetCulture().HasCivic(static_cast<CivicTypes>(pkCivicInfo->GetCollectionIndex()))) return false;
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2b6c8d0
void Resources::SetFreeResourceVisibility(ResourceTypes resource) {
    const int index = static_cast<int>(resource);
    if (index < 0) return;
    auto & visibility = m_aFreeResourceVisibility.get();
    if (static_cast<uint>(index) >= visibility.size() || visibility[index]) return;
    m_aFreeResourceVisibility.edit()[index] = true;
    GameCore::Game::Instance * const pkGame = GameCore::Context::Globals::GetGame();
    if (pkGame != nullptr)
        pkGame->GetSignals().OnPlayerResourceVisibilityChanged.Dispatch(m_pPlayer.edit(), resource);
    RevealResourceOnVisibleTiles(resource);
}

// Linux XP2 RVA 0x2b6c980
void Resources::RevealResourceOnVisibleTiles(ResourceTypes resource) {
    GameCore::Map::Instance * const pkMap = GameCore::Context::Globals::EditMap();
    GameCore::Map::Player::Visibility::Manager & kPlayerVisibility = pkMap->GetPlayerVisibility();
    GameCore::Map::Resource::Builder & kResourceBuilder = pkMap->GetResourceBuilder();
    const GameCore::PlayerTypes player = m_pPlayer->GetID();
    const GameCore::Map::Player::Visibility::Instance & playerVis =
        GameCore::Context::Globals::GetPlayerVisibility(player);
    const auto & kResources = GameCore::Definitions::GetResourceDefinitions();
    const int iNumPlots = pkMap->GetPlotCount();
    for (int iI = 0; iI < iNumPlots; ++iI) {
        const GameCore::Map::Plot::Instance * const pkPlot =
            GameCore::Context::Globals::GetMap()->GetPlotUnchecked(iI);
        const GameCore::ResourceTypes plotResource = pkPlot->GetResourceType();
        if (plotResource != ResourceTypes(-1) && plotResource == resource) {
            kResourceBuilder.UpdateRevealedAt(pkPlot, m_pPlayer->GetID());
            const GameCore::RevealedState eVisState = playerVis.GetRevealedState(iI);
            if (static_cast<int>(eVisState) != 0) {
                kPlayerVisibility.RefreshVisibility(m_pPlayer->GetID(), iI, eVisState,
                    GameCore::Map::Player::Visibility::VISIBILITY_MASK_RESOURCES);
                if (GetResourceExtractableAt(pkPlot) == resource)
                    ChangeResourceAmount(resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, pkPlot->GetResourceCount());

                GameCore::Game::Instance * const pkGame = GameCore::Context::Globals::GetGame();
                auto& kGameSignals = pkGame->GetSignals();
                kGameSignals.OnPlayerResourcesPlotVisibilityChanged.Dispatch(m_pPlayer.edit(), resource, pkPlot);
                if (m_pPlayer->GetID() == pkPlot->GetOwner()) {
                    const auto * const resourceInfo = GameCore::Definitions::GetResourceDefinitions().At(static_cast<uint>(resource));
                    if (resourceInfo) {
                        Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_DISCOVER_RESOURCE_MESSAGE");
                        Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_DISCOVER_RESOURCE_SUMMARY");
                        szSummary.PushArgument(resourceInfo->GetName());
                        GameCore::Reporting::Notification::Send(m_pPlayer->GetID(),
                            GameCore::Reporting::Notification::Type(0x36460f2d), pkPlot->GetLocation(), szMessage, szSummary);
                    }
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2b6d820
void Resources::ChangeResourceAmount(ResourceTypes resource, ResourceOwnershipTypes ownership, int amount) {
    const int index = static_cast<int>(resource);
    const int kind = static_cast<int>(ownership);
    if (index < 0) return;
    if (static_cast<uint>(index) >= m_aResourceOwnership.get().size() || static_cast<uint>(kind) > 2) return;
    const GameCore::PlayerTypes ePlayer = m_pPlayer->GetID();
    (void)ePlayer;
    const auto * const pkResourceInfo = GameCore::Definitions::GetResourceDefinitions().At(static_cast<uint>(index));
    if (pkResourceInfo == nullptr) return;
    const auto * const pkConsumption = GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(pkResourceInfo->GetResourceTypeHash());
    const bool bAccumulatedResource = pkConsumption != nullptr && pkConsumption->IsAccumulate();
    if ((kind == 1 || kind == 2) && bAccumulatedResource) return;
    int & iCurrentAmount = m_aResourceOwnership.edit()[index][kind];
    iCurrentAmount += amount;
    if (bAccumulatedResource && iCurrentAmount < 0) iCurrentAmount = 0;
    GameCore::Game::Instance * const pkGame = GameCore::Context::Globals::GetGame();
    if (pkGame != nullptr) {
        if (!pkGame->IsUninitializing()) AllocateLuxuries();
        GameCore::Game::Signals & kGameSignals = pkGame->GetSignals();
        kGameSignals.OnPlayerResourcesChanged.Dispatch(m_pPlayer.edit(), resource, ownership, amount);
    }
    GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x1153df52), static_cast<int>(GetPlayer().GetID()), index);
}

// Linux XP2 RVA 0x2b70200
bool Resources::IsObsolete(ResourceTypes resource) const {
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

// Linux XP2 RVA 0x2b70290
void Resources::DoTurnDeactivate() {
    for (const auto * const pkResourceInfo : GameCore::Definitions::GetResourceDefinitions()) {
        const auto * const pkConsumption = GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(pkResourceInfo->GetTypeHash());
        if (pkConsumption == nullptr || !pkConsumption->IsAccumulate()) continue;
        const ResourceTypes resource = static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex());
        const int amount = GetResourceAmount(resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
        if (amount <= 0) continue;
        const int cap = GetResourceStockpileCap(resource);
        if (amount > cap) ChangeResourceAmount(resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, cap - amount);
    }
}

// Linux XP2 RVA 0x2b6e2d0
void Resources::DoTurnActivate() {
    IncrementAccumulatedResources();
    AllocateLuxuries();
    GameCore::Game::NationalParks::Edit().ComputeParkAmenitiesForPlayer(GetPlayer().GetID());
}

// Linux XP2 RVA 0x2b70060
void Resources::CheckNotifications() {
    const auto & resources = GameCore::Definitions::GetResourceDefinitions();
    for (const auto * const resourceInfo : resources) {
        const auto * const consumption = GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(
            resourceInfo->GetTypeHash());
        if (consumption == nullptr || !consumption->IsAccumulate()) continue;
        const ResourceTypes resource = static_cast<ResourceTypes>(resourceInfo->GetCollectionIndex());
        (void)IsObsolete(resource);
        const FixedPoint demand = GetUnitResourceDemandPerTurn(resource) + GetPowerResourceDemandPerTurn(resource);
        if (GetResourceAccumulationPerTurn(resource) < FixedPoint(demand.AsInt())) {
            GameCore::Interfaces::IScriptSystem1 * const pScriptSystem = GameCore::Context::Globals::GetScriptSystem();
            GameCore::Interfaces::IScriptSystemArgs1 * const pArgs = pScriptSystem->CreateArgs();
            pArgs->Push(static_cast<int>(m_pPlayer->GetID()));
            pArgs->Push(static_cast<int>(resource));
            bool bSuccess;
            GameCore::Lua::Utility::CallHook(pScriptSystem, "AdvisorNegativeResourceRate", pArgs, bSuccess);
            pScriptSystem->DestroyArgs(pArgs);
        }
    }
}

// Linux XP2 RVA 0x2b6e310
void Resources::IncrementAccumulatedResources() {
    m_aAccumulatedResourcePerTurn.edit().Reset();
    const GameCore::Map::Instance & kMap = GameCore::Map::GetInstance();
    GameCore::Reporting::Event::BeginBlock(0x1153df52u);
    (void)m_pPlayer->GetID();

    const auto & kResources = GameCore::Definitions::GetResourceDefinitions();
    for (auto * kRes : kResources) {
        const auto * const pkConsumption = GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(kRes->GetTypeHash());
        if (pkConsumption == nullptr || !pkConsumption->IsAccumulate()) continue;
        const ResourceTypes eResource = static_cast<ResourceTypes>(kRes->GetCollectionIndex());
        (void)IsObsolete(eResource);
        if (GetResourceImportedExtracted(eResource) > 0)
            ChangeResourceAmount(eResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED,
                GetResourceImportedExtracted(eResource));
        if (GetFreeResourcesExtracted(eResource) > 0)
            ChangeResourceAmount(eResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED,
                GetFreeResourcesExtracted(eResource));
    }

    GameCore::Player::Cities & kPlayerCities = m_pPlayer->EditCities();
    ResourceTypes eSendResource = ResourceTypes(-1);
    for (auto it = kPlayerCities.Begin(); it != kPlayerCities.End(); ++it) {
        const GameCore::Map::CityPlots & kMapCityPlots = kMap.GetCityPlots();
        ::eastl::vector<int, ::eastl::allocator> kPlots;
        const GameCore::Player::CityID kCityID(m_pPlayer->GetID(), it->GetID());
        kMapCityPlots.GetPurchasedPlots(kCityID, kPlots);
        for (const int iPlot : kPlots) {
            const GameCore::Map::Plot::Instance * const pkPlot = kMap.GetPlot(iPlot);
            if (!pkPlot) continue;
            const ResourceTypes eResource = GetVisibleResource(pkPlot->GetResourceType());
            if (eResource == ResourceTypes(-1)) continue;
            const GameCore::Definition::Resource * const resourceInfo =
                GameCore::Definitions::GetResourceDefinitions().Find(static_cast<uint>(eResource));
            // XP2 reads the visible resource definition before checking its pointer.
            const auto & kConsumptionDefinitions = GameCore::Definitions::GetResource_ConsumptionDefinitions();
            const auto pkConsumption = kConsumptionDefinitions.Find(resourceInfo->GetTypeHash());
            if (!resourceInfo || !pkConsumption || IsObsolete(eResource)) continue;
            if (!pkConsumption->IsAccumulate()) continue;

            int iExtractionRate = pkConsumption->GetBaseExtractionRate();
            bool bCanExtractResource = false;
            const ImprovementTypes eImprovement = pkPlot->GetImprovementType();
            if (eImprovement != ImprovementTypes(-1) && !pkPlot->IsImprovementPillaged()) {
                const GameCore::Definition::Improvement * const improvementInfo =
                    GameCore::Definitions::GetImprovementDefinitions().Find(static_cast<uint>(eImprovement));
                if (improvementInfo != nullptr) {
                    const auto & kValidResources = improvementInfo->GetValidResources();
                    for (const auto& pResource : kValidResources) {
                        if (pResource == nullptr) continue;
                        const auto * const pResourceRef = pResource->GetResourceReference();
                        if (pResourceRef && pResourceRef->GetResourceTypeHash() == resourceInfo->GetResourceTypeHash())
                            bCanExtractResource = true;
                    }
                }
            }
            if (!bCanExtractResource) {
                const GameCore::District::Instance * const pkDistrict =
                    it->GetDistricts().GetDistrictAt(pkPlot->GetIndex());
                if (pkDistrict != nullptr && !pkDistrict->IsPillaged()) bCanExtractResource = true;
            }
            if (bCanExtractResource) {
                iExtractionRate += pkConsumption->GetImprovedExtractionRate();
                int iPlayerExtraAccumulation = GetExtraAccumulationModifier(eResource);
                if (iPlayerExtraAccumulation < 0) iPlayerExtraAccumulation = 0;
                iExtractionRate += iPlayerExtraAccumulation;

                if (it->GetResources().GetExtraAccumulationModifier() > 0)
                    iExtractionRate += it->GetResources().GetExtraAccumulationModifier();
                if (it->GetResources().GetExtraAccumulationSpecificResourceModifier(eResource) > 0)
                    iExtractionRate += it->GetResources().GetExtraAccumulationSpecificResourceModifier(eResource);
                if (it->GetResources().GetExtraAccumulationForStrategicDiversityModifier() > 0) {
                    const auto & kResources = GameCore::Definitions::GetResourceDefinitions();
                    for (auto * kRes : kResources) {
                        const auto * const pkConsumption =
                            GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(kRes->GetTypeHash());
                        if (pkConsumption == nullptr || !pkConsumption->IsAccumulate()) continue;
                        const ResourceTypes eResource = static_cast<ResourceTypes>(kRes->GetCollectionIndex());
                        if (it->GetResources().CountLocalResourceTypes(eResource, true) > 0)
                            iExtractionRate += it->GetResources().GetExtraAccumulationForStrategicDiversityModifier();
                    }
                }
            }

            const GameCore::TerrainTypes eTerrainType = pkPlot->GetTerrainType();
            int iTerrainExtraction = 1;
            if (eTerrainType != GameCore::TerrainTypes(-1)) {
                const GameCore::Player::CityID kOwningCityID = pkPlot->GetCityAttributes().GetOwningCity();
                const GameCore::City::Instance * const pkOwningCity = GameCore::City::CManager::GetCity(kOwningCityID);
                if (pkOwningCity != nullptr)
                    iTerrainExtraction = pkOwningCity->GetResources().GetExtraAccumulationTerrainModifier(eTerrainType);
                if (iTerrainExtraction > 0) {
                    const FixedPoint xExtractionRate =
                        FixedPoint(iExtractionRate) * FixedPoint(100 + iTerrainExtraction) / FixedPoint(100);
                    iExtractionRate = xExtractionRate.Ceil();
                }
            }
            if (iExtractionRate == 0) continue;
            ChangeResourceAmount(eResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, iExtractionRate);
            ChangeAccumulatedResourcesPerTurn(eResource, iExtractionRate);
            eSendResource = eResource;
        }
    }
    GameCore::Reporting::Event::EndBlock(0x1153df52u);
    if (eSendResource != ResourceTypes(-1)) {
        GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x1153df52u),
            static_cast<int>(GetPlayer().GetID()), static_cast<int>(eSendResource));
    }
}

// Linux XP2 RVA 0x2b6f150
void Resources::SupplementCityPowerWithResources() {
    bool bSupplementaryPowerNeeded = false;
    for (auto & kCity : EditPlayer().EditCities()) {
        kCity.EditPower().ResetTemporaryPower();
        if (!kCity.GetPower().IsFullyPowered()) bSupplementaryPowerNeeded = true;
    }
    if (!bSupplementaryPowerNeeded) return;

    using PowerResource = ::eastl::pair<ResourceTypes, int>;
    ::eastl::fixed_vector<PowerResource, 3, true, ::eastl::allocator> vPowerResources;
    for (auto* const pkResourceConsumptionInfo : GameCore::Definitions::GetResource_ConsumptionDefinitions()) {
        if (pkResourceConsumptionInfo == nullptr || pkResourceConsumptionInfo->GetPowerProvided() <= 0) continue;
        const auto * const pkResourceInfo = GameCore::Definitions::GetResourceDefinitions().Find(
            pkResourceConsumptionInfo->GetResourceTypeHash());
        if (pkResourceInfo == nullptr) continue;
        ResourceTypes eResource = static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex());
        if (GetResourceAmount(eResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) <= 0) continue;
        vPowerResources.base_type::push_back(::eastl::make_pair(eResource, pkResourceConsumptionInfo->GetPowerProvided()));
    }
    ::eastl::sort(vPowerResources.begin(), vPowerResources.end(), [this](const PowerResource & lhs, const PowerResource & rhs) {
        if (lhs.second != rhs.second) return lhs.second > rhs.second;
        if (GetResourceAmount(lhs.first, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) ==
            GetResourceAmount(rhs.first, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true)) {
            if (GetResourceAccumulationPerTurn(lhs.first) == GetResourceAccumulationPerTurn(rhs.first))
                return lhs.first > rhs.first;
            return GetResourceAccumulationPerTurn(lhs.first) > GetResourceAccumulationPerTurn(rhs.first);
        }
        return GetResourceAmount(lhs.first, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) >
            GetResourceAmount(rhs.first, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
    });

    GameCore::Reporting::Event::BeginBlock(0x1153df52u);
    for (const PowerResource & kPowerResource : vPowerResources) {
        ResourceTypes eResource = kPowerResource.first;
        for (auto* const pkBuildingXP2Info : GameCore::Definitions::GetBuilding_XP2Definitions()) {
            if (!pkBuildingXP2Info) continue;
            const auto * const pkBuildingInfo = GameCore::Definitions::GetBuildingDefinitions().Find(
                pkBuildingXP2Info->GetBuildingTypeHash());
            if (pkBuildingInfo == nullptr) continue;
            if (pkBuildingXP2Info->GetResourceTypeConvertedToPowerReference() == nullptr) continue;
            if (static_cast<ResourceTypes>(pkBuildingXP2Info->GetResourceTypeConvertedToPowerReference()->GetCollectionIndex()) != eResource) continue;
            const BuildingTypes eBuilding = static_cast<BuildingTypes>(pkBuildingInfo->GetCollectionIndex());
            for (auto & kCity : EditPlayer().EditCities()) {
                if (!kCity.GetBuildings().HasBuilding(eBuilding) || kCity.GetBuildings().IsPillaged(eBuilding)) continue;
                const GameCore::Map::IInstance * const pkMap = GameCore::Context::Globals::GetMap();
                if (pkMap == nullptr) continue;
                int iTotalResourcesConverted = 0;
                FixedPoint xTotalPowerGenerated(0);
                FixedPoint xExtraPowerAvailable(0);
                const int iPlotIndex = kCity.GetBuildings().GetBuildingLocation(eBuilding);
                const GameCore::Map::Plot::Instance * const pkPlot = pkMap->GetPlot(iPlotIndex);
                if (pkPlot == nullptr) continue;
                const GameCore::District::Instance * const pkPlotDistrict =
                    GameCore::City::CManager::GetDistrict(pkPlot->GetCityAttributes().GetDistrict());
                if (pkPlotDistrict == nullptr) continue;


                GameCore::Player::Resources::ConvertResourceResults kResults = ConvertAvailableResourceToPowerCity(
                    kCity, kCity, pkPlot->GetLocation(), eResource, xExtraPowerAvailable);
                iTotalResourcesConverted = kResults.iNumResourcesConverted;
                xTotalPowerGenerated += kResults.xTotalPowerGenerated;
                xExtraPowerAvailable = kResults.xPowerRemainder;

                int iRegionalRange = pkBuildingInfo->GetRegionalRange();
                if (iRegionalRange > 0) {
                    iRegionalRange += pkPlotDistrict->GetExtraRegionalRange();
                    for (auto & kCityNearby : EditPlayer().EditCities()) {
                        if (kCityNearby.GetComponentID() != kCity.GetComponentID()
                            && pkMap->GetPlotDistance(kCityNearby.GetLocation(), pkPlot->GetLocation()) <= iRegionalRange) {
                            kResults = ConvertAvailableResourceToPowerCity(
                                kCityNearby, kCity, pkPlot->GetLocation(), eResource, xExtraPowerAvailable);
                            iTotalResourcesConverted += kResults.iNumResourcesConverted;
                            xTotalPowerGenerated += kResults.xTotalPowerGenerated;
                            xExtraPowerAvailable = kResults.xPowerRemainder;
                        }
                    }
                }
                if (iTotalResourcesConverted <= 0 || !(xTotalPowerGenerated > FixedPoint(0))) continue;
                if (!GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(
                        pkPlotDistrict->GetLocation())) continue;
                FixedPoint xUsedPower = xTotalPowerGenerated - xExtraPowerAvailable;
                if (!(xUsedPower >= FixedPoint(0))) xUsedPower = 0;
                const auto * const pkResourceInfo =
                    GameCore::Definitions::GetResourceDefinitions().Find(static_cast<uint>(eResource));
                if (pkResourceInfo == nullptr) continue;
                Localization::String szString = Localization::Lookup("LOC_FLOAT_RESOURCE_CONVERTED_TO_POWER");
                String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::Encoding::ASCII> resourceIcon("[ICON_");
                resourceIcon.Append(pkResourceInfo->GetTypeName());
                resourceIcon.AppendLiteral<2>("]");
                szString << iTotalResourcesConverted;
                szString << resourceIcon.c_str();
                szString << xUsedPower.AsInt();
                GameCore::Reporting::Event::Send(
                    GameCore::Reporting::Event::Type(0x45b517d6u), kCity.GetComponentID(), pkPlotDistrict->GetLocation(), szString);
            }
        }
    }
    GameCore::Reporting::Event::EndBlock(0x1153df52u);
    if (vPowerResources.size() > 0) {
        GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x37fae0c3u), static_cast<int>(vPowerResources[0].first));
    }
    for (auto & kCity : EditPlayer().EditCities()) kCity.EditPower().CheckNotifications();
}

// Linux XP2 RVA 0x2b6ea90
void Resources::AllocateLuxuries() {
    struct CityHousingLevel {
        uint uiCityID;
        int iPopulation;
        int iAmenitiesWithoutLuxuries;
        int iLuxuryAllocations;
    };
    struct AvailableResource {
        ResourceTypes eResource;
        int iCount;
        int iAmenities;
        bool bNoCap;
    };

    m_aLuxuryAllocations.edit().clear();
    std::vector<CityHousingLevel> aCityHousing;
    RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator it;
    const GameCore::Player::Cities & kPlayerCities = GetPlayer().GetCities();
    it = kPlayerCities.Begin();
    for (; it != kPlayerCities.End(); ++it) {
        const GameCore::City::Growth & growth = it->GetGrowth();
        CityHousingLevel kThisCitysLevel;
        kThisCitysLevel.uiCityID = it->GetID();
        kThisCitysLevel.iPopulation = it->GetPopulation();
        kThisCitysLevel.iAmenitiesWithoutLuxuries = growth.GetAmenities() - growth.GetAmenitiesFromLuxuries();
        kThisCitysLevel.iLuxuryAllocations = 0;
        aCityHousing.push_back(kThisCitysLevel);
    }
    ASL::StdLib::Sort::sort(aCityHousing.begin(), aCityHousing.end(), [](const CityHousingLevel & lhs, const CityHousingLevel & rhs) {
        const int lhsScore = lhs.iAmenitiesWithoutLuxuries - GameCore::Rules::Economic::Get().GetAmenitiesNeeded(lhs.iPopulation) + lhs.iLuxuryAllocations;
        const int rhsScore = rhs.iAmenitiesWithoutLuxuries - GameCore::Rules::Economic::Get().GetAmenitiesNeeded(rhs.iPopulation) + rhs.iLuxuryAllocations;
        return lhsScore < rhsScore;
    });

    std::vector<AvailableResource> aAvailableResources;
    const auto & kResources = GameCore::Definitions::GetResourceDefinitions();
    const int numResources = GameCore::Definitions::GetResourceDefinitions().GetCount();
    const GameCore::EraTypes eCurrentEra = GetPlayer().GetEras().GetEra();
    for (int iI = 0; iI < numResources; ++iI) {
        const ResourceTypes eResource = static_cast<ResourceTypes>(iI);
        if (!GameCore::Map::Resource::Manager::CanAccessResourceForAmenities(GetPlayer(), eResource)) continue;
        int iHappinessThisEra = GameCore::Rules::Economic::Get().GetHappinessInEra(eResource, eCurrentEra);
        const bool bNoCap = IsNoCapResource(eResource);
        int numAvailable = 1;
        if (bNoCap) {
            numAvailable = GetAvailableResourceAmount(eResource, true);
            iHappinessThisEra *= numAvailable;
        }
        if (GameCore::Definition::Utility::IsResourceLuxury(eResource) &&
            HasResource(eResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED))
            iHappinessThisEra += GetExtraAmenitiesPerOwnedLuxuryResource();
        if (GameCore::Definition::Utility::IsResourceBonus(eResource) &&
            HasResource(eResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED))
            iHappinessThisEra += GetExtraAmenitiesPerOwnedBonusResource();
        if (iHappinessThisEra > 0) {
            AvailableResource kResource;
            kResource.eResource = eResource;
            kResource.iAmenities = iHappinessThisEra;
            kResource.iCount = numAvailable;
            kResource.bNoCap = bNoCap;
            aAvailableResources.push_back(kResource);
        }
    }
    ASL::StdLib::Sort::sort(aAvailableResources.begin(), aAvailableResources.end(), [](const AvailableResource & lhs, const AvailableResource & rhs) {
        return lhs.iAmenities > rhs.iAmenities;
    });

    for (AvailableResource & resIt : aAvailableResources) {
        auto cityIt = aCityHousing.begin();
        for (int iI = 0; iI < resIt.iAmenities && cityIt != aCityHousing.end(); ++iI) {
            GameCore::Player::CityResource kLuxuryAllocation;
            kLuxuryAllocation.m_cityID = cityIt->uiCityID;
            kLuxuryAllocation.m_eResource = resIt.eResource;
            m_aLuxuryAllocations.edit().push_back(kLuxuryAllocation);
            ++cityIt->iLuxuryAllocations;
            ++cityIt;
            if (resIt.bNoCap && resIt.iCount > 1 && cityIt == aCityHousing.end()) cityIt = aCityHousing.begin();
        }
        ASL::StdLib::Sort::sort(aCityHousing.begin(), aCityHousing.end(), [](const CityHousingLevel & lhs, const CityHousingLevel & rhs) {
            const int lhsScore = lhs.iAmenitiesWithoutLuxuries - GameCore::Rules::Economic::Get().GetAmenitiesNeeded(lhs.iPopulation) + lhs.iLuxuryAllocations;
            const int rhsScore = rhs.iAmenitiesWithoutLuxuries - GameCore::Rules::Economic::Get().GetAmenitiesNeeded(rhs.iPopulation) + rhs.iLuxuryAllocations;
            return lhsScore < rhsScore;
        });
    }

    GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x3f5e7f8du), static_cast<int>(GetPlayer().GetID()));
}
// Linux XP2 RVA 0x2b6fac0
Resources::ConvertResourceResults Resources::ConvertAvailableResourceToPowerCity(
    GameCore::City::Instance & kCityToPower, GameCore::City::Instance & kCityToConvertResource,
    GameCore::PlotCoord kLocation, ResourceTypes eResource, FixedPoint xExtraPowerAvailable) {
    ConvertResourceResults kResults;
    if (!kCityToPower.GetPower().IsFullyPowered()) {
        const auto * const pkResourceInfo =
            GameCore::Definitions::GetResourceDefinitions().Find(static_cast<uint>(eResource));
        if (pkResourceInfo != nullptr) {
            const auto * const pkResourceConsumptionInfo =
                GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(pkResourceInfo->GetResourceTypeHash());
            if (pkResourceConsumptionInfo != nullptr && pkResourceConsumptionInfo->GetPowerProvided() > 0) {
                if (kCityToPower.GetPower().GetMissingPower() > FixedPoint(0) &&
                    xExtraPowerAvailable > FixedPoint(0)) {
                    const FixedPoint xExtraPowerToUse = xExtraPowerAvailable <
                        kCityToPower.GetPower().GetMissingPower()
                        ? xExtraPowerAvailable : kCityToPower.GetPower().GetMissingPower();
                    kCityToPower.EditPower().ChangeTemporaryPower(
                        xExtraPowerToUse, eResource, FixedPoint(0), kCityToConvertResource.GetComponentID(), kLocation);
                    xExtraPowerAvailable -= xExtraPowerToUse;
                }
                if (kCityToPower.GetPower().GetMissingPower() > FixedPoint(0)) {
                    FixedPoint xPowerProvided(pkResourceConsumptionInfo->GetPowerProvided());
                    const GameCore::Player::Instance & kPlayer =
                        GameCore::Context::Globals::GetPlayer(kCityToPower.GetOwner());
                    const GameCore::Player::Governors & kPlayerGovernors = GameCore::Player::Governors::Get(kPlayer);
                    const GameCore::Governor::Instance * const pkGovernor =
                        kPlayerGovernors.GetAssignedGovernor(&kCityToPower);
                    if (pkGovernor != nullptr)
                        xPowerProvided = xPowerProvided + FixedPoint(pkGovernor->GetResourcePowerProvidedChange());

                    const FixedPoint xResourcesToConvert = kCityToPower.GetPower().GetMissingPower() / xPowerProvided;
                    const int iAvailableResources =
                        GetResourceAmount(eResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
                    const int iNumResourcesToConvert = iAvailableResources < xResourcesToConvert.Ceil()
                        ? GetResourceAmount(eResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true)
                        : xResourcesToConvert.Ceil();
                    ChangePowerResourceDemandPerTurn(eResource, iNumResourcesToConvert);
                    ChangeResourceAmount(eResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED,
                        -iNumResourcesToConvert);
                    GameCore::Game::Climate::Manager::Edit().ConsumeResource(
                        GetPlayer().GetID(), eResource, iNumResourcesToConvert,
                        static_cast<GameCore::ResourceUsageType>(0));

                    if (!(xExtraPowerAvailable == FixedPoint(0))) xExtraPowerAvailable = 0;
                    xExtraPowerAvailable += FixedPoint(xPowerProvided.AsInt() * iNumResourcesToConvert);
                    const FixedPoint xPowerToUse = xExtraPowerAvailable <
                        kCityToPower.GetPower().GetMissingPower()
                        ? xExtraPowerAvailable : kCityToPower.GetPower().GetMissingPower();
                    kCityToPower.EditPower().ChangeTemporaryPower(
                        xPowerToUse, eResource, FixedPoint(iNumResourcesToConvert),
                        kCityToConvertResource.GetComponentID(), kLocation);
                    xExtraPowerAvailable -= xPowerToUse;
                    if (!(xExtraPowerAvailable >= FixedPoint(0))) xExtraPowerAvailable = 0;
                    kResults.iNumResourcesConverted += iNumResourcesToConvert;
                    kResults.xTotalPowerGenerated +=
                        FixedPoint(xPowerProvided.AsInt() * iNumResourcesToConvert);
                }
            }
        }
    }
    kResults.xPowerRemainder = xExtraPowerAvailable;
    return kResults;
}
// Linux XP2 RVA 0x2b6eee0
void Resources::PayResourceMaintenanceCosts() {
    const GameCore::Player::Cities & kPlayerCities = GetPlayer().GetCities();
    for (const auto & kCity : kPlayerCities) {
        const auto & costs = GameCore::Definitions::GetBuilding_ResourceCostDefinitions();
        for (const auto * const pkBuildingResourceCostInfo : costs) {
            if (pkBuildingResourceCostInfo == nullptr) continue;
            if (pkBuildingResourceCostInfo->GetBuildingReference() == nullptr) continue;
            const BuildingTypes eBuilding = static_cast<BuildingTypes>(
                pkBuildingResourceCostInfo->GetBuildingReference()->GetCollectionIndex());
            if (eBuilding == BuildingTypes(-1) || !kCity.GetBuildings().HasBuilding(eBuilding) ||
                kCity.GetBuildings().IsPillaged(eBuilding)) continue;
            if (pkBuildingResourceCostInfo->GetResourceReference() == nullptr) continue;
            if (pkBuildingResourceCostInfo->GetPerTurnMaintenanceCost() <= 0) continue;
            const ResourceTypes eResource = static_cast<ResourceTypes>(
                pkBuildingResourceCostInfo->GetResourceReference()->GetCollectionIndex());
            if (!HasResource(eResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED)) continue;
            const int iAmountToUse =
                GetResourceAmount(eResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) <
                    pkBuildingResourceCostInfo->GetPerTurnMaintenanceCost()
                    ? GetResourceAmount(eResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true)
                    : pkBuildingResourceCostInfo->GetPerTurnMaintenanceCost();
            ChangeResourceAmount(eResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, -iAmountToUse);
            m_aAccumulatedResourcePerTurn.edit()[static_cast<int>(eResource)] -= FixedPoint(iAmountToUse);
            GameCore::Game::Climate::Manager::Edit().ConsumeResource(
                GetPlayer().GetID(), eResource, iAmountToUse, static_cast<GameCore::ResourceUsageType>(0));
        }
    }
}

// Linux XP2 RVA 0x2b70840
void Resources::OnImprovementConstructed(GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementInitializationParameters & params) {
    if (plot == nullptr || plot->GetOwner() != GetPlayer().GetID()) return;
    const ResourceTypes newResource = GetResourceExtractableAt(plot, params.m_eType);
    const ResourceTypes oldResource = GetResourceExtractableAt(plot, ImprovementTypes(-1));
    HandleResourceChangeOnTile(plot, oldResource, newResource);
}

// Linux XP2 RVA 0x2b708c0
void Resources::HandleResourceChangeOnTile(const GameCore::Map::Plot::Instance * plot, ResourceTypes oldResource, ResourceTypes newResource) {
    if (plot == nullptr || oldResource == newResource || (oldResource != ResourceTypes(-1) && newResource != ResourceTypes(-1))) return;
    if (oldResource == ResourceTypes(-1) && newResource != ResourceTypes(-1)) {
        const auto * const pkResourceInfo = GameCore::Definitions::GetResourceDefinitions().Find(static_cast<uint>(newResource));
        if (pkResourceInfo == nullptr) return;
        const auto * const pkConsumption = GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(pkResourceInfo->GetResourceTypeHash());
        if (pkConsumption != nullptr && pkConsumption->IsAccumulate()) return;
        ChangeResourceAmount(newResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, plot->GetResourceCount());
        return;
    }
    if (oldResource != ResourceTypes(-1) && newResource == ResourceTypes(-1)) {
        const auto * const pkResourceInfo = GameCore::Definitions::GetResourceDefinitions().Find(static_cast<uint>(oldResource));
        if (pkResourceInfo == nullptr) return;
        const auto * const pkConsumption = GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(pkResourceInfo->GetResourceTypeHash());
        if (pkConsumption != nullptr && pkConsumption->IsAccumulate()) return;
        ChangeResourceAmount(oldResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, -plot->GetResourceCount());
    }
}

// Linux XP2 RVA 0x2b709c0
void Resources::OnImprovementRepaired(GameCore::Map::Plot::Instance * plot, ImprovementTypes improvement) {
    if (plot == nullptr || plot->GetOwner() != GetPlayer().GetID()) return;
    const ResourceTypes newResource = GetResourceExtractableAt(plot, improvement);
    const ResourceTypes oldResource = GetResourceExtractableAt(plot, ImprovementTypes(-1));
    HandleResourceChangeOnTile(plot, oldResource, newResource);
}

// Linux XP2 RVA 0x2b70a40
void Resources::OnImprovementPillaged(GameCore::Map::Plot::Instance * plot, ImprovementTypes improvement) {
    if (plot == nullptr || plot->GetOwner() != GetPlayer().GetID()) return;
    const ResourceTypes newResource = GetResourceExtractableAt(plot, ImprovementTypes(-1));
    const ResourceTypes oldResource = GetResourceExtractableAt(plot, improvement);
    HandleResourceChangeOnTile(plot, oldResource, newResource);
}

// Linux XP2 RVA 0x2b70ac0
void Resources::OnImprovementDestroyed(GameCore::Map::Plot::Instance * plot, GameCore::PlayerTypes previousOwner, ImprovementTypes improvement, bool wasPillaged) {
    (void)previousOwner;
    if (plot == nullptr || plot->GetOwner() != GetPlayer().GetID() || wasPillaged) return;
    const ResourceTypes newResource = GetResourceExtractableAt(plot, ImprovementTypes(-1));
    const ResourceTypes oldResource = GetResourceExtractableAt(plot, improvement);
    HandleResourceChangeOnTile(plot, oldResource, newResource);
}

// Linux XP2 RVA 0x2b70b40
void Resources::OnDistrictConstructed(const GameCore::District::Instance * district) {
    if (district == nullptr || district->GetPlot() == nullptr || district->GetDefinition() == nullptr ||
        district->GetOwner() != GetPlayer().GetID() || district->GetDefinition()->IsInternalOnly()) return;
    const ResourceTypes newResource = GetResourceExtractableAt(district->GetPlot(), district->GetType());
    const ResourceTypes oldResource = GetResourceExtractableAt(district->GetPlot(), DistrictTypes(-1));
    if (GameCore::Definition::Utility::IsResourceArtifact(newResource)) {
        GameCore::Map::Resource::Builder & kResourceBuilder = GameCore::Context::Globals::EditMap()->GetResourceBuilder();
        GameCore::Map::Plot::Instance * const mutablePlot = GameCore::Context::Globals::EditMap()->EditPlot(district->GetLocation());
        kResourceBuilder.SetResourceType(mutablePlot, ResourceTypes(-1), 0);
        return;
    }
    HandleResourceChangeOnTile(district->GetPlot(), oldResource, newResource);
}

// Linux XP2 RVA 0x2b70c70
void Resources::OnDistrictRepaired(const GameCore::District::Instance * district) {
    if (district == nullptr || district->GetPlot() == nullptr || district->GetDefinition() == nullptr ||
        district->GetOwner() != GetPlayer().GetID() || district->GetDefinition()->IsInternalOnly()) return;
    const ResourceTypes newResource = GetResourceExtractableAt(district->GetPlot(), district->GetType());
    const ResourceTypes oldResource = GetResourceExtractableAt(district->GetPlot(), DistrictTypes(-1));
    HandleResourceChangeOnTile(district->GetPlot(), oldResource, newResource);
}

// Linux XP2 RVA 0x2b70d40
void Resources::OnDistrictPillaged(const GameCore::District::Instance * district) {
    if (district == nullptr || district->GetPlot() == nullptr || district->GetDefinition() == nullptr ||
        district->GetOwner() != GetPlayer().GetID() || district->GetDefinition()->IsInternalOnly()) return;
    const ResourceTypes newResource = GetResourceExtractableAt(district->GetPlot(), DistrictTypes(-1));
    const ResourceTypes oldResource = GetResourceExtractableAt(district->GetPlot(), district->GetType());
    HandleResourceChangeOnTile(district->GetPlot(), oldResource, newResource);
}

// Linux XP2 RVA 0x2b70e10
void Resources::OnDistrictDestroyed(const GameCore::District::Instance * district) {
    if (district == nullptr || district->GetPlot() == nullptr || district->GetDefinition() == nullptr ||
        district->GetOwner() != GetPlayer().GetID() || district->GetDefinition()->IsInternalOnly()) return;
    const bool bPillaged = district->IsPillaged();
    const bool bComplete = district->IsComplete();
    if (bPillaged || !bComplete) return;
    const ResourceTypes newResource = GetResourceExtractableAt(district->GetPlot(), DistrictTypes(-1));
    const ResourceTypes oldResource = GetResourceExtractableAt(district->GetPlot(), district->GetType());
    HandleResourceChangeOnTile(district->GetPlot(), oldResource, newResource);
}

// Linux XP2 RVA 0x2b70f10
void Resources::OnBuildingConstructed(GameCore::City::Instance * city, BuildingTypes building, int plotIndex, bool originalConstruction) {
    (void)originalConstruction;
    const GameCore::Map::Instance * const map = GameCore::Context::Globals::GetMap();
    if (city == nullptr || map == nullptr || city->GetOwner() != GetPlayer().GetID()) return;
    const auto * const buildingInfo = GameCore::Definitions::GetBuildingDefinitions().At(static_cast<uint>(building));
    if (buildingInfo == nullptr || !buildingInfo->IsRequiresPlacement()) return;
    const GameCore::Map::Plot::Instance * const plot = map->GetPlot(plotIndex);
    if (plot == nullptr) return;
    const DistrictTypes cityCenter = static_cast<DistrictTypes>(0x62f1b509u);
    const ResourceTypes newResource = GetResourceExtractableAt(plot, cityCenter);
    const ResourceTypes oldResource = GetResourceExtractableAt(plot, DistrictTypes(-1));
    HandleResourceChangeOnTile(plot, oldResource, newResource);
}

// Linux XP2 RVA 0x2b70fe0
void Resources::OnBuildingDestroyed(GameCore::City::Instance * city, BuildingTypes building, int plotIndex, bool originalConstruction) {
    (void)originalConstruction;
    const GameCore::Map::Instance * const map = GameCore::Context::Globals::GetMap();
    if (city == nullptr || map == nullptr || city->GetOwner() != GetPlayer().GetID()) return;
    const auto * const buildingInfo = GameCore::Definitions::GetBuildingDefinitions().At(static_cast<uint>(building));
    if (buildingInfo == nullptr || !buildingInfo->IsRequiresPlacement()) return;
    const GameCore::Map::Plot::Instance * const plot = map->GetPlot(plotIndex);
    if (plot == nullptr) return;
    const DistrictTypes cityCenter = static_cast<DistrictTypes>(0x62f1b509u);
    const ResourceTypes oldResource = GetResourceExtractableAt(plot, DistrictTypes(-1));
    const ResourceTypes newResource = GetResourceExtractableAt(plot, cityCenter);
    HandleResourceChangeOnTile(plot, newResource, oldResource);
}

// Linux XP2 RVA 0x2b704f0
void Resources::OnPlayerTechResearched(GameCore::Player::Instance * pkPlayer, TechTypes tech) {
    if (pkPlayer == nullptr || pkPlayer->GetID() != GetPlayer().GetID()) return;
    for (const auto * const pkResourceInfo : GameCore::Definitions::GetResourceDefinitions()) {
        if (pkResourceInfo == nullptr || pkResourceInfo->GetPrereqTech() == nullptr) continue;
        const auto * const pkTechInfo = pkResourceInfo->GetPrereqTechReference();
        if (pkTechInfo == nullptr || static_cast<TechTypes>(pkTechInfo->GetCollectionIndex()) != tech) continue;
        const auto * const pkCivicInfo = pkResourceInfo->GetPrereqCivicReference();
        if (pkCivicInfo != nullptr) {
            const CivicTypes eCivic = static_cast<CivicTypes>(pkCivicInfo->GetCollectionIndex());
            if (!pkPlayer->GetCulture().HasCivic(eCivic)) continue;
        }
        const ResourceTypes resource = static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex());
        GameCore::Game::Instance * const pkGame = GameCore::Context::Globals::GetGame();
        if (pkGame != nullptr) pkGame->GetSignals().OnPlayerResourceVisibilityChanged.Dispatch(m_pPlayer.edit(), resource);
        RevealResourceOnVisibleTiles(resource);
    }
}

// Linux XP2 RVA 0x2b70650
void Resources::OnPlayerCivicCulturevated(GameCore::Player::Instance * pkPlayer, CivicTypes civic) {
    if (pkPlayer == nullptr || pkPlayer->GetID() != GetPlayer().GetID()) return;
    for (const auto * const pkResourceInfo : GameCore::Definitions::GetResourceDefinitions()) {
        if (pkResourceInfo == nullptr || pkResourceInfo->GetPrereqCivic() == nullptr) continue;
        const auto * const pkCivicInfo = pkResourceInfo->GetPrereqCivicReference();
        if (pkCivicInfo == nullptr || static_cast<CivicTypes>(pkCivicInfo->GetCollectionIndex()) != civic) continue;
        const auto * const pkTechInfo = pkResourceInfo->GetPrereqTechReference();
        if (pkTechInfo != nullptr) {
            const TechTypes eTech = static_cast<TechTypes>(pkTechInfo->GetCollectionIndex());
            if (!pkPlayer->GetTechs().HasTech(eTech)) continue;
        }
        const ResourceTypes resource = static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex());
        GameCore::Game::Instance * const pkGame = GameCore::Context::Globals::GetGame();
        if (pkGame != nullptr) pkGame->GetSignals().OnPlayerResourceVisibilityChanged.Dispatch(m_pPlayer.edit(), resource);
        RevealResourceOnVisibleTiles(resource);
    }
}

// Linux XP2 RVA 0x2b707b0
void Resources::OnResourceTraded(ResourceTypes resource, const GameCore::Player::CityID & fromCity, const GameCore::Player::CityID & toCity) {
    if (resource == ResourceTypes(-1)) return;
    if (fromCity.GetOwner() == GetPlayer().GetID())
        ChangeResourceAmount(resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, -1);
    if (toCity.GetOwner() == GetPlayer().GetID())
        ChangeResourceAmount(resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, 1);
}

// Linux XP2 RVA 0x2b71210
void Resources::ChangeResourceStockpileCapModifier(ResourceTypes resource, int iModifier) {
    if (resource == ResourceTypes(-1)) return;
    const auto * const pkResourceInfo = GameCore::Definitions::GetResourceDefinitions().At(static_cast<uint>(resource));
    if (pkResourceInfo == nullptr) return;
    const int iChange = GameCore::Rules::Economic::Get().AdjustForGameSpeed(iModifier);
    m_aiResourceStockpileCapModifier.edit()[static_cast<uint>(resource)] += iChange;
}

// Linux XP2 RVA 0x2b71270
void Resources::GetResourceStockpileCaps(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & caps) const {
    caps.clear();
    caps.resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    for (const auto * const pkResourceInfo : GameCore::Definitions::GetResourceDefinitions()) {
        if (pkResourceInfo == nullptr) continue;
        const ResourceTypes resource = static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex());
        caps[static_cast<int>(resource)] = GetResourceStockpileCap(resource);
    }
}

} // namespace GameCore::Player
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/CityResource.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/City/CManager.hpp"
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
