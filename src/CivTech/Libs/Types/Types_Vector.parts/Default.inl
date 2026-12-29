#pragma once

#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultStatic.inl"

namespace Types::LinearAlloc {

// Linux XP2 RVA 0x1fcdfc0
template<unsigned Pool, unsigned Tag>
Default<Pool, Tag>::Default() = default;

} // namespace Types::LinearAlloc
