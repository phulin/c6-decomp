#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map::Feature {

class IVolcano {
public:
    // XP2 declaration 0x2dd9be0
    IVolcano();
    // XP2 declaration 0x2dd9c20
    // XP2 declaration 0x2dd9c30
    virtual ~IVolcano();
    // XP2 declaration 0x2ddce30
    IVolcano(const GameCore::Map::Feature::IVolcano &);
    // XP2 declaration 0x2ddd2b0
    GameCore::Map::Feature::IVolcano & operator=(const GameCore::Map::Feature::IVolcano &);
};

} // namespace xp2::GameCore::Map::Feature
