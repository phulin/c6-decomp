#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map::Improvement {

class Builder {
public:
    // XP2 declaration 0x2a39530
    void SetImprovementPillaged(int iX, int iY, bool bPillaged, GameCore::PlayerTypes ePillagingPlayer);
    // XP2 declaration 0x2a3d000
    int GetNumImprovements(GameCore::ImprovementTypes eImprovement, GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource) const;
    // XP2 declaration 0x2a3d100
    bool RestoreVisualState();
};

} // namespace xp2::GameCore::Map::Improvement
