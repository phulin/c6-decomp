#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Resources.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Resources_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"
#include <cstring>

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27e7be0
Resources::Resources(GameCore::Cache::Player::Instance * pkPlayer)
    : m_pkPlayer(pkPlayer) {}

// Linux XP2 RVA 0x27e7c40
void Resources::Uninitialize() {
    m_kValues.m_aiResources.clear();
    m_kValues.m_aiExportedResources.clear();
    m_kValues.m_aCityResourceAllocation.clear();
    m_kValues.m_aiReservedResources.clear();
    m_kValues.m_aAccumulatedResourcePerTurn.clear();
    m_kValues.m_aImportedResourcePerTurn.clear();
    m_kValues.m_aBonusResourcePerTurn.clear();
    m_kValues.m_aUnitResourceDemandPerTurn.clear();
    m_kValues.m_aPowerResourceDemandPerTurn.clear();
    m_kValues.m_aiResourceStockpileCap.clear();
}

// Linux XP2 RVA 0x27e7e00
void Resources::Update(const GameCore::Cache::PlayerResources::EventStream::Entry & kEventData, bool) {
    m_kValues.m_aiResources = kEventData.m_kValues.m_aiResources;
    m_kValues.m_aiExportedResources = kEventData.m_kValues.m_aiExportedResources;
    m_kValues.m_aCityResourceAllocation = kEventData.m_kValues.m_aCityResourceAllocation;
    m_kValues.m_aiReservedResources = kEventData.m_kValues.m_aiReservedResources;
    m_kValues.m_aAccumulatedResourcePerTurn = kEventData.m_kValues.m_aAccumulatedResourcePerTurn;
    m_kValues.m_aImportedResourcePerTurn = kEventData.m_kValues.m_aImportedResourcePerTurn;
    m_kValues.m_aBonusResourcePerTurn = kEventData.m_kValues.m_aBonusResourcePerTurn;
    m_kValues.m_aUnitResourceDemandPerTurn = kEventData.m_kValues.m_aUnitResourceDemandPerTurn;
    m_kValues.m_aPowerResourceDemandPerTurn = kEventData.m_kValues.m_aPowerResourceDemandPerTurn;
    m_kValues.m_aiResourceStockpileCap = kEventData.m_kValues.m_aiResourceStockpileCap;
}

// Linux XP2 RVA 0x27e8050
void Resources::GetResourceAllocationCities(GameCore::ResourceTypes resource, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & cityIDs) const {
    cityIDs.clear();
    const auto& allocations = m_kValues.m_aCityResourceAllocation;
    auto allocation = allocations.begin();
    const auto end = allocations.end();
    for (; allocation != end; ++allocation) {
        if (allocation->m_eResource == resource) cityIDs.push_back(allocation->m_cityID);
    }
}

// Linux XP2 RVA 0x27e80c0
void Resources::GetCityResourceAllocations(uint cityID, ::Types::Vector<GameCore::ResourceTypes, ::Types::LinearAlloc::Default<1, 0> > & resources) const {
    resources.clear();
    const auto& allocations = m_kValues.m_aCityResourceAllocation;
    auto allocation = allocations.begin();
    const auto end = allocations.end();
    for (; allocation != end; ++allocation) {
        if (allocation->m_cityID == cityID) resources.push_back(allocation->m_eResource);
    }
}

Resources::~Resources() = default;
}

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27e8040
bool Resources::HasExportedResource(GameCore::ResourceTypes resource) const {
    return GetExportedResourceAmount(resource) > 0;
}

// Linux XP2 RVA 0x27e7ee0
bool Resources::HasResource(GameCore::ResourceTypes resource) const {
    return GetResourceAmount(resource) > 0;
}

// Linux XP2 RVA 0x27e8200
void Resources::GetResourcesExtractedByCity(uint cityID, GameCore::Player::ResourceSourceArray & kList) {
    GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetResources().GetResourcesExtractedByCity(cityID, kList);
}

// Linux XP2 RVA 0x27e8240
void Resources::GetResourcesExtractedByCity(uint cityID, GameCore::Player::ResourceSourceSummaryArray & kList) {
    GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetResources().GetResourcesExtractedByCity(cityID, kList);
}

// Linux XP2 RVA 0x27e8160
bool Resources::IsResourceBanned(GameCore::ResourceTypes resource) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetResources().IsBannedResource(resource) != 0;
}

// Linux XP2 RVA 0x27e8190
bool Resources::IsResourceExtractableAt(const GameCore::Cache::Map::Plot::Instance * plot) const {
    auto* map = GameCore::Context::Globals::GetMap();
    auto* plot2 = map->GetPlot(plot->GetX(), plot->GetY());
    auto& resources = GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetResources();
    return resources.IsResourceExtractableAt(plot2);
}

// Linux XP2 RVA 0x27e8130
bool Resources::IsResourceVisible(GameCore::ResourceTypes resource) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetResources().IsResourceVisible(resource);
}

// Linux XP2 RVA 0x27e7f50
int Resources::GetBonusResourcePerTurn(GameCore::ResourceTypes resource) const {
    return m_kValues.m_aBonusResourcePerTurn[static_cast<size_t>(GameCore::Types::GetIndex(resource))];
}

// Linux XP2 RVA 0x27e8020
int Resources::GetExportedResourceAmount(GameCore::ResourceTypes resource) const {
    return m_kValues.m_aiExportedResources[static_cast<size_t>(GameCore::Types::GetIndex(resource))];
}

// Linux XP2 RVA 0x27e7fb0
int Resources::GetPowerResourceDemandPerTurn(GameCore::ResourceTypes resource) const {
    m_pkPlayer->GetID();
    return m_kValues.m_aPowerResourceDemandPerTurn[static_cast<size_t>(GameCore::Types::GetIndex(resource))];
}

// Linux XP2 RVA 0x27e7ef0
int Resources::GetReservedResourceAmount(GameCore::ResourceTypes resource) const {
    return m_kValues.m_aiReservedResources[static_cast<size_t>(GameCore::Types::GetIndex(resource))];
}

// Linux XP2 RVA 0x27e7f10
int Resources::GetResourceAccumulationPerTurn(GameCore::ResourceTypes resource) const {
    return m_kValues.m_aAccumulatedResourcePerTurn[static_cast<size_t>(GameCore::Types::GetIndex(resource))];
}

// Linux XP2 RVA 0x27e7ec0
int Resources::GetResourceAmount(GameCore::ResourceTypes resource) const {
    return m_kValues.m_aiResources[static_cast<size_t>(GameCore::Types::GetIndex(resource))];
}

// Linux XP2 RVA 0x27e7ff0
int Resources::GetResourceStockpileCap(GameCore::ResourceTypes eResource) const {
    return m_kValues.m_aiResourceStockpileCap[static_cast<size_t>(GameCore::Types::GetIndex(eResource))];
}

// Linux XP2 RVA 0x27e7f80
int Resources::GetUnitResourceDemandPerTurn(GameCore::ResourceTypes resource) const {
    return m_kValues.m_aUnitResourceDemandPerTurn[static_cast<size_t>(GameCore::Types::GetIndex(resource))];
}

// Linux XP2 RVA 0x27e7c00
void Resources::Initialize(const GameCore::Player::Resources* pkSource, bool bInitializeChildObjects) { Update(pkSource, bInitializeChildObjects, false); }

// Linux XP2 RVA 0x27e7c10
void Resources::Update(const GameCore::Player::Resources* pkResources, bool bUpdateChildObjects, bool bSyncCheck) {
    if (bSyncCheck) Check(pkResources, m_kValues);
    Fill(pkResources, m_kValues, bUpdateChildObjects);
}

// Linux XP2 RVA 0x27e7cc0
void Resources::Check(const GameCore::Player::Resources* pkResources, const Values&) {
    Values kValues;
    Fill(pkResources, kValues, ::GameCore::Cache::FullCopy);
}

// Linux XP2 RVA 0x27e7d20
void Resources::Fill(const GameCore::Player::Resources* pkResources, Values& kValues, bool) {
    pkResources->GetAvailableResourceAmounts(kValues.m_aiResources);
    pkResources->GetExportedResourceAmounts(kValues.m_aiExportedResources);
    const uint uiCount = pkResources->GetCityResourceAllocation().size();
    kValues.m_aCityResourceAllocation.resize(uiCount);
    std::memcpy(kValues.m_aCityResourceAllocation.data(), pkResources->GetCityResourceAllocation().data(),
                uiCount * sizeof(GameCore::Player::CityResource));
    pkResources->GetReservedResourceAmounts(kValues.m_aiReservedResources);
    pkResources->GetAccumulatedResourcesPerTurn(kValues.m_aAccumulatedResourcePerTurn);
    pkResources->GetCityStateResourcesPerTurn(kValues.m_aImportedResourcePerTurn);
    pkResources->GetBonusResourcesPerTurn(kValues.m_aBonusResourcePerTurn);
    pkResources->GetUnitResourceDemandsPerTurn(kValues.m_aUnitResourceDemandPerTurn);
    pkResources->GetPowerResourceDemandsPerTurn(kValues.m_aPowerResourceDemandPerTurn);
    pkResources->GetResourceStockpileCaps(kValues.m_aiResourceStockpileCap);
}

} // namespace GameCore::Cache::Player

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Governor_Instance.h"

#ifdef _MSC_VER
namespace GameCore::Cache::Player {

int Resources::GetResourceImportPerTurn(ResourceTypes resource) const {
    return m_kValues.m_aImportedResourcePerTurn[static_cast<size_t>(GameCore::Types::GetIndex(resource))];
}

} // namespace GameCore::Cache::Player
#endif
