#include "xp2/GameCore/Interfaces/IMap1.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c8a780
IMap1::IMap1() {
    /* XP2 assembly
    0x2c8a780: push   rbx
    0x2c8a781: mov    rbx,rdi
    0x2c8a784: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c8a789: mov    rax,QWORD PTR [rip+0xe808f8]        # 3b0b088 <vtable for GameCore::Interfaces::IMap1+0x1cf80>
    0x2c8a790: add    rax,0x10
    0x2c8a794: mov    QWORD PTR [rbx],rax
    0x2c8a797: pop    rbx
    0x2c8a798: ret
    */
    xp2::unimplemented(0x2c8a780);
}

// XP2 pending 0x2c8a7a0
Types::GUID IMap1::GetInterfaceId() {
    /* XP2 assembly
    0x2c8a7a0: movabs rax,0x492b01580391da0d
    0x2c8a7aa: movabs rdx,0x37407f8232e95dbf
    0x2c8a7b4: ret
    */
    xp2::unimplemented(0x2c8a7a0);
}

} // namespace xp2::GameCore::Interfaces
