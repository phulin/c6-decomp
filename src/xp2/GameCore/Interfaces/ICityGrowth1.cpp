#include "xp2/GameCore/Interfaces/ICityGrowth1.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c7bdf0
ICityGrowth1::ICityGrowth1() {
    /* XP2 assembly
    0x2c7bdf0: push   rbx
    0x2c7bdf1: mov    rbx,rdi
    0x2c7bdf4: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c7bdf9: mov    rax,QWORD PTR [rip+0xe9ada0]        # 3b16ba0 <vtable for GameCore::Interfaces::ICityGrowth1+0x2b478>
    0x2c7be00: add    rax,0x10
    0x2c7be04: mov    QWORD PTR [rbx],rax
    0x2c7be07: pop    rbx
    0x2c7be08: ret
    */
    xp2::unimplemented(0x2c7bdf0);
}

// XP2 pending 0x2c7be10
Types::GUID ICityGrowth1::GetInterfaceId() {
    /* XP2 assembly
    0x2c7be10: movabs rax,0x4ffb3cee2a86b29f
    0x2c7be1a: movabs rdx,0xf88d8b391459be99
    0x2c7be24: ret
    */
    xp2::unimplemented(0x2c7be10);
}

} // namespace xp2::GameCore::Interfaces
