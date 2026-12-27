#pragma once

#include "Libraries.hpp"

#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"

namespace GameCore::Player {

class CityID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x2002820
    CityID();
    // XP2 declaration 0x1fe6b20
    CityID(GameCore::PlayerTypes playerID, uint objectID);
    void Set(const GameCore::Player::ComponentID &);
};

} // namespace GameCore::Player
