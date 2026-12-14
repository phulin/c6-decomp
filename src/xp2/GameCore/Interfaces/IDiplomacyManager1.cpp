#include "xp2/GameCore/Interfaces/IDiplomacyManager1.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c856e0
IDiplomacyManager1::IDiplomacyManager1() {
    /* XP2 assembly
    0x2c856e0: push   rbx
    0x2c856e1: mov    rbx,rdi
    0x2c856e4: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c856e9: mov    rax,QWORD PTR [rip+0xe8fe78]        # 3b15568 <vtable for GameCore::Interfaces::IDiplomacyManager1+0x288c0>
    0x2c856f0: add    rax,0x10
    0x2c856f4: mov    QWORD PTR [rbx],rax
    0x2c856f7: pop    rbx
    0x2c856f8: ret
    */
    xp2::unimplemented(0x2c856e0);
}

// XP2 pending 0x2c85700
Types::GUID IDiplomacyManager1::GetInterfaceId() {
    /* XP2 assembly
    0x2c85700: movabs rax,0x4088f75b702240e9
    0x2c8570a: movabs rdx,0x9edf2d52ce57ef85
    0x2c85714: ret
    */
    xp2::unimplemented(0x2c85700);
}

} // namespace xp2::GameCore::Interfaces
