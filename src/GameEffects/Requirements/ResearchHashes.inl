#pragma once

#include "CivicTypesHash.hpp"
#include "TechTypesHash.hpp"
#include "MSVC2012.inl"

// Linux XP2 RVA 0x2520560
template<class T>
typename std::underlying_type<T>::type CivicTypesHash::operator()(T value) const {
    return static_cast<typename std::underlying_type<T>::type>(value);
}

// Linux XP2 RVA 0x252b1b0
template<class T>
typename std::underlying_type<T>::type TechTypesHash::operator()(T value) const {
    return static_cast<typename std::underlying_type<T>::type>(value);
}
