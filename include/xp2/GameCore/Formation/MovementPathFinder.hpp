#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Pathfinder/TwoLayer.hpp"

namespace xp2::GameCore::Formation {

class MovementPathFinder : public GameCore::Pathfinder::TwoLayer {
public:
    // XP2 declaration 0x294b940
    // XP2 declaration 0x294b950
    virtual ~MovementPathFinder();
private:
    const GameCore::Formation::Instance * m_pkPathFormation;  // 0x3d8
    unsigned int m_uiModifiers;  // 0x3e0
    int m_searchTurns;  // 0x3e4
    int m_searchMovesRemaining;  // 0x3e8
    unsigned int m_searchOffset;  // 0x3ec
};

} // namespace xp2::GameCore::Formation
