#pragma once

#include "GameCore/Player/ComponentID.hpp"

namespace GameCore {

class NationalParkID : public GameCore::Player::ComponentID {
public:
    GameCore::NationalParkID & operator=(GameCore::NationalParkID &&);
    GameCore::NationalParkID & operator=(const GameCore::NationalParkID &);
    NationalParkID(const GameCore::NationalParkID &);
    NationalParkID(GameCore::NationalParkID &&);
    NationalParkID();
    NationalParkID(GameCore::PlayerTypes playerID, unsigned int objectID);
};

} // namespace GameCore
