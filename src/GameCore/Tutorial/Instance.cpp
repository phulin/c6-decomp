#include "GameCore/Tutorial/Instance.hpp"

namespace GameCore::Tutorial {

// Linux XP2 RVA 0x2c11e00
Instance::Instance(GameCore::Context::Instance * m_pkParent) {
    m_bIsCombatWarned = false;
}

// Linux XP2 RVA 0x2c11e10
Instance::~Instance() = default;

// XP2 pending 0x2c11e20
GameCore::Tutorial::TutorialResults Instance::OnUnitMoveTo(GameCore::Unit::Instance * pkUnit, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2c11e20: xor    eax,eax
    0x2c11e22: ret
    */
    xp2::unimplemented(0x2c11e20);
}

} // namespace GameCore::Tutorial
