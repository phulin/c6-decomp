#include "xp2/GameCore/City/CityIdentityPressure.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x287ec60
CityIdentityPressure::CityIdentityPressure() {
    /* XP2 assembly
    0x287ec60: push   rbx
    0x287ec61: mov    rbx,rdi
    0x287ec64: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x287ec69: lea    rdi,[rbx+0x8]
    0x287ec6d: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x287ec72: lea    rdi,[rbx+0xc]
    0x287ec76: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x287ec7b: lea    rdi,[rbx+0x10]
    0x287ec7f: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x287ec84: add    rbx,0x14
    0x287ec88: mov    rdi,rbx
    0x287ec8b: pop    rbx
    0x287ec8c: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x287ec60);
}

// XP2 pending 0x287eec0
GameCore::City::CityIdentityPressure & CityIdentityPressure::operator=(const GameCore::City::CityIdentityPressure &) {
    /* XP2 assembly
    0x287eec0: push   r14
    0x287eec2: push   rbx
    0x287eec3: push   rax
    0x287eec4: mov    rbx,rsi
    0x287eec7: mov    r14,rdi
    0x287eeca: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x287eecf: lea    rdi,[r14+0x8]
    0x287eed3: lea    rsi,[rbx+0x8]
    0x287eed7: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x287eedc: lea    rdi,[r14+0xc]
    0x287eee0: lea    rsi,[rbx+0xc]
    0x287eee4: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x287eee9: lea    rdi,[r14+0x10]
    0x287eeed: lea    rsi,[rbx+0x10]
    0x287eef1: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x287eef6: lea    rdi,[r14+0x14]
    0x287eefa: add    rbx,0x14
    0x287eefe: mov    rsi,rbx
    0x287ef01: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x287ef06: mov    rax,r14
    0x287ef09: add    rsp,0x8
    0x287ef0d: pop    rbx
    0x287ef0e: pop    r14
    0x287ef10: ret
    */
    xp2::unimplemented(0x287eec0);
}

// XP2 pending 0x287f070
GameCore::City::CityIdentityPressure & CityIdentityPressure::operator=(GameCore::City::CityIdentityPressure &&) {
    /* XP2 assembly
    0x287f070: push   r14
    0x287f072: push   rbx
    0x287f073: push   rax
    0x287f074: mov    rbx,rsi
    0x287f077: mov    r14,rdi
    0x287f07a: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x287f07f: lea    rdi,[r14+0x8]
    0x287f083: lea    rsi,[rbx+0x8]
    0x287f087: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x287f08c: lea    rdi,[r14+0xc]
    0x287f090: lea    rsi,[rbx+0xc]
    0x287f094: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x287f099: lea    rdi,[r14+0x10]
    0x287f09d: lea    rsi,[rbx+0x10]
    0x287f0a1: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x287f0a6: lea    rdi,[r14+0x14]
    0x287f0aa: add    rbx,0x14
    0x287f0ae: mov    rsi,rbx
    0x287f0b1: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x287f0b6: mov    rax,r14
    0x287f0b9: add    rsp,0x8
    0x287f0bd: pop    rbx
    0x287f0be: pop    r14
    0x287f0c0: ret
    */
    xp2::unimplemented(0x287f070);
}

} // namespace xp2::GameCore::City
