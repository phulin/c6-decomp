#include "xp2/GameCore/Interfaces/IGameSummary1.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c89180
IGameSummary1::IGameSummary1() {
    /* XP2 assembly
    0x2c89180: push   rbx
    0x2c89181: mov    rbx,rdi
    0x2c89184: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c89189: mov    rax,QWORD PTR [rip+0xe7cbf8]        # 3b05d88 <vtable for GameCore::Interfaces::IGameSummary1+0x18000>
    0x2c89190: add    rax,0x10
    0x2c89194: mov    QWORD PTR [rbx],rax
    0x2c89197: pop    rbx
    0x2c89198: ret
    */
    xp2::unimplemented(0x2c89180);
}

// XP2 pending 0x2c891a0
Types::GUID IGameSummary1::GetInterfaceId() {
    /* XP2 assembly
    0x2c891a0: movabs rax,0x42524805751fa60f
    0x2c891aa: movabs rdx,0x4cded62daa629d9f
    0x2c891b4: ret
    */
    xp2::unimplemented(0x2c891a0);
}

} // namespace xp2::GameCore::Interfaces
