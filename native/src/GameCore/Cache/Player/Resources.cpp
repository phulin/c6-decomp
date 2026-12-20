#include "GameCore/Cache/Player/Resources.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/PlayerResources/EventStream/Entry.hpp"
#include "GameCore/Player/Resources.hpp"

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
    m_kValues = kEventData.m_kValues;
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27e7bf0
Resources::~Resources() = default;

} // namespace GameCore::Cache::Player
