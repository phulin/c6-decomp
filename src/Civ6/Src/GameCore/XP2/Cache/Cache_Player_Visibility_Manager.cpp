#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.parts/Manager.inl"
#include "Reconstruction/inc/GameCore/Cache/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Reconstruction/inc/GameCore/Cache/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceOwner.inl"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/VisibilityUpdates.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"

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
                                C6_SRC_XP2_CACHE("Cache_Player_Visibility_Manager.cpp"),
                                62, 51, 0) Instance);
    m_pkNoVisibility->Initialize(m_uiPlotCount, m_uiGridWidth);
    m_pkAllVisibility.reset(new (Platform::GetMemBlockType(),
                                 C6_SRC_XP2_CACHE("Cache_Player_Visibility_Manager.cpp"),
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
                            C6_SRC_XP2_CACHE("Cache_Player_Visibility_Manager.cpp"),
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
