#include "xp2/GameCore/Game/PossibleEvent.hpp"

namespace xp2::GameCore::Game {

// XP2 pending 0x2974690
PossibleEvent::PossibleEvent() {
    /* XP2 assembly
    0x2974690: pcmpeqd xmm0,xmm0
    0x2974694: movdqu XMMWORD PTR [rdi],xmm0
    0x2974698: mov    QWORD PTR [rdi+0x10],0xffffffffffffffff
    0x29746a0: ret
    */
    xp2::unimplemented(0x2974690);
}

} // namespace xp2::GameCore::Game
