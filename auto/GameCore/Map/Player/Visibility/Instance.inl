#pragma once
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Map/Player/Visibility/Instance.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
namespace GameCore::Map {
inline GameCore::PlayerTypes Player::Visibility::Instance::GetPlayerID() const {
    return m_ePlayer;
}
}
namespace GameCore::Map {
inline GameCore::Map::Player::Visibility::Manager & Player::Visibility::Instance::GetParent() const {
    return *m_pkParent;
}
}
namespace GameCore::Map {
inline const GameCore::Map::Player::Visibility::SharedVisibilityPlayerCount & Player::Visibility::Instance::GetOutgoingVisibility() const {
    return m_aOutgoingVisibility.get();
}
}
namespace GameCore::Map {
inline const GameCore::Map::Player::Visibility::SharedVisibilityPlayerCount & Player::Visibility::Instance::GetOutgoingVisibilityBlockers() const {
    return m_aOutgoingVisibilityBlockers.get();
}
}
namespace GameCore::Map {
inline GameCore::Map::Player::Visibility::Instance::Layer::EntryType Player::Visibility::Instance::GetGroupVisibilityCount(GameCore::Map::Player::Visibility::VisibilityGroup eGroup, uint uiPlotIndex) const {
    return m_aPlotVisibilityLayers[static_cast<uint>(eGroup)]->GetCount(uiPlotIndex);
}
}
namespace GameCore::Map {
inline uint Player::Visibility::Instance::GetLayerCount() const {
    return m_aExplicitLayers.get().size();
}
}
namespace GameCore::Map::Player::Visibility {
inline bool Instance::IsRevealed(const PlotCoord & kCoord) const {
    return GetGroupRevealedStateArray(COMBINED)[kCoord.x + kCoord.y * m_uiGridWidth.get()];
}
}
namespace GameCore::Map::Player::Visibility {
inline bool Instance::IsRevealed(int iX, int iY) const {
    return GetGroupRevealedStateArray(COMBINED)[iX + iY * m_uiGridWidth.get()];
}
}
namespace GameCore::Map::Player::Visibility {
inline bool Instance::IsRevealed(uint uiPlotIndex) const {
    return GetGroupRevealedStateArray(COMBINED)[uiPlotIndex];
}
}
namespace GameCore::Map::Player::Visibility {
inline bool Instance::IsRevealedToGroup(VisibilityGroup eGroup, uint uiPlotIndex) const {
    return GetGroupRevealedStateArray(eGroup)[uiPlotIndex];
}
}
namespace GameCore::Map::Player::Visibility {
inline Instance::Layer * Instance::EditLayerIndex(VisibilityGroup eGroup, uint uiLayerIndex) {
    if (eGroup == EXPLICIT) {
        auto& layers = m_aExplicitLayers;
        return uiLayerIndex < layers.get().size() ? &layers.edit()[uiLayerIndex] : nullptr;
    }
    if (eGroup == COMBINED) {
        auto& layers = m_aCombinedLayers;
        return uiLayerIndex < layers.get().size() ? &layers.edit()[uiLayerIndex] : nullptr;
    }
    return nullptr;
}
}
namespace GameCore::Map::Player::Visibility {
inline const Instance::Layer * Instance::GetLayerIndex(VisibilityGroup eGroup, uint uiLayerIndex) const {
    if (eGroup == EXPLICIT) {
        const auto& layers = m_aExplicitLayers.get();
        return uiLayerIndex < layers.size() ? &layers[uiLayerIndex] : nullptr;
    }
    if (eGroup == COMBINED) {
        const auto& layers = m_aCombinedLayers.get();
        return uiLayerIndex < layers.size() ? &layers[uiLayerIndex] : nullptr;
    }
    return nullptr;
}
}
namespace GameCore::Map::Player::Visibility {
inline uint Instance::GetLayerIDIndex(uint uiLayerID) const {
    const auto* layer = FindLayer(EXPLICIT, uiLayerID);
    return layer ? layer->GetIndex() : ~0u;
}
}
namespace GameCore::Map::Player::Visibility {
inline uint Instance::GetLayerIndexID(uint uiIndex) const {
    const auto& layers = m_aExplicitLayers.get();
    return uiIndex < layers.size() ? layers[uiIndex].m_id : ~0u;
}
}
namespace GameCore::Map::Player::Visibility {
inline void Instance::SetGroupVisibilityCount(VisibilityGroup eGroup, uint uiPlotIndex, int iCount) {
    if (eGroup == EXPLICIT || eGroup == COMBINED) m_aPlotVisibilityLayers[eGroup]->SetCount(uiPlotIndex, iCount);
}
}
namespace GameCore::Map::Player::Visibility {
inline Instance::Layer::EntryType * Instance::EditLayerIndexEntry(VisibilityGroup eGroup, uint uiPlotIndex, uint uiLayerIndex) {
    auto* layer = EditLayerIndex(eGroup, uiLayerIndex);
    return layer ? layer->GetEntry(uiPlotIndex) : nullptr;
}
}
namespace GameCore::Map::Player::Visibility {
inline Instance::Layer::EntryType * Instance::EditLayerEntry(VisibilityGroup eGroup, uint uiPlotIndex, uint uiLayerID) {
    auto* layer = FindLayer(eGroup, uiLayerID);
    return layer ? layer->GetEntry(uiPlotIndex) : nullptr;
}
}
