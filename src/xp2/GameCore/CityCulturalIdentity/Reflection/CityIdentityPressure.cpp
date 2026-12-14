#include "xp2/GameCore/CityCulturalIdentity/Reflection/CityIdentityPressure.hpp"

namespace xp2::GameCore::CityCulturalIdentity::Reflection {

// XP2 pending 0x2713060
CityIdentityPressure::CityIdentityPressure() {
    /* XP2 assembly
    0x2713060: push   rbx
    0x2713061: mov    rbx,rdi
    0x2713064: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2713069: lea    rdi,[rbx+0x8]
    0x271306d: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2713072: lea    rdi,[rbx+0xc]
    0x2713076: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x271307b: lea    rdi,[rbx+0x10]
    0x271307f: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2713084: lea    rdi,[rbx+0x14]
    0x2713088: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x271308d: add    rbx,0x18
    0x2713091: mov    rdi,rbx
    0x2713094: pop    rbx
    0x2713095: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x2713060);
}

// XP2 pending 0x2713e10
GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure & CityIdentityPressure::operator=(const GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure &) {
    /* XP2 assembly
    0x2713e10: push   r14
    0x2713e12: push   rbx
    0x2713e13: push   rax
    0x2713e14: mov    rbx,rsi
    0x2713e17: mov    r14,rdi
    0x2713e1a: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x2713e1f: lea    rdi,[r14+0x8]
    0x2713e23: lea    rsi,[rbx+0x8]
    0x2713e27: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2713e2c: lea    rdi,[r14+0xc]
    0x2713e30: lea    rsi,[rbx+0xc]
    0x2713e34: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2713e39: lea    rdi,[r14+0x10]
    0x2713e3d: lea    rsi,[rbx+0x10]
    0x2713e41: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2713e46: lea    rdi,[r14+0x14]
    0x2713e4a: lea    rsi,[rbx+0x14]
    0x2713e4e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2713e53: lea    rdi,[r14+0x18]
    0x2713e57: add    rbx,0x18
    0x2713e5b: mov    rsi,rbx
    0x2713e5e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2713e63: mov    rax,r14
    0x2713e66: add    rsp,0x8
    0x2713e6a: pop    rbx
    0x2713e6b: pop    r14
    0x2713e6d: ret
    */
    xp2::unimplemented(0x2713e10);
}

// XP2 pending 0x2713f60
CityIdentityPressure::CityIdentityPressure(const GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure &) {
    /* XP2 assembly
    0x2713f60: push   r14
    0x2713f62: push   rbx
    0x2713f63: push   rax
    0x2713f64: mov    r14,rsi
    0x2713f67: mov    rbx,rdi
    0x2713f6a: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2713f6f: lea    rdi,[rbx+0x8]
    0x2713f73: lea    rsi,[r14+0x8]
    0x2713f77: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2713f7c: lea    rdi,[rbx+0xc]
    0x2713f80: lea    rsi,[r14+0xc]
    0x2713f84: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2713f89: lea    rdi,[rbx+0x10]
    0x2713f8d: lea    rsi,[r14+0x10]
    0x2713f91: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2713f96: lea    rdi,[rbx+0x14]
    0x2713f9a: lea    rsi,[r14+0x14]
    0x2713f9e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2713fa3: add    rbx,0x18
    0x2713fa7: add    r14,0x18
    0x2713fab: mov    rdi,rbx
    0x2713fae: mov    rsi,r14
    0x2713fb1: add    rsp,0x8
    0x2713fb5: pop    rbx
    0x2713fb6: pop    r14
    0x2713fb8: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x2713f60);
}

// XP2 pending 0x2714a60
CityIdentityPressure::CityIdentityPressure(GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure &&) {
    /* XP2 assembly
    0x2714a60: push   r14
    0x2714a62: push   rbx
    0x2714a63: push   rax
    0x2714a64: mov    r14,rsi
    0x2714a67: mov    rbx,rdi
    0x2714a6a: call   1edb740 <GameCore::Player::CityID::CityID(GameCore::Player::CityID&&)@plt>
    0x2714a6f: lea    rdi,[rbx+0x8]
    0x2714a73: lea    rsi,[r14+0x8]
    0x2714a77: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2714a7c: lea    rdi,[rbx+0xc]
    0x2714a80: lea    rsi,[r14+0xc]
    0x2714a84: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2714a89: lea    rdi,[rbx+0x10]
    0x2714a8d: lea    rsi,[r14+0x10]
    0x2714a91: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2714a96: lea    rdi,[rbx+0x14]
    0x2714a9a: lea    rsi,[r14+0x14]
    0x2714a9e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2714aa3: add    rbx,0x18
    0x2714aa7: add    r14,0x18
    0x2714aab: mov    rdi,rbx
    0x2714aae: mov    rsi,r14
    0x2714ab1: add    rsp,0x8
    0x2714ab5: pop    rbx
    0x2714ab6: pop    r14
    0x2714ab8: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x2714a60);
}

// XP2 pending 0x2714bc0
GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure & CityIdentityPressure::operator=(GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure &&) {
    /* XP2 assembly
    0x2714bc0: push   r14
    0x2714bc2: push   rbx
    0x2714bc3: push   rax
    0x2714bc4: mov    rbx,rsi
    0x2714bc7: mov    r14,rdi
    0x2714bca: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x2714bcf: lea    rdi,[r14+0x8]
    0x2714bd3: lea    rsi,[rbx+0x8]
    0x2714bd7: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2714bdc: lea    rdi,[r14+0xc]
    0x2714be0: lea    rsi,[rbx+0xc]
    0x2714be4: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2714be9: lea    rdi,[r14+0x10]
    0x2714bed: lea    rsi,[rbx+0x10]
    0x2714bf1: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2714bf6: lea    rdi,[r14+0x14]
    0x2714bfa: lea    rsi,[rbx+0x14]
    0x2714bfe: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2714c03: lea    rdi,[r14+0x18]
    0x2714c07: add    rbx,0x18
    0x2714c0b: mov    rsi,rbx
    0x2714c0e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2714c13: mov    rax,r14
    0x2714c16: add    rsp,0x8
    0x2714c1a: pop    rbx
    0x2714c1b: pop    r14
    0x2714c1d: ret
    */
    xp2::unimplemented(0x2714bc0);
}

} // namespace xp2::GameCore::CityCulturalIdentity::Reflection
