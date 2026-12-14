#include "xp2/GameCore/Interfaces/IDefinitions2.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c80c30
IDefinitions2::IDefinitions2() {
    /* XP2 assembly
    0x2c80c30: push   rbx
    0x2c80c31: mov    rbx,rdi
    0x2c80c34: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c80c39: mov    rax,QWORD PTR [rip+0xea0658]        # 3b21298 <vtable for GameCore::Interfaces::IDefinitions2+0x346f8>
    0x2c80c40: add    rax,0x10
    0x2c80c44: mov    QWORD PTR [rbx],rax
    0x2c80c47: pop    rbx
    0x2c80c48: ret
    */
    xp2::unimplemented(0x2c80c30);
}

// XP2 pending 0x2c80c70
Types::GUID IDefinitions2::GetInterfaceId() {
    /* XP2 assembly
    0x2c80c70: movabs rax,0x4b0d4f8653a1c1f0
    0x2c80c7a: movabs rdx,0x22f30abaff9dd6a6
    0x2c80c84: ret
    */
    xp2::unimplemented(0x2c80c70);
}

} // namespace xp2::GameCore::Interfaces
