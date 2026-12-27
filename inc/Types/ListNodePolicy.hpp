#pragma once

#include "Libraries.hpp"

#include "Types/NullListNodePolicy.hpp"

namespace Types {

template<class T>
struct ListNodePolicy : public ::Types::NullListNodePolicy {
    T data;
    ListNodePolicy();
    // XP2 declaration 0x2d4de40
    // XP2 declaration 0x2d57260
    ListNodePolicy(const T & x);
    void SV_Free();
};

} // namespace Types
