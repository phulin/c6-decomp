#pragma once

#include "Libraries.hpp"

namespace GameCore::Unit { class Instance; }

#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Unit {

using ConstInstanceArray = ::Types::Vector<const GameCore::Unit::Instance *, ::Types::LinearAlloc::DefaultInline<const GameCore::Unit::Instance *, 8, 1, 51> >;

} // namespace GameCore::Unit
