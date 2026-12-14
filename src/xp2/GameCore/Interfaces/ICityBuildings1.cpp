#include "xp2/GameCore/Interfaces/ICityBuildings1.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c7b010
ICityBuildings1::ICityBuildings1() {
    /* XP2 assembly
    0x2c7b010: push   rbx
    0x2c7b011: mov    rbx,rdi
    0x2c7b014: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c7b019: mov    rax,QWORD PTR [rip+0xea1860]        # 3b1c880 <vtable for GameCore::Interfaces::ICityBuildings1+0x315b8>
    0x2c7b020: add    rax,0x10
    0x2c7b024: mov    QWORD PTR [rbx],rax
    0x2c7b027: pop    rbx
    0x2c7b028: ret
    */
    xp2::unimplemented(0x2c7b010);
}

// XP2 pending 0x2c7b030
Types::GUID ICityBuildings1::GetInterfaceId() {
    /* XP2 assembly
    0x2c7b030: movabs rax,0x41c4ce000dfedb28
    0x2c7b03a: movabs rdx,0xaf478d9f81eb892
    0x2c7b044: ret
    */
    xp2::unimplemented(0x2c7b030);
}

} // namespace xp2::GameCore::Interfaces
