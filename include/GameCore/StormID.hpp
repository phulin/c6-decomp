#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"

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
