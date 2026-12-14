#include "xp2/GameCore/CityPower/Reflection/FreePowerSource1.hpp"

namespace xp2::GameCore::CityPower::Reflection {

// XP2 pending 0x271d1a0
FreePowerSource1::FreePowerSource1(const GameCore::CityPower::Reflection::FreePowerSource1 &) {
    /* XP2 assembly
    0x271d1a0: push   r14
    0x271d1a2: push   rbx
    0x271d1a3: push   rax
    0x271d1a4: mov    r14,rsi
    0x271d1a7: mov    rbx,rdi
    0x271d1aa: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x271d1af: mov    rax,QWORD PTR [r14+0x4]
    0x271d1b3: mov    QWORD PTR [rbx+0x4],rax
    0x271d1b7: add    rbx,0xc
    0x271d1bb: add    r14,0xc
    0x271d1bf: mov    rdi,rbx
    0x271d1c2: mov    rsi,r14
    0x271d1c5: add    rsp,0x8
    0x271d1c9: pop    rbx
    0x271d1ca: pop    r14
    0x271d1cc: jmp    1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    */
    xp2::unimplemented(0x271d1a0);
}

// XP2 pending 0x271d3d0
FreePowerSource1::FreePowerSource1() {
    /* XP2 assembly
    0x271d3d0: push   rbx
    0x271d3d1: mov    rbx,rdi
    0x271d3d4: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x271d3d9: add    rbx,0xc
    0x271d3dd: mov    rdi,rbx
    0x271d3e0: pop    rbx
    0x271d3e1: jmp    1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    */
    xp2::unimplemented(0x271d3d0);
}

// XP2 pending 0x271dbe0
GameCore::CityPower::Reflection::FreePowerSource1 & FreePowerSource1::operator=(const GameCore::CityPower::Reflection::FreePowerSource1 &) {
    /* XP2 assembly
    0x271dbe0: push   r14
    0x271dbe2: push   rbx
    0x271dbe3: push   rax
    0x271dbe4: mov    r14,rsi
    0x271dbe7: mov    rbx,rdi
    0x271dbea: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271dbef: movups xmm0,XMMWORD PTR [r14+0x4]
    0x271dbf4: movups XMMWORD PTR [rbx+0x4],xmm0
    0x271dbf8: mov    rax,rbx
    0x271dbfb: add    rsp,0x8
    0x271dbff: pop    rbx
    0x271dc00: pop    r14
    0x271dc02: ret
    */
    xp2::unimplemented(0x271dbe0);
}

// XP2 pending 0x271e6f0
FreePowerSource1::FreePowerSource1(GameCore::CityPower::Reflection::FreePowerSource1 &&) {
    /* XP2 assembly
    0x271e6f0: push   r14
    0x271e6f2: push   rbx
    0x271e6f3: push   rax
    0x271e6f4: mov    r14,rsi
    0x271e6f7: mov    rbx,rdi
    0x271e6fa: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x271e6ff: mov    rax,QWORD PTR [r14+0x4]
    0x271e703: mov    QWORD PTR [rbx+0x4],rax
    0x271e707: add    rbx,0xc
    0x271e70b: add    r14,0xc
    0x271e70f: mov    rdi,rbx
    0x271e712: mov    rsi,r14
    0x271e715: add    rsp,0x8
    0x271e719: pop    rbx
    0x271e71a: pop    r14
    0x271e71c: jmp    1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    */
    xp2::unimplemented(0x271e6f0);
}

// XP2 pending 0x271e890
GameCore::CityPower::Reflection::FreePowerSource1 & FreePowerSource1::operator=(GameCore::CityPower::Reflection::FreePowerSource1 &&) {
    /* XP2 assembly
    0x271e890: push   r14
    0x271e892: push   rbx
    0x271e893: push   rax
    0x271e894: mov    r14,rsi
    0x271e897: mov    rbx,rdi
    0x271e89a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271e89f: mov    rax,QWORD PTR [r14+0x4]
    0x271e8a3: mov    QWORD PTR [rbx+0x4],rax
    0x271e8a7: mov    rax,QWORD PTR [r14+0xc]
    0x271e8ab: mov    QWORD PTR [rbx+0xc],rax
    0x271e8af: mov    rax,rbx
    0x271e8b2: add    rsp,0x8
    0x271e8b6: pop    rbx
    0x271e8b7: pop    r14
    0x271e8b9: ret
    */
    xp2::unimplemented(0x271e890);
}

} // namespace xp2::GameCore::CityPower::Reflection
