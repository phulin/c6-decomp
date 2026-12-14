#include "xp2/GameCore/CityCulturalIdentity/Reflection/PlayerIdentityPresence.hpp"

namespace xp2::GameCore::CityCulturalIdentity::Reflection {

// XP2 pending 0x2712fa0
PlayerIdentityPresence::PlayerIdentityPresence() {
    /* XP2 assembly
    0x2712fa0: push   rbx
    0x2712fa1: mov    rbx,rdi
    0x2712fa4: lea    rdi,[rbx+0x4]
    0x2712fa8: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2712fad: add    rbx,0x8
    0x2712fb1: mov    rdi,rbx
    0x2712fb4: pop    rbx
    0x2712fb5: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x2712fa0);
}

// XP2 pending 0x2713b10
GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence & PlayerIdentityPresence::operator=(const GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence &) {
    /* XP2 assembly
    0x2713b10: push   r14
    0x2713b12: push   rbx
    0x2713b13: push   rax
    0x2713b14: mov    rbx,rsi
    0x2713b17: mov    r14,rdi
    0x2713b1a: mov    eax,DWORD PTR [rbx]
    0x2713b1c: mov    DWORD PTR [r14],eax
    0x2713b1f: lea    rdi,[r14+0x4]
    0x2713b23: lea    rsi,[rbx+0x4]
    0x2713b27: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2713b2c: lea    rdi,[r14+0x8]
    0x2713b30: add    rbx,0x8
    0x2713b34: mov    rsi,rbx
    0x2713b37: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2713b3c: mov    rax,r14
    0x2713b3f: add    rsp,0x8
    0x2713b43: pop    rbx
    0x2713b44: pop    r14
    0x2713b46: ret
    */
    xp2::unimplemented(0x2713b10);
}

// XP2 pending 0x2713c40
PlayerIdentityPresence::PlayerIdentityPresence(const GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence &) {
    /* XP2 assembly
    0x2713c40: push   r14
    0x2713c42: push   rbx
    0x2713c43: push   rax
    0x2713c44: mov    r14,rsi
    0x2713c47: mov    rbx,rdi
    0x2713c4a: mov    eax,DWORD PTR [r14]
    0x2713c4d: mov    DWORD PTR [rbx],eax
    0x2713c4f: lea    rdi,[rbx+0x4]
    0x2713c53: lea    rsi,[r14+0x4]
    0x2713c57: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2713c5c: add    rbx,0x8
    0x2713c60: add    r14,0x8
    0x2713c64: mov    rdi,rbx
    0x2713c67: mov    rsi,r14
    0x2713c6a: add    rsp,0x8
    0x2713c6e: pop    rbx
    0x2713c6f: pop    r14
    0x2713c71: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x2713c40);
}

// XP2 pending 0x27146d0
PlayerIdentityPresence::PlayerIdentityPresence(GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence &&) {
    /* XP2 assembly
    0x27146d0: push   r14
    0x27146d2: push   rbx
    0x27146d3: push   rax
    0x27146d4: mov    r14,rsi
    0x27146d7: mov    rbx,rdi
    0x27146da: mov    eax,DWORD PTR [r14]
    0x27146dd: mov    DWORD PTR [rbx],eax
    0x27146df: lea    rdi,[rbx+0x4]
    0x27146e3: lea    rsi,[r14+0x4]
    0x27146e7: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x27146ec: add    rbx,0x8
    0x27146f0: add    r14,0x8
    0x27146f4: mov    rdi,rbx
    0x27146f7: mov    rsi,r14
    0x27146fa: add    rsp,0x8
    0x27146fe: pop    rbx
    0x27146ff: pop    r14
    0x2714701: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x27146d0);
}

// XP2 pending 0x2714810
GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence & PlayerIdentityPresence::operator=(GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence &&) {
    /* XP2 assembly
    0x2714810: push   r14
    0x2714812: push   rbx
    0x2714813: push   rax
    0x2714814: mov    rbx,rsi
    0x2714817: mov    r14,rdi
    0x271481a: mov    eax,DWORD PTR [rbx]
    0x271481c: mov    DWORD PTR [r14],eax
    0x271481f: lea    rdi,[r14+0x4]
    0x2714823: lea    rsi,[rbx+0x4]
    0x2714827: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271482c: lea    rdi,[r14+0x8]
    0x2714830: add    rbx,0x8
    0x2714834: mov    rsi,rbx
    0x2714837: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271483c: mov    rax,r14
    0x271483f: add    rsp,0x8
    0x2714843: pop    rbx
    0x2714844: pop    r14
    0x2714846: ret
    */
    xp2::unimplemented(0x2714810);
}

} // namespace xp2::GameCore::CityCulturalIdentity::Reflection
