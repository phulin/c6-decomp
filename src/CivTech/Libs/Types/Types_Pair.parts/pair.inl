#pragma once

#include "CivTech/Libs/Types/Types_Pair.h"

#include <utility>

namespace Types {

// Linux XP2 RVA 0x21317c0
template<class T1, class T2>
pair<T1, T2>::pair() {}

// Linux XP2 RVA 0x2131870
template<class T1, class T2>
pair<T1, T2>::pair(pair&& rhs) : first(std::move(rhs.first)), second(std::move(rhs.second)) {}

} // namespace Types
