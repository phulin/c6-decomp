#pragma once

#include "Libraries.hpp"

namespace GameCore::AI::Operation { struct OperationDef; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI::Operation {

using OperationDefList = ::Types::Vector<GameCore::AI::Operation::OperationDef, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::AI::Operation
