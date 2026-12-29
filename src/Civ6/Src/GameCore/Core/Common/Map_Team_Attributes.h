#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Map::Team {

class Attributes {
public:
    // XP2 declaration 0x2a4da70
    Attributes();
    // XP2 declaration 0x2a4da80
    ~Attributes();
    // XP2 declaration 0x2a4daa0
    void Initialize(uint iPlotCount);
    // XP2 declaration 0x2a4da90
    void Destroy();
};

inline Attributes::Attributes() = default;
}
namespace GameCore::Map::Team {
inline Attributes::~Attributes() = default;
}
