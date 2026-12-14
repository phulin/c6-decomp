#pragma once

#include "xp2/types.hpp"

namespace GameCore::Map::Team {

class Attributes {
public:
    Attributes();
    ~Attributes();
    void Destroy();
    void Initialize(unsigned int iPlotCount);
};

} // namespace GameCore::Map::Team
