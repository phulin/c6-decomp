#include "xp2/GameCore/Interfaces/ICityCitizens1.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c7b1e0
ICityCitizens1::ICityCitizens1() {
    /* XP2 assembly
    0x2c7b1e0: push   rbx
    0x2c7b1e1: mov    rbx,rdi
    0x2c7b1e4: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c7b1e9: mov    rax,QWORD PTR [rip+0xe99858]        # 3b14a48 <vtable for GameCore::Interfaces::ICityCitizens1+0x296a0>
    0x2c7b1f0: add    rax,0x10
    0x2c7b1f4: mov    QWORD PTR [rbx],rax
    0x2c7b1f7: pop    rbx
    0x2c7b1f8: ret
    */
    xp2::unimplemented(0x2c7b1e0);
}

// XP2 pending 0x2c7b200
Types::GUID ICityCitizens1::GetInterfaceId() {
    /* XP2 assembly
    0x2c7b200: movabs rax,0x4262ddd9acb292c2
    0x2c7b20a: movabs rdx,0x753386de20d3f499
    0x2c7b214: ret
    */
    xp2::unimplemented(0x2c7b200);
}

} // namespace xp2::GameCore::Interfaces
