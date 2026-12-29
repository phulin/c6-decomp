#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
namespace GameCore::Cache::Map::Player::Visibility {
inline uint Instance::GetLayerCount() const {
    return m_aLayers.size();
}
}
namespace GameCore::Cache::Map::Player::Visibility {
inline uint Instance::GetLayerIndexID(uint uiIndex) const {
    return uiIndex < m_aLayers.size() ? m_aLayers[uiIndex].m_id : UINT32_MAX;
}
}
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
namespace GameCore::Cache::Map::Player::Visibility {
inline bool Instance::IsRevealed(uint uiPlotIndex) const {
    return m_pbRevealed[uiPlotIndex];
}
}
namespace GameCore::Cache::Map::Player::Visibility {
inline GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType Instance::GetVisibilityCount(uint uiPlotIndex) const {
    return m_pkPlotVisibilityLayer->GetCount(uiPlotIndex);
}
}
namespace GameCore::Cache::Map::Player::Visibility {
inline GameCore::Cache::Map::Player::Visibility::Instance::Layer::EntryType Instance::GetVisibilityCount(uint uiPlotIndex, uint uiLayerID) const {
    const auto* layer = FindLayer(uiLayerID);
    return layer ? layer->GetCount(uiPlotIndex) : 0;
}
}
namespace GameCore::Cache::Map::Player::Visibility {
inline const Instance::Layer::EntryType* Instance::GetLayerEntry(uint uiPlotIndex, uint uiLayerID) const {
    const auto* layer = FindLayer(uiLayerID);
    return layer ? layer->GetEntry(uiPlotIndex) : nullptr;
}
}
namespace GameCore::Cache::Map::Player::Visibility {
inline bool Instance::IsVisible(const GameCore::PlotCoord & kCoord) const {
    return m_pkPlotVisibilityLayer->GetCount((m_uiGridWidth * kCoord.y) + kCoord.x) > 0;
}
}
namespace GameCore::Cache::Map::Player::Visibility {
inline bool Instance::IsVisible(int iX, int iY) const {
    return m_pkPlotVisibilityLayer->GetCount(iX + (iY * m_uiGridWidth)) > 0;
}
}
namespace GameCore::Cache::Map::Player::Visibility {
inline bool Instance::IsVisible(uint uiPlotIndex) const {
    return m_pkPlotVisibilityLayer->GetCount(uiPlotIndex) > 0;
}
}
namespace GameCore::Cache::Map::Player::Visibility {
inline bool Instance::IsLayerVisible(int iX, int iY, uint uiLayerID) const {
    return IsLayerVisible(iX + (iY * m_uiGridWidth), uiLayerID);
}
}
