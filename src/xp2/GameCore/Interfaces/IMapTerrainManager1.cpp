#include "xp2/GameCore/Interfaces/IMapTerrainManager1.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c8a7f0
Types::GUID IMapTerrainManager1::GetInterfaceId() {
    /* XP2 assembly
    0x2c8a7f0: movabs rax,0x4cf994a002ab5a84
    0x2c8a7fa: movabs rdx,0xe4d2a451c6f0c3af
    0x2c8a804: ret
    */
    xp2::unimplemented(0x2c8a7f0);
}

// XP2 pending 0x2c8bfa0
IMapTerrainManager1::IMapTerrainManager1() {
    /* XP2 assembly
    0x2c8bfa0: push   rbx
    0x2c8bfa1: mov    rbx,rdi
    0x2c8bfa4: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c8bfa9: mov    rax,QWORD PTR [rip+0xe80a10]        # 3b0c9c0 <vtable for GameCore::Interfaces::IMapTerrainManager1+0x1e158>
    0x2c8bfb0: add    rax,0x10
    0x2c8bfb4: mov    QWORD PTR [rbx],rax
    0x2c8bfb7: pop    rbx
    0x2c8bfb8: ret
    */
    xp2::unimplemented(0x2c8bfa0);
}

} // namespace xp2::GameCore::Interfaces
