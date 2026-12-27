#pragma once
#include "GameCore/Pathfinder/PackedCoord.hpp"
#include "GameCore/PlotCoordXY.inl"
namespace GameCore::Pathfinder {
inline PackedCoord::PackedCoord(unsigned x, unsigned y)
    : m_data(static_cast<unsigned short>((x << 8) | (y & 0xff))) {}
}
namespace GameCore::Pathfinder {
inline PlotCoord PackedCoord::GetCoord() {
    return {static_cast<int>(GetX()), static_cast<int>(GetY())};
}
}
