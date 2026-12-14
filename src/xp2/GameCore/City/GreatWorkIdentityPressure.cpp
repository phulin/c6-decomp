#include "xp2/GameCore/City/GreatWorkIdentityPressure.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x2879980
GreatWorkIdentityPressure::GreatWorkIdentityPressure() {
    /* XP2 assembly
    0x2879980: push   rbx
    0x2879981: mov    rbx,rdi
    0x2879984: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2879989: add    rbx,0xc
    0x287998d: mov    rdi,rbx
    0x2879990: pop    rbx
    0x2879991: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x2879980);
}

// XP2 pending 0x28799d0
GreatWorkIdentityPressure::GreatWorkIdentityPressure(const GameCore::City::GreatWorkIdentityPressure &) {
    /* XP2 assembly
    0x28799d0: push   r14
    0x28799d2: push   rbx
    0x28799d3: push   rax
    0x28799d4: mov    r14,rsi
    0x28799d7: mov    rbx,rdi
    0x28799da: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x28799df: mov    eax,DWORD PTR [r14+0x8]
    0x28799e3: mov    DWORD PTR [rbx+0x8],eax
    0x28799e6: add    rbx,0xc
    0x28799ea: add    r14,0xc
    0x28799ee: mov    rdi,rbx
    0x28799f1: mov    rsi,r14
    0x28799f4: add    rsp,0x8
    0x28799f8: pop    rbx
    0x28799f9: pop    r14
    0x28799fb: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x28799d0);
}

// XP2 pending 0x2879b10
GreatWorkIdentityPressure::GreatWorkIdentityPressure(GameCore::City::GreatWorkIdentityPressure &&) {
    /* XP2 assembly
    0x2879b10: push   r14
    0x2879b12: push   rbx
    0x2879b13: push   rax
    0x2879b14: mov    r14,rsi
    0x2879b17: mov    rbx,rdi
    0x2879b1a: call   1edb740 <GameCore::Player::CityID::CityID(GameCore::Player::CityID&&)@plt>
    0x2879b1f: mov    eax,DWORD PTR [r14+0x8]
    0x2879b23: mov    DWORD PTR [rbx+0x8],eax
    0x2879b26: add    rbx,0xc
    0x2879b2a: add    r14,0xc
    0x2879b2e: mov    rdi,rbx
    0x2879b31: mov    rsi,r14
    0x2879b34: add    rsp,0x8
    0x2879b38: pop    rbx
    0x2879b39: pop    r14
    0x2879b3b: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x2879b10);
}

// XP2 pending 0x2879b50
GameCore::City::GreatWorkIdentityPressure & GreatWorkIdentityPressure::operator=(const GameCore::City::GreatWorkIdentityPressure &) {
    /* XP2 assembly
    0x2879b50: push   r14
    0x2879b52: push   rbx
    0x2879b53: push   rax
    0x2879b54: mov    rbx,rsi
    0x2879b57: mov    r14,rdi
    0x2879b5a: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x2879b5f: mov    eax,DWORD PTR [rbx+0x8]
    0x2879b62: mov    DWORD PTR [r14+0x8],eax
    0x2879b66: lea    rdi,[r14+0xc]
    0x2879b6a: add    rbx,0xc
    0x2879b6e: mov    rsi,rbx
    0x2879b71: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2879b76: mov    rax,r14
    0x2879b79: add    rsp,0x8
    0x2879b7d: pop    rbx
    0x2879b7e: pop    r14
    0x2879b80: ret
    */
    xp2::unimplemented(0x2879b50);
}

// XP2 pending 0x2879cd0
GameCore::City::GreatWorkIdentityPressure & GreatWorkIdentityPressure::operator=(GameCore::City::GreatWorkIdentityPressure &&) {
    /* XP2 assembly
    0x2879cd0: push   r14
    0x2879cd2: push   rbx
    0x2879cd3: push   rax
    0x2879cd4: mov    rbx,rsi
    0x2879cd7: mov    r14,rdi
    0x2879cda: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x2879cdf: mov    eax,DWORD PTR [rbx+0x8]
    0x2879ce2: mov    DWORD PTR [r14+0x8],eax
    0x2879ce6: lea    rdi,[r14+0xc]
    0x2879cea: add    rbx,0xc
    0x2879cee: mov    rsi,rbx
    0x2879cf1: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2879cf6: mov    rax,r14
    0x2879cf9: add    rsp,0x8
    0x2879cfd: pop    rbx
    0x2879cfe: pop    r14
    0x2879d00: ret
    */
    xp2::unimplemented(0x2879cd0);
}

} // namespace xp2::GameCore::City
