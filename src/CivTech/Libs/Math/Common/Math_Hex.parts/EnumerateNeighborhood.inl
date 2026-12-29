#pragma once

#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.inl"

namespace Hex {

// Linux XP2 RVA 0x20d2140
// Linux XP2 RVA 0x20d21d0
// Linux XP2 RVA 0x20d7830
// Linux XP2 RVA 0x20d78c0
// Linux XP2 RVA 0x20ee4c0
// Linux XP2 RVA 0x20ef850
// Linux XP2 RVA 0x23b6040
// Linux XP2 RVA 0x2a44850
template<class Visitor>
void EnumerateNeighborhood(const HEXVec_i & center, unsigned radius, Visitor & visit) {
    static const int aIndex[6] = {1, 2, 0, 4, 5, 3};
    visit(center);
    for (unsigned ring = 1; ring <= radius; ++ring) {
        for (unsigned side = 0; side < 6; ++side) {
            const HEXVec_i corner = center + HEXVec_i::TRANSLATIONS[side] * static_cast<int>(ring);
            visit(corner);
            for (unsigned step = 1; step < ring; ++step) {
                visit(corner + HEXVec_i::TRANSLATIONS[aIndex[side]] * static_cast<int>(step));
            }
        }
    }
}

} // namespace Hex
