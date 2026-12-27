#pragma once

#include "Libraries.hpp"

#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Game::Gossip {

struct CityStateData {
    GameCore::PlayerTypes eCityState;
    int iInfluenceAdded;
};

} // namespace GameCore::Game::Gossip
