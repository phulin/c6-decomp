#pragma once

#include "Libraries.hpp"

namespace GameCore::Barbarian { class Instance; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Barbarian {

using TribeInstanceVector = ::Types::Vector<GameCore::Barbarian::Instance, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::Barbarian
