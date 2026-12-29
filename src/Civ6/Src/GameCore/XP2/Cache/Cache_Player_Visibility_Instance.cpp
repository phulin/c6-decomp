#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Cache/Map/Functions.hpp"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include <cstring>
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceOwner.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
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
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"

namespace GameCore::Cache::Map::Player::Visibility {

// Linux XP2 RVA 0x27f49d0
Instance::Layer::~Layer() {
    Destroy();
}

// Linux XP2 RVA 0x27f49e0
void Instance::Layer::Destroy() {
    delete[] m_pCount;
    m_pCount = nullptr;
    m_uiCount = 0;
}

// Linux XP2 RVA 0x27f4c30
void Instance::Layer::Initialize(uint uiPlotCount, uint uiGridWidth) {
    if (m_uiCount != uiPlotCount) Destroy();
    m_uiCount = uiPlotCount;
    m_uiGridWidth = uiGridWidth;
    if (!uiPlotCount) return;
    if (!m_pCount) {
        m_pCount = new (Platform::GetMemBlockType(),
            C6_SRC_XP2_CACHE("Cache_Player_Visibility_Instance.cpp"),
            89, 51, 0) EntryType[uiPlotCount];
    }
    Platform::memset(m_pCount, 0, uiPlotCount * sizeof(EntryType));
}

// Linux XP2 RVA 0x27f4cb0
Instance::Instance()
    : m_uiPlotCount(0), m_pbRevealed(nullptr) {}

// Linux XP2 RVA 0x27f4cd0
Instance::~Instance() {
    Destroy();
}

// Linux XP2 RVA 0x27f4cf0
void Instance::Destroy() {
    m_aLayers.clear();
    delete[] m_pbRevealed;
    m_pbRevealed = nullptr;
    m_uiPlotCount = 0;
}

// Linux XP2 RVA 0x27f4d20
void Instance::Initialize(uint uiPlotCount, uint uiGridWidth) {
    if (m_uiPlotCount && m_uiPlotCount != uiPlotCount) Destroy();
    m_uiPlotCount = uiPlotCount;
    m_uiGridWidth = uiGridWidth;
    m_uiGridHeight = uiGridWidth ? uiPlotCount / uiGridWidth : 0;
    m_aLayers.clear();
    m_pkPlotVisibilityLayer = &GetLayer(0x11351026);
    if (m_uiPlotCount) {
        if (!m_pbRevealed) m_pbRevealed = new (Platform::GetMemBlockType(),
            C6_SRC_XP2_CACHE("Cache_Player_Visibility_Instance.cpp"),
            131, 51, 0) bool[uiPlotCount];
        Platform::memset(m_pbRevealed, 0, uiPlotCount * sizeof(bool));
    }
}

// Linux XP2 RVA 0x27f4e90
GameCore::Cache::Map::Player::Visibility::Instance::Layer & Instance::AddLayer(uint uiLayerID) {
    return GetLayer(uiLayerID);
}

// Linux XP2 RVA 0x27f4dd0
Instance::Layer & Instance::GetLayer(uint uiLayerID) {
    for (auto layer = m_aLayers.begin(); layer != m_aLayers.end(); ++layer)
        if (layer->m_id == uiLayerID) return *layer;
    {
        Instance::Layer layer(uiLayerID);
        m_aLayers.push_back(std::move(layer));
    }
    m_aLayers.back().m_uiIndex = m_aLayers.size() - 1;
    m_aLayers.back().Initialize(m_uiPlotCount, m_uiGridWidth);
    return m_aLayers.back();
}

// Linux XP2 RVA 0x27f4ed0
const GameCore::Cache::Map::Player::Visibility::Instance::Layer * Instance::FindLayer(uint uiLayerID) const {
    for (auto layer = m_aLayers.begin(); layer != m_aLayers.end(); ++layer)
        if (layer->m_id == uiLayerID) return layer;
    return nullptr;
}

// Linux XP2 RVA 0x27f5290
Instance::Layer::Layer(uint id)
    : m_id(id), m_uiIndex(UINT32_MAX), m_uiCount(0), m_pCount(nullptr) {}

} // namespace GameCore::Cache::Map::Player::Visibility

namespace GameCore::Cache::Map::Player::Visibility {

// Linux XP2 RVA 0x27aa900
const GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType * Instance::Layer::GetEntry(uint uiPlotIndex) const {
    return m_pCount + uiPlotIndex;
}

// Linux XP2 RVA 0x27f4aa0
void Instance::FillRevealedCache(const GameCore::Map::Player::Visibility::Instance * pkVisibility, GameCore::Map::Player::Visibility::VisibilityGroup eGroup, bool * pkBuffer, uint uiBufferElementSize) {
    uint count = pkVisibility->m_uiPlotCount.get();
    if (count >= uiBufferElementSize) count = uiBufferElementSize;
    const auto& revealed = pkVisibility->GetGroupRevealedStateArray(eGroup);
    std::memcpy(pkBuffer, revealed.data(), count);
}

// Linux XP2 RVA 0x27f4a10
void Instance::Initialize(const GameCore::Map::Player::Visibility::Instance * pkVisibility, bool) {
    m_eOwner = pkVisibility->GetPlayerID();
    constexpr auto group = GameCore::Map::Player::Visibility::COMBINED;
    FillRevealedCache(pkVisibility, group, m_pbRevealed, m_uiPlotCount);
    for (uint i = 0; i < m_aLayers.size(); ++i)
        FillLayerCache(pkVisibility, group, i, m_aLayers[i].m_pCount, m_uiPlotCount);
}

// Linux XP2 RVA 0x27f4ae0
void Instance::FillLayerCache(const GameCore::Map::Player::Visibility::Instance * pkVisibility, GameCore::Map::Player::Visibility::VisibilityGroup eGroup, uint uiLayerIndex, Instance::Layer::EntryType * pkBuffer, uint uiBufferSize) {
    if (!pkBuffer) return;
    const auto* layer = pkVisibility->GetLayerIndex(eGroup, uiLayerIndex);
    if ((!layer || !layer->IsInitialized()) &&
        eGroup == GameCore::Map::Player::Visibility::COMBINED)
        layer = pkVisibility->GetLayerIndex(GameCore::Map::Player::Visibility::EXPLICIT, uiLayerIndex);
    if (!layer || !layer->IsInitialized()) return;
    if (layer->GetSize() < uiBufferSize) uiBufferSize = layer->GetSize();
    std::memcpy(pkBuffer, layer->m_pCount, uiBufferSize * sizeof(Instance::Layer::EntryType));
}

// Linux XP2 RVA 0x27f4ba0
void Instance::Update(const GameCore::Map::Player::Visibility::Instance * pkVisibility, bool) {
    constexpr auto group = GameCore::Map::Player::Visibility::COMBINED;
    FillRevealedCache(pkVisibility, group, m_pbRevealed, m_uiPlotCount);
    for (uint i = 0; i < m_aLayers.size(); ++i)
        FillLayerCache(pkVisibility, group, i, m_aLayers[i].m_pCount, m_uiPlotCount);
}

} // namespace GameCore::Cache::Map::Player::Visibility

namespace GameCore::Cache::Map::Player::Visibility {

// Linux XP2 RVA 0x27f4ea0
bool Instance::IsLayerVisible(uint uiPlotIndex, uint uiLayerID) const {
    auto* layer = FindLayer(uiLayerID);
    if (layer) return layer->GetCount(uiPlotIndex) > 0;
    return false;
}

} // namespace GameCore::Cache::Map::Player::Visibility

namespace GameCore::Cache::Map::Player::Visibility {

// Linux XP2 RVA 0x27f5030
GameCore::Cache::Map::Player::Visibility::Instance::Layer * Instance::FindLayer(uint uiLayerID) {
    GameCore::Cache::Map::Player::Visibility::Instance::Layer * it2 = m_aLayers.begin();
    while (it2 != m_aLayers.end()) {
        if (it2->m_id == uiLayerID) return it2;
        ++it2;
    }
    return nullptr;
}

// Linux XP2 RVA 0x27aa860
bool Instance::IsRevealed(const GameCore::PlotCoord & kCoord) const {
    return m_pbRevealed[(m_uiGridWidth * kCoord.y) + kCoord.x];
}

// Linux XP2 RVA 0x2c918d0
bool Instance::IsValid(int iX, int iY) const {
    if (m_uiGridWidth > iX) return m_uiGridHeight > iY;
    return false;
}

// Linux XP2 RVA 0x2c91900
bool Instance::IsValid(uint uiPlotIndex) const {
    return (m_uiGridHeight * m_uiGridWidth) > uiPlotIndex;
}

} // namespace GameCore::Cache::Map::Player::Visibility
