#pragma once

#include "Libraries.hpp"

#include "GameCore/GovernmentTypes.hpp"

namespace GameCore::Game::Gossip {

struct AnarchyData {
    GameCore::GovernmentTypes eNewGov;
    GameCore::GovernmentTypes eOldGov;
    int iTurns;
};

} // namespace GameCore::Game::Gossip
