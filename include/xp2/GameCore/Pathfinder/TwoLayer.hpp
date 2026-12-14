#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Pathfinder/Instance.hpp"

namespace xp2::GameCore::Pathfinder {

class TwoLayer : public GameCore::Pathfinder::Instance {
public:
    // XP2 declaration 0x2a53e80
    // XP2 declaration 0x2a53ec0
    virtual ~TwoLayer();
private:
    GameCore::Pathfinder::WorkingNode ** m_ppaaPartialMoveNodes;  // 0x3d0
};

} // namespace xp2::GameCore::Pathfinder
