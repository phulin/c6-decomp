#include "xp2/GameCore/Interfaces/IMapFeatureManager1.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c8a850
Types::GUID IMapFeatureManager1::GetInterfaceId() {
    /* XP2 assembly
    0x2c8a850: movabs rax,0x4a3b06bd9ac1e6dd
    0x2c8a85a: movabs rdx,0x73316631e1208cb8
    0x2c8a864: ret
    */
    xp2::unimplemented(0x2c8a850);
}

// XP2 pending 0x2c8b4b0
IMapFeatureManager1::IMapFeatureManager1() {
    /* XP2 assembly
    0x2c8b4b0: push   rbx
    0x2c8b4b1: mov    rbx,rdi
    0x2c8b4b4: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c8b4b9: mov    rax,QWORD PTR [rip+0xe7f850]        # 3b0ad10 <vtable for GameCore::Interfaces::IMapFeatureManager1+0x1c808>
    0x2c8b4c0: add    rax,0x10
    0x2c8b4c4: mov    QWORD PTR [rbx],rax
    0x2c8b4c7: pop    rbx
    0x2c8b4c8: ret
    */
    xp2::unimplemented(0x2c8b4b0);
}

} // namespace xp2::GameCore::Interfaces
