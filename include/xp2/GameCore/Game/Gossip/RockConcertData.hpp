#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game::Gossip {

class RockConcertData {
public:
    // XP2 declaration 0x29cbff0
    RockConcertData();
    // XP2 declaration 0x29cc0a0
    ~RockConcertData();
private:
    GameCore::PlayerTypes eBandPlayer;  // 0x0
    GameCore::IDType cityID;  // 0x4
    String::Basic szBandName;  // 0x8
    GameCore::RockBandResultTypes eResult;  // 0x10
};

} // namespace xp2::GameCore::Game::Gossip
