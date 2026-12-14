#include "xp2/GameCore/City/WonderIdentityPressure.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x2879e70
WonderIdentityPressure::WonderIdentityPressure() {
    /* XP2 assembly
    0x2879e70: push   rbx
    0x2879e71: mov    rbx,rdi
    0x2879e74: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2879e79: add    rbx,0xc
    0x2879e7d: mov    rdi,rbx
    0x2879e80: pop    rbx
    0x2879e81: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x2879e70);
}

// XP2 pending 0x2879ec0
WonderIdentityPressure::WonderIdentityPressure(const GameCore::City::WonderIdentityPressure &) {
    /* XP2 assembly
    0x2879ec0: push   r14
    0x2879ec2: push   rbx
    0x2879ec3: push   rax
    0x2879ec4: mov    r14,rsi
    0x2879ec7: mov    rbx,rdi
    0x2879eca: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2879ecf: mov    eax,DWORD PTR [r14+0x8]
    0x2879ed3: mov    DWORD PTR [rbx+0x8],eax
    0x2879ed6: add    rbx,0xc
    0x2879eda: add    r14,0xc
    0x2879ede: mov    rdi,rbx
    0x2879ee1: mov    rsi,r14
    0x2879ee4: add    rsp,0x8
    0x2879ee8: pop    rbx
    0x2879ee9: pop    r14
    0x2879eeb: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x2879ec0);
}

// XP2 pending 0x287a000
WonderIdentityPressure::WonderIdentityPressure(GameCore::City::WonderIdentityPressure &&) {
    /* XP2 assembly
    0x287a000: push   r14
    0x287a002: push   rbx
    0x287a003: push   rax
    0x287a004: mov    r14,rsi
    0x287a007: mov    rbx,rdi
    0x287a00a: call   1edb740 <GameCore::Player::CityID::CityID(GameCore::Player::CityID&&)@plt>
    0x287a00f: mov    eax,DWORD PTR [r14+0x8]
    0x287a013: mov    DWORD PTR [rbx+0x8],eax
    0x287a016: add    rbx,0xc
    0x287a01a: add    r14,0xc
    0x287a01e: mov    rdi,rbx
    0x287a021: mov    rsi,r14
    0x287a024: add    rsp,0x8
    0x287a028: pop    rbx
    0x287a029: pop    r14
    0x287a02b: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x287a000);
}

// XP2 pending 0x287a040
GameCore::City::WonderIdentityPressure & WonderIdentityPressure::operator=(const GameCore::City::WonderIdentityPressure &) {
    /* XP2 assembly
    0x287a040: push   r14
    0x287a042: push   rbx
    0x287a043: push   rax
    0x287a044: mov    rbx,rsi
    0x287a047: mov    r14,rdi
    0x287a04a: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x287a04f: mov    eax,DWORD PTR [rbx+0x8]
    0x287a052: mov    DWORD PTR [r14+0x8],eax
    0x287a056: lea    rdi,[r14+0xc]
    0x287a05a: add    rbx,0xc
    0x287a05e: mov    rsi,rbx
    0x287a061: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x287a066: mov    rax,r14
    0x287a069: add    rsp,0x8
    0x287a06d: pop    rbx
    0x287a06e: pop    r14
    0x287a070: ret
    */
    xp2::unimplemented(0x287a040);
}

// XP2 pending 0x287a1d0
GameCore::City::WonderIdentityPressure & WonderIdentityPressure::operator=(GameCore::City::WonderIdentityPressure &&) {
    /* XP2 assembly
    0x287a1d0: push   r14
    0x287a1d2: push   rbx
    0x287a1d3: push   rax
    0x287a1d4: mov    rbx,rsi
    0x287a1d7: mov    r14,rdi
    0x287a1da: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x287a1df: mov    eax,DWORD PTR [rbx+0x8]
    0x287a1e2: mov    DWORD PTR [r14+0x8],eax
    0x287a1e6: lea    rdi,[r14+0xc]
    0x287a1ea: add    rbx,0xc
    0x287a1ee: mov    rsi,rbx
    0x287a1f1: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x287a1f6: mov    rax,r14
    0x287a1f9: add    rsp,0x8
    0x287a1fd: pop    rbx
    0x287a1fe: pop    r14
    0x287a200: ret
    */
    xp2::unimplemented(0x287a1d0);
}

} // namespace xp2::GameCore::City
