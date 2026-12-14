#include "xp2/GameCore/Interfaces/IMapImprovement1.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c8b770
IMapImprovement1::IMapImprovement1() {
    /* XP2 assembly
    0x2c8b770: push   rbx
    0x2c8b771: mov    rbx,rdi
    0x2c8b774: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c8b779: mov    rax,QWORD PTR [rip+0xe7b1e0]        # 3b06960 <vtable for GameCore::Interfaces::IMapImprovement1+0x18308>
    0x2c8b780: add    rax,0x10
    0x2c8b784: mov    QWORD PTR [rbx],rax
    0x2c8b787: pop    rbx
    0x2c8b788: ret
    */
    xp2::unimplemented(0x2c8b770);
}

// XP2 pending 0x2c8b790
Types::GUID IMapImprovement1::GetInterfaceId() {
    /* XP2 assembly
    0x2c8b790: movabs rax,0x42287acfbe854ee8
    0x2c8b79a: movabs rdx,0x5340b1ef3c4b06bf
    0x2c8b7a4: ret
    */
    xp2::unimplemented(0x2c8b790);
}

} // namespace xp2::GameCore::Interfaces
