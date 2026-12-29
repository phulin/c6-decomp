#pragma once

#include "CivTech/Libs/Types/Types_FastDelegate.h"

namespace fastdelegate::detail {

// Linux XP2 RVA 0x216f630
template<class Out, class In>
Out horrible_cast(const In input) {
    horrible_union<Out, In> u;
    u.in = input;
    return u.out;
}

} // namespace fastdelegate::detail
