#include "xp2/GameCore/CityReligion/Reflection/Variants1.hpp"

namespace xp2::GameCore::CityReligion::Reflection {

// XP2 pending 0x2718120
Variants1::Variants1() {
    /* XP2 assembly
    0x2718120: add    rdi,0x8
    0x2718124: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x2718120);
}

// XP2 pending 0x271fd90
GameCore::CityReligion::Reflection::Variants1 & Variants1::operator=(const GameCore::CityReligion::Reflection::Variants1 &) {
    /* XP2 assembly
    0x271fd90: push   r14
    0x271fd92: push   rbx
    0x271fd93: push   rax
    0x271fd94: mov    r14,rsi
    0x271fd97: mov    rbx,rdi
    0x271fd9a: mov    rax,QWORD PTR [r14]
    0x271fd9d: mov    QWORD PTR [rbx],rax
    0x271fda0: lea    rdi,[rbx+0x8]
    0x271fda4: lea    rsi,[r14+0x8]
    0x271fda8: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271fdad: mov    rax,QWORD PTR [r14+0xc]
    0x271fdb1: mov    QWORD PTR [rbx+0xc],rax
    0x271fdb5: mov    rax,rbx
    0x271fdb8: add    rsp,0x8
    0x271fdbc: pop    rbx
    0x271fdbd: pop    r14
    0x271fdbf: ret
    */
    xp2::unimplemented(0x271fd90);
}

} // namespace xp2::GameCore::CityReligion::Reflection
