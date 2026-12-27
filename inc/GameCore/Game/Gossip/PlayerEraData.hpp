#pragma once

#include "Libraries.hpp"

#include "GameCore/EraTypes.hpp"

namespace GameCore::Game::Gossip {

struct PlayerEraData {
    GameCore::EraTypes eOldEra;
    GameCore::EraTypes eNewEra;
};

} // namespace GameCore::Game::Gossip
