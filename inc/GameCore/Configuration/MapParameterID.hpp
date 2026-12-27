#pragma once

#include "Libraries.hpp"

#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"

namespace GameCore::Configuration {

class MapParameterID : public GameCore::Player::ComponentID {
public:
    MapParameterID();
    // XP2 declaration 0x2d5dcb0
    MapParameterID(uint objectID);
    MapParameterID(GameCore::PlayerTypes, uint);
    void Set(const GameCore::Player::ComponentID &);
};

} // namespace GameCore::Configuration
