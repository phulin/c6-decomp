#pragma once

#include "xp2/types.hpp"

#include <string>

namespace GameCore::Game::Gossip {

class RockConcertData {
public:
    PlayerTypes eBandPlayer;
    std::uint32_t cityID;
    std::string szBandName;
    RockBandResultTypes eResult;

    // Linux XP2 RVA 0x29cbff0
    RockConcertData() {}
    // Linux XP2 RVA 0x29cc0a0
    ~RockConcertData() = default;

    // Linux XP2 RVA 0x29b66f0 0x29b6750
    static void Serialize(auto& stream, auto& data) {
        stream.Version();
        stream(data.eBandPlayer);
        stream(data.cityID);
        stream(data.szBandName);
        stream(data.eResult, stream.rules.rockResults);
    }
};

} // namespace GameCore::Game::Gossip
