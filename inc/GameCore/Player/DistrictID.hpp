#pragma once

#include "Libraries.hpp"

#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"

namespace GameCore::Player {

class DistrictID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x242fcc0
    DistrictID();
    // XP2 declaration 0x206f2f0
    DistrictID(GameCore::PlayerTypes playerID, uint objectID);
    void Set(const GameCore::Player::ComponentID &);
};

} // namespace GameCore::Player
