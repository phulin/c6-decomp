#pragma once

#include "GameCore/Player/ComponentID.hpp"

namespace GameCore {

class OneOffID : public GameCore::Player::ComponentID {
public:
    OneOffID(unsigned int objectID);
    OneOffID(const GameCore::OneOffID &);
    OneOffID(GameCore::OneOffID &&);
    GameCore::OneOffID & operator=(GameCore::OneOffID &&);
};

} // namespace GameCore
