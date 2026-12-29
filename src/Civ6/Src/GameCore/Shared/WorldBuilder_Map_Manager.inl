#pragma once

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Map_Manager.h"
namespace GameCore::WorldBuilder::Map {
inline uint CommandSetTerrain::GetType() const {
    return 0x3e84da5b;
}
}

namespace GameCore::WorldBuilder::Map {
inline uint CommandSetFeature::GetType() const {
    return 0xe925fc8c;
}
}

namespace GameCore::WorldBuilder::Map {
inline uint CommandSetImprovement::GetType() const {
    return 0xa4f6b604;
}
}

namespace GameCore::WorldBuilder::Map {
inline uint CommandSetResource::GetType() const {
    return 0x2ebae274;
}
}

namespace GameCore::WorldBuilder::Map {
inline uint CommandSetRoute::GetType() const {
    return 0x4286aac7;
}
}

namespace GameCore::WorldBuilder::Map {
inline uint CommandEditRiver::GetType() const {
    return 0x29ac508a;
}
}

namespace GameCore::WorldBuilder::Map {
inline uint CommandEditCliff::GetType() const {
    return 0x389d71b2;
}
}

namespace GameCore::WorldBuilder::Map {
inline uint CommandSetRevealed::GetType() const {
    return 0x346b06fc;
}
}
