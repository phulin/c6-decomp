#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Tutorial {

class Instance {
public:
    // XP2 declaration 0x2c11e00
    Instance(GameCore::Context::Instance * m_pkParent);
    // XP2 declaration 0x2c11e10
    ~Instance();
    // XP2 declaration 0x2c11e20
    GameCore::Tutorial::TutorialResults OnUnitMoveTo(GameCore::Unit::Instance * pkUnit, const GameCore::PlotCoord & kLocation);
private:
    bool m_bIsCombatWarned;  // 0x0
};

} // namespace xp2::GameCore::Tutorial
