#include "xp2/GameCore/Player/Reflection/Constants1.hpp"

namespace xp2::GameCore::Player::Reflection {

// XP2 pending 0x27e33d0
Constants1::Constants1() {
    /* XP2 assembly
    0x27e33d0: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x27e33d7: mov    DWORD PTR [rdi+0x8],0xffffffff
    0x27e33de: ret
    */
    xp2::unimplemented(0x27e33d0);
}

} // namespace xp2::GameCore::Player::Reflection
