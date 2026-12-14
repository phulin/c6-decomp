#include "xp2/GameCore/Interfaces/ICity1.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c7a480
ICity1::ICity1() {
    /* XP2 assembly
    0x2c7a480: push   rbx
    0x2c7a481: mov    rbx,rdi
    0x2c7a484: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c7a489: mov    rax,QWORD PTR [rip+0xea3148]        # 3b1d5d8 <vtable for GameCore::Interfaces::ICity1+0x32830>
    0x2c7a490: add    rax,0x10
    0x2c7a494: mov    QWORD PTR [rbx],rax
    0x2c7a497: pop    rbx
    0x2c7a498: ret
    */
    xp2::unimplemented(0x2c7a480);
}

// XP2 pending 0x2c7a4a0
Types::GUID ICity1::GetInterfaceId() {
    /* XP2 assembly
    0x2c7a4a0: movabs rax,0x46b361d43036f817
    0x2c7a4aa: movabs rdx,0xfe653fef276bd998
    0x2c7a4b4: ret
    */
    xp2::unimplemented(0x2c7a4a0);
}

} // namespace xp2::GameCore::Interfaces
