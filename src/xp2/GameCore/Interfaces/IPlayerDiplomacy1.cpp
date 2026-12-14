#include "xp2/GameCore/Interfaces/IPlayerDiplomacy1.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c8f130
IPlayerDiplomacy1::IPlayerDiplomacy1() {
    /* XP2 assembly
    0x2c8f130: push   rbx
    0x2c8f131: mov    rbx,rdi
    0x2c8f134: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c8f139: mov    rax,QWORD PTR [rip+0xe77e18]        # 3b06f58 <vtable for GameCore::Interfaces::IPlayerDiplomacy1+0x17c60>
    0x2c8f140: add    rax,0x10
    0x2c8f144: mov    QWORD PTR [rbx],rax
    0x2c8f147: pop    rbx
    0x2c8f148: ret
    */
    xp2::unimplemented(0x2c8f130);
}

// XP2 pending 0x2c8f170
Types::GUID IPlayerDiplomacy1::GetInterfaceId() {
    /* XP2 assembly
    0x2c8f170: movabs rax,0x4a5d5f6e3cb43b23
    0x2c8f17a: movabs rdx,0x28153f36f4f0d80
    0x2c8f184: ret
    */
    xp2::unimplemented(0x2c8f170);
}

} // namespace xp2::GameCore::Interfaces
