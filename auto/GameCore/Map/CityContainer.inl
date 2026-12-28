#pragma once
#include "GameCore/Map/CityContainer.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/PlotCoord.hpp"
inline void GameCore::Map::CityContainer::Uninitialize() {
}
inline void GameCore::Map::CityContainer::Clear() {
}
namespace GameCore::Map {
inline void CityContainer::Initialize(uint width, uint height) {
    m_uiWidth = width;
    m_uiHeight = height;
}
}
namespace GameCore::Map {
inline void CityContainer::AddCity(const GameCore::Player::ComponentID & kInfo, const GameCore::PlotCoord & kLocation) {}
}
namespace GameCore::Map {
inline void CityContainer::RemoveCity(const GameCore::Player::ComponentID & kInfo, const GameCore::PlotCoord & kLocation) {}
}
namespace GameCore::Map {
inline CityContainer::~CityContainer() = default;
}
