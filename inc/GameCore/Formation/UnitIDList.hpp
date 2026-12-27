#pragma once

#include "Libraries.hpp"

#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Formation {

using UnitIDList = ::Types::Vector<unsigned int, ::Types::LinearAlloc::DefaultInline<unsigned int, 4, 1, 51> >;

} // namespace GameCore::Formation
