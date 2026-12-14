#include "xp2/GameCore/Interfaces/IPlayerGovernors1.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c8d1c0
Types::GUID IPlayerGovernors1::GetInterfaceId() {
    /* XP2 assembly
    0x2c8d1c0: movabs rax,0x4801bfeda11cc0fe
    0x2c8d1ca: movabs rdx,0xa38646d509075686
    0x2c8d1d4: ret
    */
    xp2::unimplemented(0x2c8d1c0);
}

// XP2 pending 0x2c8f9c0
IPlayerGovernors1::IPlayerGovernors1() {
    /* XP2 assembly
    0x2c8f9c0: push   rbx
    0x2c8f9c1: mov    rbx,rdi
    0x2c8f9c4: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c8f9c9: mov    rax,QWORD PTR [rip+0xe84be0]        # 3b145b0 <vtable for GameCore::Interfaces::IPlayerGovernors1+0x250e8>
    0x2c8f9d0: add    rax,0x10
    0x2c8f9d4: mov    QWORD PTR [rbx],rax
    0x2c8f9d7: pop    rbx
    0x2c8f9d8: ret
    */
    xp2::unimplemented(0x2c8f9c0);
}

} // namespace xp2::GameCore::Interfaces
