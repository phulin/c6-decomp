#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

static constexpr const char* kSourceFile = C6_GAME_FILE(R"(XP2\Cache\Cache_Player_Visibility_Manager.cpp)", "XP2/Cache/Cache_Player_Visibility_Manager.cpp");

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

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

// Linux XP2 RVA 0x27f5ab0
void Manager::UninitializePlayer(GameCore::PlayerTypes ePlayer) {
    if (!m_bIsInitialized) return;
    GameCore::Map::Player::Visibility::Manager::GetInstance().GetLayerCount();
    const int index = GetPlayerToIndex()[int(ePlayer)];
    if (index >= 0 && m_aAllocatedPlayerVisibility[index])
        m_aAllocatedPlayerVisibility[index]->Destroy();
}

// Linux XP2 RVA 0x27f5710
void Manager::Initialize(const GameCore::Map::Player::Visibility::Manager& manager, bool initializeChildren) {
    m_bIsInitialized = true;
    m_uiPlayerCount = manager.GetPlayerCount();
    if (!initializeChildren) return;

    const uint layers = manager.GetLayerCount();
    m_pkNoVisibility.reset(new (Platform::GetMemBlockType(),
                                kSourceFile,
                                62, 51, 0) Instance);
    m_pkNoVisibility->Initialize(m_uiPlotCount, m_uiGridWidth);
    m_pkAllVisibility.reset(new (Platform::GetMemBlockType(),
                                 kSourceFile,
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
    if (std::size_t(index) >= m_aAllocatedPlayerVisibility.size())
        m_aAllocatedPlayerVisibility.resize(std::size_t(index) + 1);
    auto* visibility = new (Platform::GetMemBlockType(),
                            kSourceFile,
                            107, 51, 0) Instance;
    m_aAllocatedPlayerVisibility[index].reset(visibility);
    if (!visibility) return;
    visibility->Initialize(m_uiPlotCount, m_uiGridWidth);
    for (uint i = 0; i < layers; ++i)
        visibility->AddLayer(live.GetLayerIndexID(i));
    visibility->Initialize(&live.GetVisibilityByIndex(index), initializeChildren);
}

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

// Linux XP2 RVA 0x27f5d80
bool Manager::IsVisibleToNonOwner(const GameCore::Cache::Unit::Instance * pkUnit) const {
    for (auto& instance : GameCore::Cache::Player::Manager::GetInstance().GetAliveIDs()) {
        if (instance != pkUnit->GetOwner() && GetVisibility(instance).IsVisible(pkUnit)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x27f56a0
void Manager::Destroy() {
    m_aAllocatedPlayerVisibility.clear();
    m_bIsInitialized = false;
}

} // namespace GameCore::Cache::Map::Player::Visibility
