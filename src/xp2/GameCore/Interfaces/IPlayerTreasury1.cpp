#include "xp2/GameCore/Interfaces/IPlayerTreasury1.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c91080
IPlayerTreasury1::IPlayerTreasury1() {
    /* XP2 assembly
    0x2c91080: push   rbx
    0x2c91081: mov    rbx,rdi
    0x2c91084: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c91089: mov    rax,QWORD PTR [rip+0xe7c478]        # 3b0d508 <vtable for GameCore::Interfaces::IPlayerTreasury1+0x1d8b0>
    0x2c91090: add    rax,0x10
    0x2c91094: mov    QWORD PTR [rbx],rax
    0x2c91097: pop    rbx
    0x2c91098: ret
    */
    xp2::unimplemented(0x2c91080);
}

// XP2 pending 0x2c910a0
Types::GUID IPlayerTreasury1::GetInterfaceId() {
    /* XP2 assembly
    0x2c910a0: movabs rax,0x4853790c2990eabf
    0x2c910aa: movabs rdx,0x3bc06901fa5d9695
    0x2c910b4: ret
    */
    xp2::unimplemented(0x2c910a0);
}

} // namespace xp2::GameCore::Interfaces
