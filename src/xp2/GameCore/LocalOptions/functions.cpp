#include "xp2/GameCore/LocalOptions/functions.hpp"

namespace xp2::GameCore::LocalOptions {

// XP2 pending 0x2a415b0
const GameCore::LocalOptions::MapType & GetLocalOptions() {
    /* XP2 assembly
    0x2a415b0: push   rax
    0x2a415b1: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2a415b6: mov    rcx,QWORD PTR [rax]
    0x2a415b9: mov    rdi,rax
    0x2a415bc: call   QWORD PTR [rcx+0x158]
    0x2a415c2: pop    rcx
    0x2a415c3: ret
    */
    xp2::unimplemented(0x2a415b0);
}

// XP2 pending 0x2a415d0
const GameCore::LocalOptions::MapType & GetLocalOptions(unsigned int uiKey) {
    /* XP2 assembly
    0x2a415d0: push   rbx
    0x2a415d1: mov    ebx,edi
    0x2a415d3: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2a415d8: mov    rcx,QWORD PTR [rax]
    0x2a415db: mov    rdi,rax
    0x2a415de: mov    esi,ebx
    0x2a415e0: call   QWORD PTR [rcx+0x160]
    0x2a415e6: pop    rbx
    0x2a415e7: ret
    */
    xp2::unimplemented(0x2a415d0);
}

} // namespace xp2::GameCore::LocalOptions
