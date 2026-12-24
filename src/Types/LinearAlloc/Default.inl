#pragma once

#include "Types/LinearAlloc/Default.hpp"
#include "Types/LinearAlloc/DefaultStatic.inl"

namespace Types::LinearAlloc {

// Linux XP2 RVA 0x1fcdfc0
template<unsigned Pool, unsigned Tag>
Default<Pool, Tag>::Default() = default;

} // namespace Types::LinearAlloc
