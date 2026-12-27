#pragma once
#include "GameCore/Cache/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.inl"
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
