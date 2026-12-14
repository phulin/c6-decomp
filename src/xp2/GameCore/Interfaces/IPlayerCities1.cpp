#include "xp2/GameCore/Interfaces/IPlayerCities1.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c8d710
IPlayerCities1::IPlayerCities1() {
    /* XP2 assembly
    0x2c8d710: push   rbx
    0x2c8d711: mov    rbx,rdi
    0x2c8d714: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c8d719: mov    rax,QWORD PTR [rip+0xe815c8]        # 3b0ece8 <vtable for GameCore::Interfaces::IPlayerCities1+0x1ff30>
    0x2c8d720: add    rax,0x10
    0x2c8d724: mov    QWORD PTR [rbx],rax
    0x2c8d727: pop    rbx
    0x2c8d728: ret
    */
    xp2::unimplemented(0x2c8d710);
}

// XP2 pending 0x2c8d730
Types::GUID IPlayerCities1::GetInterfaceId() {
    /* XP2 assembly
    0x2c8d730: movabs rax,0x4a29eac0eb356ec3
    0x2c8d73a: movabs rdx,0xf0fa4f0fadcff583
    0x2c8d744: ret
    */
    xp2::unimplemented(0x2c8d730);
}

} // namespace xp2::GameCore::Interfaces
