#pragma once

#include "Libraries.hpp"

#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Game::Fallout {

struct NuclearReactors {
    int iPlotIndex;
    GameCore::PlayerTypes eBuildingOwner;
    int iBuildingAge;
    int iLastAccidentTurn;
    // XP2 declaration 0x29aaae0
    NuclearReactors();
};

} // namespace GameCore::Game::Fallout
