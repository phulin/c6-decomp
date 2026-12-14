#include "xp2/GameCore/CityPower/Reflection/Variants1.hpp"

namespace xp2::GameCore::CityPower::Reflection {

// XP2 pending 0x2718270
Variants1::Variants1() {
    /* XP2 assembly
    0x2718270: push   rbx
    0x2718271: mov    rbx,rdi
    0x2718274: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2718279: lea    rdi,[rbx+0x4]
    0x271827d: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2718282: add    rbx,0x8
    0x2718286: mov    rdi,rbx
    0x2718289: pop    rbx
    0x271828a: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x2718270);
}

// XP2 pending 0x271d600
GameCore::CityPower::Reflection::Variants1 & Variants1::operator=(const GameCore::CityPower::Reflection::Variants1 &) {
    /* XP2 assembly
    0x271d600: push   r14
    0x271d602: push   rbx
    0x271d603: push   rax
    0x271d604: mov    r14,rsi
    0x271d607: mov    rbx,rdi
    0x271d60a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271d60f: lea    rdi,[rbx+0x4]
    0x271d613: lea    rsi,[r14+0x4]
    0x271d617: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271d61c: lea    rdi,[rbx+0x8]
    0x271d620: lea    rsi,[r14+0x8]
    0x271d624: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271d629: movzx  eax,WORD PTR [r14+0xc]
    0x271d62e: mov    WORD PTR [rbx+0xc],ax
    0x271d632: mov    rax,rbx
    0x271d635: add    rsp,0x8
    0x271d639: pop    rbx
    0x271d63a: pop    r14
    0x271d63c: ret
    */
    xp2::unimplemented(0x271d600);
}

} // namespace xp2::GameCore::CityPower::Reflection
