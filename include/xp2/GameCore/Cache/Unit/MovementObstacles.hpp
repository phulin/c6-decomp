#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Unit {

class MovementObstacles {
public:
    // XP2 declaration 0x27b3aa0
    MovementObstacles();
    // XP2 declaration 0x27b3b00
    ~MovementObstacles();
private:
    GameCore::Cache::Unit::PlotList rivers;  // 0x0
};

} // namespace xp2::GameCore::Cache::Unit
