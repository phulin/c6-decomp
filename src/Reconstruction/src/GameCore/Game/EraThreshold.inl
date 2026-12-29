#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game {

inline int ShiftAgeThreshold(int base, const eastl::vector<int>& shifts) {
    unsigned total = base;
    for (int shift : shifts) total += shift;
    const int result = static_cast<int>(total);
    return result < 0 ? 0 : result;
}

} // namespace GameCore::Game
