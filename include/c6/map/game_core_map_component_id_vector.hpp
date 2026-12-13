#pragma once

#include <vector>

namespace c6::initialization {
struct Occupant;
void AddOccupant(std::vector<Occupant>&, Occupant);
}

#if 0 // XP2 scaffold
// GameCore::Map::ComponentIDFixedVector
namespace GameCore::Map {
class ComponentIDFixedVector : public Types::InlineVector<GameCore::Player::ComponentID, DEFAULT_INFO_ARRAY_SIZE, true, Platform::c_eMPoolGameCore> {
public:
    // XP2 declaration 0x24272d0
    ComponentIDFixedVector(const GameCore::Map::ComponentIDFixedVector &);
    // XP2 declaration 0x27c4560
    GameCore::Map::ComponentIDFixedVector & operator=(const GameCore::Map::ComponentIDFixedVector &);
    // XP2 declaration 0x2a4eec0
    ComponentIDFixedVector();
};
}
#endif // XP2 scaffold
