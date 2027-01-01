#include <algorithm>
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_EventStream.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include <cstring>
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

static constexpr const char* kSourceFile = C6_GAME_FILE(R"(XP2\Cache\Cache_Player_Visibility_Instance.cpp)", "XP2/Cache/Cache_Player_Visibility_Instance.cpp");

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
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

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
            kSourceFile,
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
            kSourceFile,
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

// Linux XP2 RVA 0x27f4aa0
void Instance::FillRevealedCache(const GameCore::Map::Player::Visibility::Instance * pkVisibility, GameCore::Map::Player::Visibility::VisibilityGroup eGroup, bool * pkBuffer, uint uiBufferElementSize) {
    const uint count = pkVisibility->m_uiPlotCount.get();
    uiBufferElementSize = std::min(uiBufferElementSize, count);
    const auto& revealed = pkVisibility->GetGroupRevealedStateArray(eGroup);
    std::memcpy(pkBuffer, revealed.data(), uiBufferElementSize);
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

// Linux XP2 RVA 0x27f4ea0
bool Instance::IsLayerVisible(uint uiPlotIndex, uint uiLayerID) const {
    auto* layer = FindLayer(uiLayerID);
    if (layer) return layer->GetCount(uiPlotIndex) > 0;
    return false;
}

// Linux XP2 RVA 0x27f5030
GameCore::Cache::Map::Player::Visibility::Instance::Layer * Instance::FindLayer(uint uiLayerID) {
    GameCore::Cache::Map::Player::Visibility::Instance::Layer * it2 = m_aLayers.begin();
    while (it2 != m_aLayers.end()) {
        if (it2->m_id == uiLayerID) return it2;
        ++it2;
    }
    return nullptr;
}

} // namespace GameCore::Cache::Map::Player::Visibility

namespace GameCore::Cache::Map::Player::Visibility {

// Linux XP2 RVA 0x27f4f60
bool Instance::IsVisible(const GameCore::Cache::Unit::Instance* unit) const {
    if (unit != nullptr) {
        if (unit->GetLocation().IsValid()) {
            if (IsVisible(unit->GetLocation())) {
                const auto& kManager = Manager::GetInstance();
                if (unit->GetOwner() == m_eOwner || (!unit->HasHiddenVisibility() ||
                    IsLayerIndexVisible(unit->GetLocation(), kManager.GetHiddenVisibilityLayerIndex(HiddenVisibilityTypes::HIDDEN_VISIBILITY_1)))) {
                    if (unit->GetDefinition()->IsTeamVisibility()) {
                        if (unit->GetOwner() == m_eOwner) {
                            return true;
                        }
                    } else {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

} // namespace GameCore::Cache::Map::Player::Visibility

namespace GameCore::Cache::Map::Player::Visibility {

bool Instance::IsLayerIndexVisible(uint index, uint layer) const {
    if (layer < m_aLayers.size()) {
        return m_aLayers[layer].GetCount(index) > 0;
    }
    return false;
}

bool Instance::IsLayerIndexVisible(const PlotCoord& coord, uint layer) const {
    return IsLayerIndexVisible(coord.y * m_uiGridWidth + coord.x, layer);
}

} // namespace GameCore::Cache::Map::Player::Visibility
