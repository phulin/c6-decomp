#pragma once

#include "Libraries.hpp"

#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"

namespace GameCore {

class NationalParkID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x2765280
    NationalParkID();
    // XP2 declaration 0x2a08fa0
    NationalParkID(GameCore::PlayerTypes playerID, uint objectID);
    void Set(const GameCore::Player::ComponentID &);
};

} // namespace GameCore
