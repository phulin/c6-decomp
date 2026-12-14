#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Unit {

class MovementObstacles {
public:
    // XP2 declaration 0x2ce59c0
    MovementObstacles();
    // XP2 declaration 0x2ce5a00
    ~MovementObstacles();
private:
    GameCore::Unit::Movement::PlotList rivers;  // 0x0
};

} // namespace xp2::GameCore::Unit
