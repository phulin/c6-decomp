#pragma once

#include "Civ6/Src/GameCore/Shared/Random.h"
#include <utility>

namespace GameCore::Utilities {

// Linux XP2 RVA 0x28e8a90, 0x2d19af0, 0x2d57e00
template<class T>
void ShuffleArray(T* values, int count, Random& random) {
    for (int i = 0; i < count; ++i) {
        const int offset = random.Get(static_cast<unsigned short>(count - i), nullptr);
        if (offset) std::swap(values[i], values[i + offset]);
    }
}

} // namespace GameCore::Utilities
