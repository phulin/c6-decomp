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

#include <utility>

namespace Types {

// Linux XP2 RVA 0x21317c0
template<class T1, class T2>
pair<T1, T2>::pair() {}

// Linux XP2 RVA 0x2131870
template<class T1, class T2>
pair<T1, T2>::pair(pair&& rhs) : first(std::move(rhs.first)), second(std::move(rhs.second)) {}

} // namespace Types
