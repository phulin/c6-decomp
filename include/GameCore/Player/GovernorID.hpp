#pragma once

#include "GameCore/Player/ComponentID.hpp"

namespace GameCore::Player {

class GovernorID : public GameCore::Player::ComponentID {
public:
    GovernorID();
    GovernorID(GameCore::PlayerTypes playerID, unsigned int objectID);
};

} // namespace GameCore::Player
