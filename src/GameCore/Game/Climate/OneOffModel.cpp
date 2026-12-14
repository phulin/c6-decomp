#include "GameCore/Game/Climate/OneOffModel.hpp"
#include "GameCore/OneOffID.hpp"

namespace GameCore::Game::Climate {

// XP2 pending 0x2730d20
OneOffModel::OneOffModel() {
    /* XP2 assembly
    0x2730d20: mov    rax,QWORD PTR [rsi]
    0x2730d23: mov    QWORD PTR [rdi],rax
    0x2730d26: ret
    */
    xp2::unimplemented(0x2730d20);
}

// XP2 pending 0x2730d90
OneOffModel::~OneOffModel() {
    /* XP2 assembly
    0x2730d90: ret
    */
    xp2::unimplemented(0x2730d90);
}

} // namespace GameCore::Game::Climate
