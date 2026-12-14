#include "xp2/GameCore/Interfaces/IPlayerDiplomacy2.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c8f150
IPlayerDiplomacy2::IPlayerDiplomacy2() {
    /* XP2 assembly
    0x2c8f150: push   rbx
    0x2c8f151: mov    rbx,rdi
    0x2c8f154: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c8f159: mov    rax,QWORD PTR [rip+0xe79d98]        # 3b08ef8 <vtable for GameCore::Interfaces::IPlayerDiplomacy2+0x19bc8>
    0x2c8f160: add    rax,0x10
    0x2c8f164: mov    QWORD PTR [rbx],rax
    0x2c8f167: pop    rbx
    0x2c8f168: ret
    */
    xp2::unimplemented(0x2c8f150);
}

// XP2 pending 0x2c8f1a0
Types::GUID IPlayerDiplomacy2::GetInterfaceId() {
    /* XP2 assembly
    0x2c8f1a0: movabs rax,0x43ff23c0c11f2e25
    0x2c8f1aa: movabs rdx,0x6ecbfdc027672e99
    0x2c8f1b4: ret
    */
    xp2::unimplemented(0x2c8f1a0);
}

} // namespace xp2::GameCore::Interfaces
