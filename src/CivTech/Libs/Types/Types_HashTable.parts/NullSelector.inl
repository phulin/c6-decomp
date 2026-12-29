#pragma once

#include "CivTech/Libs/Types/Types_HashTable.h"

namespace Types {

// Linux XP2 RVA 0x2bfe990
template<class T>
bool NullSelector<T>::operator()(const T&) { return true; }

} // namespace Types
