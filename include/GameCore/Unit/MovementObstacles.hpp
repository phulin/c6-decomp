#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Unit/Movement/PlotEntry.hpp"

namespace GameCore::Unit {

class MovementObstacles {
public:
    // XP2 declaration 0x2ce59c0
    MovementObstacles();
    // XP2 declaration 0x2ce5a00
    ~MovementObstacles();
private:
    GameCore::Unit::Movement::PlotList rivers;  // 0x0
};

} // namespace GameCore::Unit
