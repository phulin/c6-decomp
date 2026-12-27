#pragma once

#include "Libraries.hpp"

namespace Types {

template<class VALUE_T>
struct NullSelector {
    // XP2 declaration 0x28e93a0
    // XP2 declaration 0x2bfe990
    // XP2 declaration 0x2c2d250
    bool operator()(const VALUE_T & kValue);
};

} // namespace Types
