#pragma once

#include "Hex/GridPolicy_Base.hpp"

namespace Hex {

// Linux XP2 RVA 0x20ee4c0
// Linux XP2 RVA 0x20ef850
// Linux XP2 RVA 0x20d2140
// Linux XP2 RVA 0x20d21d0
// Linux XP2 RVA 0x20d7830
// Linux XP2 RVA 0x20d78c0
// Linux XP2 RVA 0x23b6040
template<class Visitor>
void EnumerateNeighborhood(const HEXVec_i& center, unsigned radius, Visitor& visit) {
    // Host TRANSLATIONS order. Unlike +=, translation preserves a noncanonical k.
    constexpr int offsets[][2] = {{0, 1}, {-1, 0}, {1, -1}, {0, -1}, {1, 0}, {-1, 1}};
    constexpr unsigned along[] = {1, 2, 0, 4, 5, 3};
    const auto translate = [&](const HEXVec_i& base, unsigned direction, unsigned distance) {
        const HEXVec_i delta(int(distance * offsets[direction][0]), int(distance * offsets[direction][1]));
        return HEXVec_i(int(unsigned(base.i) + delta.i), int(unsigned(base.j) + delta.j),
                        int(unsigned(base.k) + delta.k));
    };
    visit(center);
    for (unsigned ring = 1; ring <= radius; ++ring) {
        for (unsigned side = 0; side < 6; ++side) {
            const auto corner = translate(center, side, ring);
            visit(corner);
            for (unsigned step = 1; step < ring; ++step)
                visit(translate(corner, along[side], step));
        }
    }
}

} // namespace Hex
