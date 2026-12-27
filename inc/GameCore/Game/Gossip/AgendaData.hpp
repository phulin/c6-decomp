#pragma once

#include "Libraries.hpp"

#include "GameCore/LeaderTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"

namespace GameCore::Game::Gossip {

struct AgendaData {
    GameCore::LeaderTypes eAgendaLeader;
    GameCore::LeaderTypes eOtherLeader;
    GameCore::PlayerTypes eOtherPlayer;
    uint uiModifierHash;
};

} // namespace GameCore::Game::Gossip
