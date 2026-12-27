#pragma once

#include "Libraries.hpp"

#include "GameCore/IDType.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"

namespace GameCore::Game::Gossip {

struct SpyData {
    GameCore::PlayerTypes eSpyPlayer;
    GameCore::IDType cityID;
    bool bDetected;
};

} // namespace GameCore::Game::Gossip
