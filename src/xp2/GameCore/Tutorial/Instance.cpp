#include "xp2/GameCore/Tutorial/Instance.hpp"

namespace xp2::GameCore::Tutorial {

// XP2 pending 0x2c11e00
Instance::Instance(GameCore::Context::Instance * m_pkParent) {
    /* XP2 assembly
    0x2c11e00: mov    BYTE PTR [rdi],0x0
    0x2c11e03: ret
    */
    xp2::unimplemented(0x2c11e00);
}

// XP2 pending 0x2c11e10
Instance::~Instance() {
    /* XP2 assembly
    0x2c11e10: ret
    */
    xp2::unimplemented(0x2c11e10);
}

// XP2 pending 0x2c11e20
GameCore::Tutorial::TutorialResults Instance::OnUnitMoveTo(GameCore::Unit::Instance * pkUnit, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2c11e20: xor    eax,eax
    0x2c11e22: ret
    */
    xp2::unimplemented(0x2c11e20);
}

} // namespace xp2::GameCore::Tutorial
