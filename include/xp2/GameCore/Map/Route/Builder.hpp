#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map::Route {

class Builder {
public:
    // XP2 declaration 0x2bcd8d0
    void SetRoutePillaged(int iX, int iY, bool bPillaged);
    // XP2 declaration 0x2bce230
    bool RestoreVisualState();
};

} // namespace xp2::GameCore::Map::Route
