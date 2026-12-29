#include <cstring>
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Resources.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "au/GameCore/Cache/Player/ResourcesUpdate.cpp.h"

namespace GameCore::Cache::Player {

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
    Fill(pkResources, kValues, C6_CACHE_FULL);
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
