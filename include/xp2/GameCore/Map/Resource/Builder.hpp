#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map::Resource {

class Builder {
public:
    // XP2 declaration 0x2d0c760
    bool RestoreVisualState(const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d0c860
    bool RestoreVisualState();
};

} // namespace xp2::GameCore::Map::Resource
