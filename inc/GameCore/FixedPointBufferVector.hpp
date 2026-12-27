#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "Types/BufferVector.hpp"

namespace GameCore {

using FixedPointBufferVector = ::Types::BufferVector<FixedPointT<8> >;

} // namespace GameCore
