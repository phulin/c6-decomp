#include "xp2/GameCore/Interfaces/IUnitRockBand1.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c944f0
IUnitRockBand1::IUnitRockBand1() {
    /* XP2 assembly
    0x2c944f0: push   rbx
    0x2c944f1: mov    rbx,rdi
    0x2c944f4: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c944f9: mov    rax,QWORD PTR [rip+0xe7e150]        # 3b12650 <vtable for GameCore::Interfaces::IUnitRockBand1+0x218b8>
    0x2c94500: add    rax,0x10
    0x2c94504: mov    QWORD PTR [rbx],rax
    0x2c94507: pop    rbx
    0x2c94508: ret
    */
    xp2::unimplemented(0x2c944f0);
}

// XP2 pending 0x2c94510
Types::GUID IUnitRockBand1::GetInterfaceId() {
    /* XP2 assembly
    0x2c94510: movabs rax,0x464078035ff62397
    0x2c9451a: movabs rdx,0xb1b88047206a42a0
    0x2c94524: ret
    */
    xp2::unimplemented(0x2c94510);
}

} // namespace xp2::GameCore::Interfaces
