#include "xp2/GameCore/CityPower/Reflection/GeneratedPowerSource1.hpp"

namespace xp2::GameCore::CityPower::Reflection {

// XP2 pending 0x271d290
GeneratedPowerSource1::GeneratedPowerSource1(const GameCore::CityPower::Reflection::GeneratedPowerSource1 &) {
    /* XP2 assembly
    0x271d290: push   r14
    0x271d292: push   rbx
    0x271d293: push   rax
    0x271d294: mov    r14,rsi
    0x271d297: mov    rbx,rdi
    0x271d29a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x271d29f: mov    eax,DWORD PTR [r14+0x4]
    0x271d2a3: mov    DWORD PTR [rbx+0x4],eax
    0x271d2a6: lea    rdi,[rbx+0x8]
    0x271d2aa: lea    rsi,[r14+0x8]
    0x271d2ae: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x271d2b3: lea    rdi,[rbx+0x10]
    0x271d2b7: lea    rsi,[r14+0x10]
    0x271d2bb: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x271d2c0: add    rbx,0x18
    0x271d2c4: add    r14,0x18
    0x271d2c8: mov    rdi,rbx
    0x271d2cb: mov    rsi,r14
    0x271d2ce: add    rsp,0x8
    0x271d2d2: pop    rbx
    0x271d2d3: pop    r14
    0x271d2d5: jmp    1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    */
    xp2::unimplemented(0x271d290);
}

// XP2 pending 0x271d5a0
GeneratedPowerSource1::GeneratedPowerSource1() {
    /* XP2 assembly
    0x271d5a0: push   rbx
    0x271d5a1: mov    rbx,rdi
    0x271d5a4: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x271d5a9: lea    rdi,[rbx+0x8]
    0x271d5ad: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x271d5b2: lea    rdi,[rbx+0x10]
    0x271d5b6: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x271d5bb: add    rbx,0x18
    0x271d5bf: mov    rdi,rbx
    0x271d5c2: pop    rbx
    0x271d5c3: jmp    1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    */
    xp2::unimplemented(0x271d5a0);
}

// XP2 pending 0x271e470
GameCore::CityPower::Reflection::GeneratedPowerSource1 & GeneratedPowerSource1::operator=(const GameCore::CityPower::Reflection::GeneratedPowerSource1 &) {
    /* XP2 assembly
    0x271e470: push   r14
    0x271e472: push   rbx
    0x271e473: push   rax
    0x271e474: mov    r14,rsi
    0x271e477: mov    rbx,rdi
    0x271e47a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271e47f: mov    eax,DWORD PTR [r14+0x4]
    0x271e483: mov    DWORD PTR [rbx+0x4],eax
    0x271e486: lea    rdi,[rbx+0x8]
    0x271e48a: lea    rsi,[r14+0x8]
    0x271e48e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271e493: lea    rdi,[rbx+0x10]
    0x271e497: lea    rsi,[r14+0x10]
    0x271e49b: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x271e4a0: mov    rax,QWORD PTR [r14+0x18]
    0x271e4a4: mov    QWORD PTR [rbx+0x18],rax
    0x271e4a8: mov    rax,rbx
    0x271e4ab: add    rsp,0x8
    0x271e4af: pop    rbx
    0x271e4b0: pop    r14
    0x271e4b2: ret
    */
    xp2::unimplemented(0x271e470);
}

// XP2 pending 0x271eaf0
GeneratedPowerSource1::GeneratedPowerSource1(GameCore::CityPower::Reflection::GeneratedPowerSource1 &&) {
    /* XP2 assembly
    0x271eaf0: push   r14
    0x271eaf2: push   rbx
    0x271eaf3: push   rax
    0x271eaf4: mov    r14,rsi
    0x271eaf7: mov    rbx,rdi
    0x271eafa: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x271eaff: mov    eax,DWORD PTR [r14+0x4]
    0x271eb03: mov    DWORD PTR [rbx+0x4],eax
    0x271eb06: lea    rdi,[rbx+0x8]
    0x271eb0a: lea    rsi,[r14+0x8]
    0x271eb0e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x271eb13: lea    rdi,[rbx+0x10]
    0x271eb17: lea    rsi,[r14+0x10]
    0x271eb1b: call   1edb740 <GameCore::Player::CityID::CityID(GameCore::Player::CityID&&)@plt>
    0x271eb20: add    rbx,0x18
    0x271eb24: add    r14,0x18
    0x271eb28: mov    rdi,rbx
    0x271eb2b: mov    rsi,r14
    0x271eb2e: add    rsp,0x8
    0x271eb32: pop    rbx
    0x271eb33: pop    r14
    0x271eb35: jmp    1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    */
    xp2::unimplemented(0x271eaf0);
}

// XP2 pending 0x271ec90
GameCore::CityPower::Reflection::GeneratedPowerSource1 & GeneratedPowerSource1::operator=(GameCore::CityPower::Reflection::GeneratedPowerSource1 &&) {
    /* XP2 assembly
    0x271ec90: push   r14
    0x271ec92: push   rbx
    0x271ec93: push   rax
    0x271ec94: mov    r14,rsi
    0x271ec97: mov    rbx,rdi
    0x271ec9a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271ec9f: mov    eax,DWORD PTR [r14+0x4]
    0x271eca3: mov    DWORD PTR [rbx+0x4],eax
    0x271eca6: lea    rdi,[rbx+0x8]
    0x271ecaa: lea    rsi,[r14+0x8]
    0x271ecae: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271ecb3: lea    rdi,[rbx+0x10]
    0x271ecb7: lea    rsi,[r14+0x10]
    0x271ecbb: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x271ecc0: mov    rax,QWORD PTR [r14+0x18]
    0x271ecc4: mov    QWORD PTR [rbx+0x18],rax
    0x271ecc8: mov    rax,rbx
    0x271eccb: add    rsp,0x8
    0x271eccf: pop    rbx
    0x271ecd0: pop    r14
    0x271ecd2: ret
    */
    xp2::unimplemented(0x271ec90);
}

} // namespace xp2::GameCore::CityPower::Reflection
