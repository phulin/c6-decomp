#include "xp2/GameCore/Interfaces/IUnit1.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c93cc0
IUnit1::IUnit1() {
    /* XP2 assembly
    0x2c93cc0: push   rbx
    0x2c93cc1: mov    rbx,rdi
    0x2c93cc4: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c93cc9: mov    rax,QWORD PTR [rip+0xe7cc28]        # 3b108f8 <vtable for GameCore::Interfaces::IUnit1+0x1ffc0>
    0x2c93cd0: add    rax,0x10
    0x2c93cd4: mov    QWORD PTR [rbx],rax
    0x2c93cd7: pop    rbx
    0x2c93cd8: ret
    */
    xp2::unimplemented(0x2c93cc0);
}

// XP2 pending 0x2c93d00
Types::GUID IUnit1::GetInterfaceId() {
    /* XP2 assembly
    0x2c93d00: movabs rax,0x48f980c62ae7465d
    0x2c93d0a: movabs rdx,0x9332908543c5c997
    0x2c93d14: ret
    */
    xp2::unimplemented(0x2c93d00);
}

// XP2 pending 0x2c93da0
// XP2 pending 0x2c93db0
IUnit1::~IUnit1() {
    /* XP2 assembly
    0x2c93da0: ret
    */
    /* XP2 assembly
    0x2c93db0: ud2
    */
    xp2::unimplemented(0x2c93da0);
}

} // namespace xp2::GameCore::Interfaces
