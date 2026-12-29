#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::PlayerDiplomacy::Reflection { struct Variants1; }

namespace GameCore::Cache::Player {

// XP2 declaration 0x27cdef0
bool operator==(const GameCore::PlayerDiplomacy::Reflection::Variants1 & lhs, const GameCore::PlayerDiplomacy::Reflection::Variants1 & rhs);

} // namespace GameCore::Cache::Player
