#include "xp2/GameCore/Interfaces/IGameCulture1.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c86b40
Types::GUID IGameCulture1::GetInterfaceId() {
    /* XP2 assembly
    0x2c86b40: movabs rax,0x47a8e3aece708324
    0x2c86b4a: movabs rdx,0xcd77b297326a39ac
    0x2c86b54: ret
    */
    xp2::unimplemented(0x2c86b40);
}

// XP2 pending 0x2c88170
IGameCulture1::IGameCulture1() {
    /* XP2 assembly
    0x2c88170: push   rbx
    0x2c88171: mov    rbx,rdi
    0x2c88174: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c88179: mov    rax,QWORD PTR [rip+0xe7eb88]        # 3b06d08 <vtable for GameCore::Interfaces::IGameCulture1+0x195c0>
    0x2c88180: add    rax,0x10
    0x2c88184: mov    QWORD PTR [rbx],rax
    0x2c88187: pop    rbx
    0x2c88188: ret
    */
    xp2::unimplemented(0x2c88170);
}

} // namespace xp2::GameCore::Interfaces
