#include "xp2/GameCore/Interfaces/IWorldBuilder1.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c94740
IWorldBuilder1::IWorldBuilder1() {
    /* XP2 assembly
    0x2c94740: push   rbx
    0x2c94741: mov    rbx,rdi
    0x2c94744: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c94749: mov    rax,QWORD PTR [rip+0xe8d540]        # 3b21c90 <vtable for GameCore::Interfaces::IWorldBuilder1+0x30e18>
    0x2c94750: add    rax,0x10
    0x2c94754: mov    QWORD PTR [rbx],rax
    0x2c94757: pop    rbx
    0x2c94758: ret
    */
    xp2::unimplemented(0x2c94740);
}

// XP2 pending 0x2c94760
Types::GUID IWorldBuilder1::GetInterfaceId() {
    /* XP2 assembly
    0x2c94760: movabs rax,0x4c160e7a17f82b60
    0x2c9476a: movabs rdx,0xa86b6d8683aa0aa3
    0x2c94774: ret
    */
    xp2::unimplemented(0x2c94760);
}

} // namespace xp2::GameCore::Interfaces
