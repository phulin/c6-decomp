#include "xp2/GameCore/Game/Climate/NotificationData.hpp"

namespace xp2::GameCore::Game::Climate {

// XP2 pending 0x2974d30
NotificationData::NotificationData() {
    /* XP2 assembly
    0x2974d30: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x2974d37: xorps  xmm0,xmm0
    0x2974d3a: movups XMMWORD PTR [rdi+0x8],xmm0
    0x2974d3e: ret
    */
    xp2::unimplemented(0x2974d30);
}

} // namespace xp2::GameCore::Game::Climate
