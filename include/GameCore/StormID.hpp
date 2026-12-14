#pragma once

#include "xp2/types.hpp"
#include "c6/blocking.hpp"

namespace GameCore {

class StormID : public GameCore::Player::ComponentID {
public:
    StormID(unsigned int objectID);
    GameCore::StormID & operator=(const GameCore::StormID &);
    StormID(const GameCore::StormID &);
    StormID(GameCore::StormID &&);
    GameCore::StormID & operator=(GameCore::StormID &&);
    StormID();
};

} // namespace GameCore
