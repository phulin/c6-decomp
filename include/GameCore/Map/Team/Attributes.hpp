#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Map::Team {

class Attributes {
public:
    Attributes();
    ~Attributes();
    void Destroy();
    void Initialize(unsigned int iPlotCount);
};

} // namespace GameCore::Map::Team
