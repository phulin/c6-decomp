#pragma once

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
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
