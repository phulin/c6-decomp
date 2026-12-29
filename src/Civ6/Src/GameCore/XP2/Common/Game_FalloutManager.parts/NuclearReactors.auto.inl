#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
namespace GameCore::Game::Fallout {
inline NuclearReactors::NuclearReactors()
    : iPlotIndex(-1), eBuildingOwner(PlayerTypes::NO_PLAYER), iBuildingAge(0), iLastAccidentTurn(-1) {}
}
