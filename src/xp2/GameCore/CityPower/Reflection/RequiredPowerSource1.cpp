#include "xp2/GameCore/CityPower/Reflection/RequiredPowerSource1.hpp"

namespace xp2::GameCore::CityPower::Reflection {

// XP2 pending 0x271d510
RequiredPowerSource1::RequiredPowerSource1() {
    /* XP2 assembly
    0x271d510: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x271d510);
}

// XP2 pending 0x271e1a0
GameCore::CityPower::Reflection::RequiredPowerSource1 & RequiredPowerSource1::operator=(const GameCore::CityPower::Reflection::RequiredPowerSource1 &) {
    /* XP2 assembly
    0x271e1a0: push   r14
    0x271e1a2: push   rbx
    0x271e1a3: push   rax
    0x271e1a4: mov    r14,rsi
    0x271e1a7: mov    rbx,rdi
    0x271e1aa: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271e1af: mov    rax,QWORD PTR [r14+0x4]
    0x271e1b3: mov    QWORD PTR [rbx+0x4],rax
    0x271e1b7: mov    rax,rbx
    0x271e1ba: add    rsp,0x8
    0x271e1be: pop    rbx
    0x271e1bf: pop    r14
    0x271e1c1: ret
    */
    xp2::unimplemented(0x271e1a0);
}

// XP2 pending 0x271e2c0
RequiredPowerSource1::RequiredPowerSource1(const GameCore::CityPower::Reflection::RequiredPowerSource1 &) {
    /* XP2 assembly
    0x271e2c0: push   r14
    0x271e2c2: push   rbx
    0x271e2c3: push   rax
    0x271e2c4: mov    rbx,rsi
    0x271e2c7: mov    r14,rdi
    0x271e2ca: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x271e2cf: mov    rax,QWORD PTR [rbx+0x4]
    0x271e2d3: mov    QWORD PTR [r14+0x4],rax
    0x271e2d7: add    rsp,0x8
    0x271e2db: pop    rbx
    0x271e2dc: pop    r14
    0x271e2de: ret
    */
    xp2::unimplemented(0x271e2c0);
}

// XP2 pending 0x271f360
RequiredPowerSource1::RequiredPowerSource1(GameCore::CityPower::Reflection::RequiredPowerSource1 &&) {
    /* XP2 assembly
    0x271f360: push   r14
    0x271f362: push   rbx
    0x271f363: push   rax
    0x271f364: mov    rbx,rsi
    0x271f367: mov    r14,rdi
    0x271f36a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x271f36f: mov    rax,QWORD PTR [rbx+0x4]
    0x271f373: mov    QWORD PTR [r14+0x4],rax
    0x271f377: add    rsp,0x8
    0x271f37b: pop    rbx
    0x271f37c: pop    r14
    0x271f37e: ret
    */
    xp2::unimplemented(0x271f360);
}

// XP2 pending 0x271f480
GameCore::CityPower::Reflection::RequiredPowerSource1 & RequiredPowerSource1::operator=(GameCore::CityPower::Reflection::RequiredPowerSource1 &&) {
    /* XP2 assembly
    0x271f480: push   r14
    0x271f482: push   rbx
    0x271f483: push   rax
    0x271f484: mov    r14,rsi
    0x271f487: mov    rbx,rdi
    0x271f48a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271f48f: mov    rax,QWORD PTR [r14+0x4]
    0x271f493: mov    QWORD PTR [rbx+0x4],rax
    0x271f497: mov    rax,rbx
    0x271f49a: add    rsp,0x8
    0x271f49e: pop    rbx
    0x271f49f: pop    r14
    0x271f4a1: ret
    */
    xp2::unimplemented(0x271f480);
}

} // namespace xp2::GameCore::CityPower::Reflection
