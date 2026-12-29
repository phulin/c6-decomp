#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct CivicTypesHash {
    // XP2 declaration 0x2520560
    template<class MethodT0>
    typename std::underlying_type<MethodT0>::type operator()(MethodT0 t) const;
};
