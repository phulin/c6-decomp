#pragma once

#include "Libraries.hpp"

namespace Types::Details {

template<bool bPOD>
struct DynamicArrayUtility {
    // XP2 declaration 0x2d076a0
    // XP2 declaration 0x2d1d010
    template<class MethodT0>
    static void construct(MethodT0 * pkBegin, unsigned int nSize);
    // XP2 declaration 0x2d076d0
    // XP2 declaration 0x2d1d040
    template<class MethodT0>
    static void destruct(MethodT0 * pkBegin, unsigned int nSize);
};

} // namespace Types::Details
