#pragma once

#include "Libraries.hpp"

namespace GameCore::Unit { struct EspionageTimeReduction; }

namespace GameCore::Unit {

using EspionageTimeReductionList = eastl::vector<GameCore::Unit::EspionageTimeReduction, eastl::allocator>;

} // namespace GameCore::Unit
