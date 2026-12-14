#include "xp2/GameCore/Interfaces/IUnit2.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c93ce0
IUnit2::IUnit2() {
    /* XP2 assembly
    0x2c93ce0: push   rbx
    0x2c93ce1: mov    rbx,rdi
    0x2c93ce4: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c93ce9: mov    rax,QWORD PTR [rip+0xe89da0]        # 3b1da90 <vtable for GameCore::Interfaces::IUnit2+0x2d070>
    0x2c93cf0: add    rax,0x10
    0x2c93cf4: mov    QWORD PTR [rbx],rax
    0x2c93cf7: pop    rbx
    0x2c93cf8: ret
    */
    xp2::unimplemented(0x2c93ce0);
}

// XP2 pending 0x2c93d30
Types::GUID IUnit2::GetInterfaceId() {
    /* XP2 assembly
    0x2c93d30: movabs rax,0x406b7d08a6101af7
    0x2c93d3a: movabs rdx,0x383b73bcc98130bf
    0x2c93d44: ret
    */
    xp2::unimplemented(0x2c93d30);
}

// XP2 pending 0x2c93dc0
// XP2 pending 0x2c93dd0
IUnit2::~IUnit2() {
    /* XP2 assembly
    0x2c93dc0: ret
    */
    /* XP2 assembly
    0x2c93dd0: ud2
    */
    xp2::unimplemented(0x2c93dc0);
}

} // namespace xp2::GameCore::Interfaces
