#include "auto/GameCore/Cache/Map/Player/Visibility/Manager.inl"
#include "auto/GameCore/Cache/Map/Player/Visibility/Instance.inl"
#include "auto/GameCore/Cache/Player/Instance.inl"
#include "GameCore/Cache/Map/Player/Visibility/Manager.inl"
#include "GameCore/Cache/Player/Functions.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/Map/Functions.hpp"
#include "GameCore/Cache/Unit/InstanceOwner.inl"
#include "GameCore/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Cache/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Cache/Player/Manager.hpp"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "au/GameCore/Cache/Map/Player/Visibility/Manager.cpp.h"

namespace GameCore::Cache::Map::Player::Visibility {

static Manager* ms_pkInstance;

// Linux XP2 RVA 0x27f5660
Manager::Manager() : m_bIsInitialized(false) {
    ms_pkInstance = this;
}

// Linux XP2 RVA 0x27f5e40
Manager& Manager::GetInstance() {
    return *ms_pkInstance;
}

// Linux XP2 RVA 0x27f5680
void Manager::Initialize(uint uiPlotCount, uint uiGridWidth) {
    m_uiGridWidth = uiGridWidth;
    m_uiGridHeight = uiGridWidth ? uiPlotCount / uiGridWidth : 0;
    m_uiPlotCount = uiPlotCount;
}



// Linux XP2 RVA 0x27f5b00
void Manager::Uninitialize() {
    Destroy();
}

// Linux XP2 RVA 0x27f5b10
void Manager::Update(const GameCore::Map::Player::Visibility::Manager & kManager, bool bUpdateChildObjects) {
    for (unsigned i = 0; i < m_uiPlayerCount; ++i) {
        if (auto& player = m_aAllocatedPlayerVisibility[i])
            player->Update(&kManager.GetVisibilityByIndex(i), bUpdateChildObjects);
    }
    if (m_pkAllVisibility)
        m_pkAllVisibility->Update(&kManager.GetAllVisibilityInstance(), bUpdateChildObjects);
}

// Linux XP2 RVA 0x27f5e00
uint Manager::GetLayerCount() const {
    if (m_aAllocatedPlayerVisibility.size() > 0)
        return m_aAllocatedPlayerVisibility.front()->GetLayerCount();
    return 0;
}

// Linux XP2 RVA 0x27f5e20
uint Manager::GetLayerIndexID(uint uiIndex) const {
    if (m_aAllocatedPlayerVisibility.size() > 0)
        return m_aAllocatedPlayerVisibility.front()->GetLayerIndexID(uiIndex);
    return 0;
}

// Linux XP2 RVA 0x27f5700
const int * Manager::GetPlayerToIndex() const {
    return GameCore::Cache::Player::Manager::GetInstance().GetPlayerToIndex();
}





} // namespace GameCore::Cache::Map::Player::Visibility

namespace GameCore::Cache::Map::Player::Visibility {





// Linux XP2 RVA 0x27f5ab0
void Manager::UninitializePlayer(GameCore::PlayerTypes ePlayer) {
    if (!m_bIsInitialized) return;
    GameCore::Map::Player::Visibility::Manager::GetInstance().GetLayerCount();
    const int index = GetPlayerToIndex()[int(ePlayer)];
    if (index >= 0 && m_aAllocatedPlayerVisibility[index])
        m_aAllocatedPlayerVisibility[index]->Destroy();
}

} // namespace GameCore::Cache::Map::Player::Visibility

namespace GameCore::Cache::Map::Player::Visibility {

// Linux XP2 RVA 0x27f5710
void Manager::Initialize(const GameCore::Map::Player::Visibility::Manager& manager, bool initializeChildren) {
    m_bIsInitialized = true;
    m_uiPlayerCount = manager.GetPlayerCount();
    if (!initializeChildren) return;

    const uint layers = manager.GetLayerCount();
    m_pkNoVisibility.reset(new (Platform::GetMemBlockType(),
                                "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.cpp",
                                62, 51, 0) Instance);
    m_pkNoVisibility->Initialize(m_uiPlotCount, m_uiGridWidth);
    m_pkAllVisibility.reset(new (Platform::GetMemBlockType(),
                                 "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.cpp",
                                 65, 51, 0) Instance);
    m_pkAllVisibility->Initialize(m_uiPlotCount, m_uiGridWidth);
    for (uint i = 0; i < layers; ++i)
        m_pkAllVisibility->AddLayer(manager.GetLayerIndexID(i));
    m_pkAllVisibility->Initialize(&manager.GetAllVisibilityInstance(), initializeChildren);
    m_iRevealedImprovementTypeLayerIndex = m_pkAllVisibility->GetLayer(0xf7a356cf).GetIndex();
    m_iRevealedResourceTypeLayerIndex = m_pkAllVisibility->GetLayer(0xd180288f).GetIndex();
    m_iRevealedRouteTypeLayerIndex = m_pkAllVisibility->GetLayer(0xa8a6f95c).GetIndex();
    m_aHiddenTypeToLayerIndex[0] = m_pkAllVisibility->GetLayer(m_aHiddenTypeToLayerID[0]).GetIndex();
    for (uint i = 0; i < m_uiPlayerCount; ++i)
        InitializePlayer(manager.GetVisibilityByIndex(i).GetPlayerID(), true);
}

// Linux XP2 RVA 0x27f5950
void Manager::InitializePlayer(PlayerTypes player, bool initializeChildren) {
    if (!m_bIsInitialized) return;
    const auto& live = GameCore::Map::Player::Visibility::Manager::GetInstance();
    const uint layers = live.GetLayerCount();
    const int index = GetPlayerToIndex()[int(player)];
    if (index < 0) return;
    if (m_aAllocatedPlayerVisibility.size() <= std::size_t(index))
        m_aAllocatedPlayerVisibility.resize(std::size_t(index) + 1);
    auto* visibility = new (Platform::GetMemBlockType(),
                            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.cpp",
                            107, 51, 0) Instance;
    m_aAllocatedPlayerVisibility[index].reset(visibility);
    if (!visibility) return;
    visibility->Initialize(m_uiPlotCount, m_uiGridWidth);
    for (uint i = 0; i < layers; ++i)
        visibility->AddLayer(live.GetLayerIndexID(i));
    visibility->Initialize(&live.GetVisibilityByIndex(index), initializeChildren);
}

} // namespace GameCore::Cache::Map::Player::Visibility

namespace GameCore::Cache::Map::Player::Visibility {

} // namespace GameCore::Cache::Map::Player::Visibility

namespace GameCore::Cache::Map::Player::Visibility {

} // namespace GameCore::Cache::Map::Player::Visibility

namespace GameCore::Cache::Map::Player::Visibility {





} // namespace GameCore::Cache::Map::Player::Visibility

namespace GameCore::Cache::Map::Player::Visibility {

// Linux XP2 RVA 0x27f5c70
bool Manager::IsVisibleToAnyHuman(int iPlotIndex) const {
    for (auto& instance : GameCore::Cache::Player::Manager::GetInstance().GetAlive()) {
        if (instance->IsHuman() && GetVisibility(instance->GetID()).GetVisibilityCount(iPlotIndex) > 0) return true;
    }
    return false;
}

// Linux XP2 RVA 0x27f5d00
bool Manager::IsVisibleToAnyPlayer(int iPlotIndex) const {
    for (auto& instance : GameCore::Cache::Player::Manager::GetInstance().GetAlive()) {
        if (GetVisibility(instance->GetID()).GetVisibilityCount(iPlotIndex) > 0) return true;
    }
    return false;
}

} // namespace GameCore::Cache::Map::Player::Visibility

namespace GameCore::Cache::Map::Player::Visibility {

// Linux XP2 RVA 0x27f5d80
bool Manager::IsVisibleToNonOwner(const GameCore::Cache::Unit::Instance * pkUnit) const {
    for (auto& instance : GameCore::Cache::Player::Manager::GetInstance().GetAliveIDs()) {
        if (instance != pkUnit->GetOwner() && GetVisibility(instance).IsVisible(pkUnit)) return true;
    }
    return false;
}

} // namespace GameCore::Cache::Map::Player::Visibility
