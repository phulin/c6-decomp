#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Map {

// Native base: public Types::InlineVector<GameCore::Player::ComponentID, DEFAULT_INFO_ARRAY_SIZE, true, Platform::c_eMPoolGameCore>
class ComponentIDFixedVector {
public:
    // XP2 declaration 0x24272d0
    ComponentIDFixedVector(const GameCore::Map::ComponentIDFixedVector &);
    // XP2 declaration 0x27c4560
    GameCore::Map::ComponentIDFixedVector & operator=(const GameCore::Map::ComponentIDFixedVector &);
    // XP2 declaration 0x2a4eec0
    ComponentIDFixedVector();
};

} // namespace GameCore::Map
