#pragma once

#include <type_traits>

struct CivicTypesHash {
    template<class T>
    // Linux XP2 RVA 0x2520560
    std::underlying_type_t<T> operator()(T value) const {
        return static_cast<std::underlying_type_t<T>>(value);
    }
};

struct TechTypesHash {
    template<class T>
    // Linux XP2 RVA 0x252b1b0
    std::underlying_type_t<T> operator()(T value) const {
        return static_cast<std::underlying_type_t<T>>(value);
    }
};
