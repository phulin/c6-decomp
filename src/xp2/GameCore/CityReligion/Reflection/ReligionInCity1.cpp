#include "xp2/GameCore/CityReligion/Reflection/ReligionInCity1.hpp"

namespace xp2::GameCore::CityReligion::Reflection {

// XP2 pending 0x271fb30
ReligionInCity1::ReligionInCity1() {
    /* XP2 assembly
    0x271fb30: add    rdi,0x8
    0x271fb34: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x271fb30);
}

// XP2 pending 0x27203b0
GameCore::CityReligion::Reflection::ReligionInCity1 & ReligionInCity1::operator=(const GameCore::CityReligion::Reflection::ReligionInCity1 &) {
    /* XP2 assembly
    0x27203b0: push   rbx
    0x27203b1: mov    rbx,rdi
    0x27203b4: mov    rax,QWORD PTR [rsi]
    0x27203b7: mov    QWORD PTR [rbx],rax
    0x27203ba: lea    rdi,[rbx+0x8]
    0x27203be: add    rsi,0x8
    0x27203c2: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x27203c7: mov    rax,rbx
    0x27203ca: pop    rbx
    0x27203cb: ret
    */
    xp2::unimplemented(0x27203b0);
}

// XP2 pending 0x27204c0
ReligionInCity1::ReligionInCity1(const GameCore::CityReligion::Reflection::ReligionInCity1 &) {
    /* XP2 assembly
    0x27204c0: mov    rax,QWORD PTR [rsi]
    0x27204c3: mov    QWORD PTR [rdi],rax
    0x27204c6: add    rdi,0x8
    0x27204ca: add    rsi,0x8
    0x27204ce: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x27204c0);
}

// XP2 pending 0x2720620
ReligionInCity1::ReligionInCity1(GameCore::CityReligion::Reflection::ReligionInCity1 &&) {
    /* XP2 assembly
    0x2720620: mov    rax,QWORD PTR [rsi]
    0x2720623: mov    QWORD PTR [rdi],rax
    0x2720626: add    rdi,0x8
    0x272062a: add    rsi,0x8
    0x272062e: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x2720620);
}

// XP2 pending 0x2720740
GameCore::CityReligion::Reflection::ReligionInCity1 & ReligionInCity1::operator=(GameCore::CityReligion::Reflection::ReligionInCity1 &&) {
    /* XP2 assembly
    0x2720740: push   rbx
    0x2720741: mov    rbx,rdi
    0x2720744: mov    rax,QWORD PTR [rsi]
    0x2720747: mov    QWORD PTR [rbx],rax
    0x272074a: lea    rdi,[rbx+0x8]
    0x272074e: add    rsi,0x8
    0x2720752: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2720757: mov    rax,rbx
    0x272075a: pop    rbx
    0x272075b: ret
    */
    xp2::unimplemented(0x2720740);
}

} // namespace xp2::GameCore::CityReligion::Reflection
