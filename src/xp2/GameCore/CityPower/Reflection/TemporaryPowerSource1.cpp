#include "xp2/GameCore/CityPower/Reflection/TemporaryPowerSource1.hpp"

namespace xp2::GameCore::CityPower::Reflection {

// XP2 pending 0x271d470
TemporaryPowerSource1::TemporaryPowerSource1() {
    /* XP2 assembly
    0x271d470: push   rbx
    0x271d471: mov    rbx,rdi
    0x271d474: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x271d479: add    rbx,0x8
    0x271d47d: mov    rdi,rbx
    0x271d480: pop    rbx
    0x271d481: jmp    1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    */
    xp2::unimplemented(0x271d470);
}

// XP2 pending 0x271de90
GameCore::CityPower::Reflection::TemporaryPowerSource1 & TemporaryPowerSource1::operator=(const GameCore::CityPower::Reflection::TemporaryPowerSource1 &) {
    /* XP2 assembly
    0x271de90: push   r14
    0x271de92: push   rbx
    0x271de93: push   rax
    0x271de94: mov    rbx,rsi
    0x271de97: mov    r14,rdi
    0x271de9a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271de9f: mov    eax,DWORD PTR [rbx+0x4]
    0x271dea2: mov    DWORD PTR [r14+0x4],eax
    0x271dea6: lea    rdi,[r14+0x8]
    0x271deaa: add    rbx,0x8
    0x271deae: mov    rsi,rbx
    0x271deb1: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x271deb6: mov    rax,r14
    0x271deb9: add    rsp,0x8
    0x271debd: pop    rbx
    0x271debe: pop    r14
    0x271dec0: ret
    */
    xp2::unimplemented(0x271de90);
}

// XP2 pending 0x271dfc0
TemporaryPowerSource1::TemporaryPowerSource1(const GameCore::CityPower::Reflection::TemporaryPowerSource1 &) {
    /* XP2 assembly
    0x271dfc0: push   r14
    0x271dfc2: push   rbx
    0x271dfc3: push   rax
    0x271dfc4: mov    r14,rsi
    0x271dfc7: mov    rbx,rdi
    0x271dfca: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x271dfcf: mov    eax,DWORD PTR [r14+0x4]
    0x271dfd3: mov    DWORD PTR [rbx+0x4],eax
    0x271dfd6: add    rbx,0x8
    0x271dfda: add    r14,0x8
    0x271dfde: mov    rdi,rbx
    0x271dfe1: mov    rsi,r14
    0x271dfe4: add    rsp,0x8
    0x271dfe8: pop    rbx
    0x271dfe9: pop    r14
    0x271dfeb: jmp    1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    */
    xp2::unimplemented(0x271dfc0);
}

// XP2 pending 0x271f030
TemporaryPowerSource1::TemporaryPowerSource1(GameCore::CityPower::Reflection::TemporaryPowerSource1 &&) {
    /* XP2 assembly
    0x271f030: push   r14
    0x271f032: push   rbx
    0x271f033: push   rax
    0x271f034: mov    r14,rsi
    0x271f037: mov    rbx,rdi
    0x271f03a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x271f03f: mov    eax,DWORD PTR [r14+0x4]
    0x271f043: mov    DWORD PTR [rbx+0x4],eax
    0x271f046: add    rbx,0x8
    0x271f04a: add    r14,0x8
    0x271f04e: mov    rdi,rbx
    0x271f051: mov    rsi,r14
    0x271f054: add    rsp,0x8
    0x271f058: pop    rbx
    0x271f059: pop    r14
    0x271f05b: jmp    1edb740 <GameCore::Player::CityID::CityID(GameCore::Player::CityID&&)@plt>
    */
    xp2::unimplemented(0x271f030);
}

// XP2 pending 0x271f160
GameCore::CityPower::Reflection::TemporaryPowerSource1 & TemporaryPowerSource1::operator=(GameCore::CityPower::Reflection::TemporaryPowerSource1 &&) {
    /* XP2 assembly
    0x271f160: push   r14
    0x271f162: push   rbx
    0x271f163: push   rax
    0x271f164: mov    rbx,rsi
    0x271f167: mov    r14,rdi
    0x271f16a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271f16f: mov    eax,DWORD PTR [rbx+0x4]
    0x271f172: mov    DWORD PTR [r14+0x4],eax
    0x271f176: lea    rdi,[r14+0x8]
    0x271f17a: add    rbx,0x8
    0x271f17e: mov    rsi,rbx
    0x271f181: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x271f186: mov    rax,r14
    0x271f189: add    rsp,0x8
    0x271f18d: pop    rbx
    0x271f18e: pop    r14
    0x271f190: ret
    */
    xp2::unimplemented(0x271f160);
}

} // namespace xp2::GameCore::CityPower::Reflection
