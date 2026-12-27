#pragma once

#include "Libraries.hpp"

namespace GameCore::Unit { struct EspionageBonus; }

namespace GameCore::Unit {

using EspionageBonusList = eastl::vector<GameCore::Unit::EspionageBonus, eastl::allocator>;

} // namespace GameCore::Unit
