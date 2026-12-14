#include "xp2/GameCore/Game/Climate/SeaLevelModel.hpp"

namespace xp2::GameCore::Game::Climate {

// XP2 pending 0x2730cd0
SeaLevelModel::SeaLevelModel() {
    /* XP2 assembly
    0x2730cd0: mov    rax,QWORD PTR [rsi]
    0x2730cd3: mov    QWORD PTR [rdi],rax
    0x2730cd6: ret
    */
    xp2::unimplemented(0x2730cd0);
}

// XP2 pending 0x2730de0
SeaLevelModel::~SeaLevelModel() {
    /* XP2 assembly
    0x2730de0: ret
    */
    xp2::unimplemented(0x2730de0);
}

} // namespace xp2::GameCore::Game::Climate
