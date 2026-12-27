#pragma once

#include "Libraries.hpp"

#include "GameCore/Player/ComponentID.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Map {

class ComponentIDFixedVector : public ::Types::Vector<GameCore::Player::ComponentID, ::Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8, 1, 51> > {
public:
    // XP2 declaration 0x2a4ece0
    GameCore::Player::ComponentID * Find(const GameCore::Player::ComponentID & kInfo);
    // XP2 declaration 0x2a4ede0
    const GameCore::Player::ComponentID * Find(const GameCore::Player::ComponentID & kInfo) const;
    // XP2 declaration 0x2bf1050
    void Add(const GameCore::Player::ComponentID & kInfo);
    // XP2 declaration 0x2a4ed80
    bool Remove(const GameCore::Player::ComponentID & kInfo);
};

} // namespace GameCore::Map
