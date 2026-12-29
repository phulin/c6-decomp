#pragma once
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
namespace GameCore::Pathfinder {
inline PackedCoord::PackedCoord(unsigned x, unsigned y)
    : m_data(static_cast<unsigned short>((x << 8) | (y & 0xff))) {}
}
namespace GameCore::Pathfinder {
inline PlotCoord PackedCoord::GetCoord() {
    return {static_cast<int>(GetX()), static_cast<int>(GetY())};
}
}
namespace GameCore::Pathfinder {
inline unsigned PackedCoord::GetX() { return m_data >> 8; }
}
namespace GameCore::Pathfinder {
inline unsigned PackedCoord::GetY() { return m_data & 0xff; }
}
