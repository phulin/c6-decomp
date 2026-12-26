#include "GameCore/Pathfinder/PackedCoord.hpp"
#include "GameCore/PlotCoordXY.inl"

namespace GameCore::Pathfinder {

// Linux XP2 RVA 0x2a52b30
PackedCoord::PackedCoord(unsigned x, unsigned y)
    : m_data(static_cast<unsigned short>((x << 8) | (y & 0xff))) {}

// Linux XP2 RVA 0x2a52ee0
unsigned PackedCoord::GetX() { return m_data >> 8; }

// Linux XP2 RVA 0x2a52ef0
unsigned PackedCoord::GetY() { return m_data & 0xff; }

// Linux XP2 RVA 0x2a525a0
PlotCoord PackedCoord::GetCoord() {
    return {static_cast<int>(GetX()), static_cast<int>(GetY())};
}

} // namespace GameCore::Pathfinder
