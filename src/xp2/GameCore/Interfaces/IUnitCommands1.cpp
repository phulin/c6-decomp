#include "xp2/GameCore/Interfaces/IUnitCommands1.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c93ed0
IUnitCommands1::IUnitCommands1() {
    /* XP2 assembly
    0x2c93ed0: push   rbx
    0x2c93ed1: mov    rbx,rdi
    0x2c93ed4: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c93ed9: mov    rax,QWORD PTR [rip+0xe81398]        # 3b15278 <vtable for GameCore::Interfaces::IUnitCommands1+0x247b0>
    0x2c93ee0: add    rax,0x10
    0x2c93ee4: mov    QWORD PTR [rbx],rax
    0x2c93ee7: pop    rbx
    0x2c93ee8: ret
    */
    xp2::unimplemented(0x2c93ed0);
}

// XP2 pending 0x2c93ef0
Types::GUID IUnitCommands1::GetInterfaceId() {
    /* XP2 assembly
    0x2c93ef0: movabs rax,0x43730afc281d12e8
    0x2c93efa: movabs rdx,0x18bd63007ec74e89
    0x2c93f04: ret
    */
    xp2::unimplemented(0x2c93ef0);
}

} // namespace xp2::GameCore::Interfaces
