#pragma once
#include "GameCore/Map/Continent/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
namespace GameCore::Map {
inline void Continent::Instance::ChangeFertility(unsigned int uiDelta) {
    m_uiFertility += uiDelta;
}
}
namespace GameCore::Map {
inline const GameCore::Map::Area::Boundaries & Continent::Instance::GetBoundaries() const {
    return m_Boundaries;
}
}
