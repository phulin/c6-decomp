#include "xp2/GameCore/Interfaces/IDefinitions1.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c80c10
IDefinitions1::IDefinitions1() {
    /* XP2 assembly
    0x2c80c10: push   rbx
    0x2c80c11: mov    rbx,rdi
    0x2c80c14: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c80c19: mov    rax,QWORD PTR [rip+0xe8cae0]        # 3b0d700 <vtable for GameCore::Interfaces::IDefinitions1+0x21128>
    0x2c80c20: add    rax,0x10
    0x2c80c24: mov    QWORD PTR [rbx],rax
    0x2c80c27: pop    rbx
    0x2c80c28: ret
    */
    xp2::unimplemented(0x2c80c10);
}

// XP2 pending 0x2c80c50
Types::GUID IDefinitions1::GetInterfaceId() {
    /* XP2 assembly
    0x2c80c50: movabs rax,0x413726889157dce6
    0x2c80c5a: movabs rdx,0xddffacf524c58488
    0x2c80c64: ret
    */
    xp2::unimplemented(0x2c80c50);
}

} // namespace xp2::GameCore::Interfaces
