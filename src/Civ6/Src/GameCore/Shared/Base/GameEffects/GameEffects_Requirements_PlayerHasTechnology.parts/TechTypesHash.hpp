#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct TechTypesHash {
    // XP2 declaration 0x252b1b0
    template<class MethodT0>
    typename std::underlying_type<MethodT0>::type operator()(MethodT0 t) const;
};
