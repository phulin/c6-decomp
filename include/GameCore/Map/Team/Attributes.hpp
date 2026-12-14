#pragma once

#include "xp2/types.hpp"

namespace GameCore::Map::Team {

class Attributes {
public:
    // XP2 declaration 0x2a4da70
    Attributes();
    // XP2 declaration 0x2a4da80
    ~Attributes();
    // XP2 declaration 0x2a4da90
    void Destroy();
    // XP2 declaration 0x2a4daa0
    void Initialize(unsigned int iPlotCount);
};

} // namespace GameCore::Map::Team
