#include "xp2/GameCore/Interfaces/IUnitGreatPerson1.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c94210
IUnitGreatPerson1::IUnitGreatPerson1() {
    /* XP2 assembly
    0x2c94210: push   rbx
    0x2c94211: mov    rbx,rdi
    0x2c94214: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c94219: mov    rax,QWORD PTR [rip+0xe765e0]        # 3b0a800 <vtable for GameCore::Interfaces::IUnitGreatPerson1+0x19bd8>
    0x2c94220: add    rax,0x10
    0x2c94224: mov    QWORD PTR [rbx],rax
    0x2c94227: pop    rbx
    0x2c94228: ret
    */
    xp2::unimplemented(0x2c94210);
}

// XP2 pending 0x2c94230
Types::GUID IUnitGreatPerson1::GetInterfaceId() {
    /* XP2 assembly
    0x2c94230: movabs rax,0x4e1c49ff301d4f08
    0x2c9423a: movabs rdx,0xcf6688baf5fd569b
    0x2c94244: ret
    */
    xp2::unimplemented(0x2c94230);
}

} // namespace xp2::GameCore::Interfaces
