#pragma once

#include "Libraries.hpp"

#include "GameCore/IDType.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"

namespace GameCore::Game::Gossip {

struct ConquerCityData {
    GameCore::PlayerTypes eOldOwner;
    GameCore::IDType newCityID;
};

} // namespace GameCore::Game::Gossip
