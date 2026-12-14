#include "xp2/GameCore/Unit/InitializationParameters.hpp"

namespace xp2::GameCore::Unit {

// XP2 pending 0x21c0fb0
InitializationParameters::InitializationParameters() {
    /* XP2 assembly
    0x21c0fb0: push   rbx
    0x21c0fb1: mov    rbx,rdi
    0x21c0fb4: lea    rdi,[rbx+0x10]
    0x21c0fb8: pcmpeqd xmm0,xmm0
    0x21c0fbc: movdqu XMMWORD PTR [rbx],xmm0
    0x21c0fc0: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x21c0fc5: mov    WORD PTR [rbx+0x18],0x0
    0x21c0fcb: pop    rbx
    0x21c0fcc: ret
    */
    xp2::unimplemented(0x21c0fb0);
}

} // namespace xp2::GameCore::Unit
