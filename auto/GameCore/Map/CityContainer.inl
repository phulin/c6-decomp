#pragma once
#include "GameCore/Map/CityContainer.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/PlotCoord.hpp"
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
inline GameCore::Player::ComponentID CityContainer::GetCity(int x, int y) const {
    return GetCity(PlotCoord(x, y));
}
}
namespace GameCore::Map {
inline GameCore::Player::ComponentID CityContainer::GetDistrict(int x, int y) const {
    return GetDistrict(PlotCoord(x, y));
}
}
