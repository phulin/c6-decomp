#include "xp2/GameCore/Interfaces/ICityGold1.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c7bc40
ICityGold1::ICityGold1() {
    /* XP2 assembly
    0x2c7bc40: push   rbx
    0x2c7bc41: mov    rbx,rdi
    0x2c7bc44: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c7bc49: mov    rax,QWORD PTR [rip+0xea16d0]        # 3b1d320 <vtable for GameCore::Interfaces::ICityGold1+0x31ca8>
    0x2c7bc50: add    rax,0x10
    0x2c7bc54: mov    QWORD PTR [rbx],rax
    0x2c7bc57: pop    rbx
    0x2c7bc58: ret
    */
    xp2::unimplemented(0x2c7bc40);
}

// XP2 pending 0x2c7bc60
Types::GUID ICityGold1::GetInterfaceId() {
    /* XP2 assembly
    0x2c7bc60: movabs rax,0x4c5420873656e9f4
    0x2c7bc6a: movabs rdx,0xd8a262ecc03fa098
    0x2c7bc74: ret
    */
    xp2::unimplemented(0x2c7bc60);
}

} // namespace xp2::GameCore::Interfaces
