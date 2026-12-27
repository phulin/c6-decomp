#pragma once

#include "Libraries.hpp"

namespace GameCore::Unit::Sight { class PlotEntry; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Unit::Sight {

using PlotArray = ::Types::Vector<GameCore::Unit::Sight::PlotEntry, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::Unit::Sight
