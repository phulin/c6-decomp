#pragma once
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
namespace GameCore::Map::Area {
inline Boundaries::Boundaries() noexcept
    : m_iNorthEdge(-1), m_iSouthEdge(-1), m_iEastEdge(-1), m_iWestEdge(-1) {}
}
