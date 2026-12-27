#pragma once

#include "Libraries.hpp"

#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"

namespace GameCore::Player {

class GovernorID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x242fdb0
    GovernorID();
    // XP2 declaration 0x243d320
    GovernorID(GameCore::PlayerTypes playerID, uint objectID);
    void Set(const GameCore::Player::ComponentID &);
};

} // namespace GameCore::Player
