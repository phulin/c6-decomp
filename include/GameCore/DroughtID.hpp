#pragma once

#include "GameCore/Player/ComponentID.hpp"

namespace GameCore {

class DroughtID : public GameCore::Player::ComponentID {
public:
    DroughtID(unsigned int objectID);
    GameCore::DroughtID & operator=(const GameCore::DroughtID &);
    DroughtID(const GameCore::DroughtID &);
    DroughtID(GameCore::DroughtID &&);
    GameCore::DroughtID & operator=(GameCore::DroughtID &&);
    DroughtID();
};

} // namespace GameCore
