#pragma once

#include "Types/Ptr64Support/Storage.hpp"

namespace Types::Ptr64Support {

// Linux XP2 RVA 0x1fcdc40
template<class T>
Storage<T>::Storage() : ptr(nullptr) {}

} // namespace Types::Ptr64Support
