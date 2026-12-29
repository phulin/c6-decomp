#pragma once

#include <cstring>

namespace Platform {

namespace Details {
template<class T> std::size_t impl_strlen(const T*);
}

inline std::size_t strlen(const char* text) { return std::strlen(text); }
inline std::size_t strlen(const char16_t* text) { return Details::impl_strlen(text); }

} // namespace Platform
