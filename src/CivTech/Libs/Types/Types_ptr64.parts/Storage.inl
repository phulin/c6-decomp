#pragma once

#include "CivTech/Libs/Types/Types_ptr64.h"

namespace Types::Ptr64Support {

// Linux XP2 RVA 0x1fcdc40
template<class T>
Storage<T>::Storage() : ptr(nullptr) {}

} // namespace Types::Ptr64Support
