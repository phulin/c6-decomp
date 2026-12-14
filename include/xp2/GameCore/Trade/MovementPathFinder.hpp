#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Pathfinder/Instance.hpp"

namespace xp2::GameCore::Trade {

class MovementPathFinder : public GameCore::Pathfinder::Instance {
public:
    // XP2 declaration 0x26aebd0
    // XP2 declaration 0x26aebe0
    virtual ~MovementPathFinder();
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x3d0
    unsigned int m_uiModifiers;  // 0x3d4
};

} // namespace xp2::GameCore::Trade
