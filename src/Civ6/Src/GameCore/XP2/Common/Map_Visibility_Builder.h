#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Map::Player::Visibility {

class Builder {
public:
    // XP2 declaration 0x2a4fdb0
    static void SetRevealed(GameCore::PlayerTypes ePlayer, int iPlot, bool bRevealed);
    // XP2 declaration 0x2a4fe30
    static int ChangeVisibilityCount(GameCore::PlayerTypes ePlayer, int iPlot, int iDelta);
};

} // namespace GameCore::Map::Player::Visibility
