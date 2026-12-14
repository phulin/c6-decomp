#include "xp2/GameCore/Interfaces/IUnitExperience1.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c94090
IUnitExperience1::IUnitExperience1() {
    /* XP2 assembly
    0x2c94090: push   rbx
    0x2c94091: mov    rbx,rdi
    0x2c94094: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c94099: mov    rax,QWORD PTR [rip+0xe85420]        # 3b194c0 <vtable for GameCore::Interfaces::IUnitExperience1+0x28948>
    0x2c940a0: add    rax,0x10
    0x2c940a4: mov    QWORD PTR [rbx],rax
    0x2c940a7: pop    rbx
    0x2c940a8: ret
    */
    xp2::unimplemented(0x2c94090);
}

// XP2 pending 0x2c940b0
Types::GUID IUnitExperience1::GetInterfaceId() {
    /* XP2 assembly
    0x2c940b0: movabs rax,0x40e7c96c66f4352d
    0x2c940ba: movabs rdx,0x6d26bf7431e325ad
    0x2c940c4: ret
    */
    xp2::unimplemented(0x2c940b0);
}

} // namespace xp2::GameCore::Interfaces
