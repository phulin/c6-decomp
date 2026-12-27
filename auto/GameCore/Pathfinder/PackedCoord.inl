#pragma once
#include "GameCore/Pathfinder/PackedCoord.hpp"
namespace GameCore::Pathfinder {
inline PackedCoord::PackedCoord(unsigned x, unsigned y)
    : m_data(static_cast<unsigned short>((x << 8) | (y & 0xff))) {}
}
