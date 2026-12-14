#include "xp2/GameCore/Interfaces/IPlayerDistricts1.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c8f520
IPlayerDistricts1::IPlayerDistricts1() {
    /* XP2 assembly
    0x2c8f520: push   rbx
    0x2c8f521: mov    rbx,rdi
    0x2c8f524: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c8f529: mov    rax,QWORD PTR [rip+0xe88fd0]        # 3b18500 <vtable for GameCore::Interfaces::IPlayerDistricts1+0x29108>
    0x2c8f530: add    rax,0x10
    0x2c8f534: mov    QWORD PTR [rbx],rax
    0x2c8f537: pop    rbx
    0x2c8f538: ret
    */
    xp2::unimplemented(0x2c8f520);
}

// XP2 pending 0x2c8f540
Types::GUID IPlayerDistricts1::GetInterfaceId() {
    /* XP2 assembly
    0x2c8f540: movabs rax,0x4bbac44db62c440b
    0x2c8f54a: movabs rdx,0x5984cd58df7c22a7
    0x2c8f554: ret
    */
    xp2::unimplemented(0x2c8f540);
}

} // namespace xp2::GameCore::Interfaces
