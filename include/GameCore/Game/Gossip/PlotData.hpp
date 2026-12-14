#pragma once

#include "GameCore/Map/IInstance.hpp"

namespace GameCore::Game::Gossip {

class PlotData {
public:
    Simulation::PlotCoord kCoord;

    // Linux XP2 RVA 0x29c8980
    PlotData() : kCoord(Simulation::PlotCoord::Default()) {}

    // Linux XP2 RVA 0x29b6550 0x29b6580
    static void Serialize(auto& stream, auto& data) {
        stream.Version();
        stream(data.kCoord);
    }
};

} // namespace GameCore::Game::Gossip
