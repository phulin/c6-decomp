#include "xp2/GameCore/Interfaces/IPlayerTechs1.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c90b50
IPlayerTechs1::IPlayerTechs1() {
    /* XP2 assembly
    0x2c90b50: push   rbx
    0x2c90b51: mov    rbx,rdi
    0x2c90b54: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c90b59: mov    rax,QWORD PTR [rip+0xe79888]        # 3b0a3e8 <vtable for GameCore::Interfaces::IPlayerTechs1+0x1a980>
    0x2c90b60: add    rax,0x10
    0x2c90b64: mov    QWORD PTR [rbx],rax
    0x2c90b67: pop    rbx
    0x2c90b68: ret
    */
    xp2::unimplemented(0x2c90b50);
}

// XP2 pending 0x2c90b70
Types::GUID IPlayerTechs1::GetInterfaceId() {
    /* XP2 assembly
    0x2c90b70: movabs rax,0x4c0968c7fb402030
    0x2c90b7a: movabs rdx,0x9d4cac56b3fae480
    0x2c90b84: ret
    */
    xp2::unimplemented(0x2c90b70);
}

} // namespace xp2::GameCore::Interfaces
