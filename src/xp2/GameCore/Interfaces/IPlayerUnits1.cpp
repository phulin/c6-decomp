#include "xp2/GameCore/Interfaces/IPlayerUnits1.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c91430
IPlayerUnits1::IPlayerUnits1() {
    /* XP2 assembly
    0x2c91430: push   rbx
    0x2c91431: mov    rbx,rdi
    0x2c91434: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c91439: mov    rax,QWORD PTR [rip+0xe7b710]        # 3b0cb50 <vtable for GameCore::Interfaces::IPlayerUnits1+0x1ce08>
    0x2c91440: add    rax,0x10
    0x2c91444: mov    QWORD PTR [rbx],rax
    0x2c91447: pop    rbx
    0x2c91448: ret
    */
    xp2::unimplemented(0x2c91430);
}

// XP2 pending 0x2c91450
Types::GUID IPlayerUnits1::GetInterfaceId() {
    /* XP2 assembly
    0x2c91450: movabs rax,0x407eeeceac276894
    0x2c9145a: movabs rdx,0x7b0b4916b67b059f
    0x2c91464: ret
    */
    xp2::unimplemented(0x2c91450);
}

} // namespace xp2::GameCore::Interfaces
