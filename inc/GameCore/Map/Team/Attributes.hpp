#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore::Map::Team {

class Attributes {
public:
    // XP2 declaration 0x2a4da70
    Attributes() = default;
    // XP2 declaration 0x2a4da80
    ~Attributes() = default;
    // XP2 declaration 0x2a4daa0
    void Initialize(uint iPlotCount);
    // XP2 declaration 0x2a4da90
    void Destroy();
};

} // namespace GameCore::Map::Team
