#pragma once

#include "GameCore/Map/IInstance.hpp"
#include "Hex/GridPolicy_Base.hpp"

namespace Hex {

// Linux XP2 RVA 0x20ee4c0
// Linux XP2 RVA 0x20ef850
template<class Visitor>
void EnumerateNeighborhood(const HEXVec_i& center, unsigned radius, Visitor& visit) {
    // These callers use i,j directly, without either offset-coordinate conversion.
    Simulation::Hexspace::EnumerateNeighborhood({center.i, center.j}, radius,
        [&](GameCore::PlotCoord point) { visit(HEXVec_i(point.x, point.y)); });
}

} // namespace Hex
