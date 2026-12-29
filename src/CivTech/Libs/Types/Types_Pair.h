#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Types {

template<class T1, class T2>
struct pair {
    T1 first;
    T1 second;
    // XP2 declaration 0x21317c0
    pair();
    pair(const T1 &);
    pair(const T1 &, const T1 &);
    pair(const pair &);
    // XP2 declaration 0x2131870
    pair(pair && rhs);
    pair & operator=(const pair &);
    pair & operator=(pair &&);
    bool operator==(const pair &) const;
};

} // namespace Types
