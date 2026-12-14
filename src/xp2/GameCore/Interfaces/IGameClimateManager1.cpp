#include "xp2/GameCore/Interfaces/IGameClimateManager1.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c86b60
Types::GUID IGameClimateManager1::GetInterfaceId() {
    /* XP2 assembly
    0x2c86b60: movabs rax,0x40b5513739c4854f
    0x2c86b6a: movabs rdx,0x89fed7f7d91ba8ac
    0x2c86b74: ret
    */
    xp2::unimplemented(0x2c86b60);
}

// XP2 pending 0x2c87af0
IGameClimateManager1::IGameClimateManager1() {
    /* XP2 assembly
    0x2c87af0: push   rbx
    0x2c87af1: mov    rbx,rdi
    0x2c87af4: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c87af9: mov    rax,QWORD PTR [rip+0xe938f0]        # 3b1b3f0 <vtable for GameCore::Interfaces::IGameClimateManager1+0x2dea8>
    0x2c87b00: add    rax,0x10
    0x2c87b04: mov    QWORD PTR [rbx],rax
    0x2c87b07: pop    rbx
    0x2c87b08: ret
    */
    xp2::unimplemented(0x2c87af0);
}

} // namespace xp2::GameCore::Interfaces
