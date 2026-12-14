#include "xp2/GameCore/Unit/Operations/PillageRoute.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2da5ea0
GameCore::UnitOperationTypes PillageRoute::GetOperationType() {
    /* XP2 assembly
    0x2da5ea0: push   r14
    0x2da5ea2: push   rbx
    0x2da5ea3: push   rax
    0x2da5ea4: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2da5ea9: mov    rbx,rax
    0x2da5eac: mov    rax,QWORD PTR [rbx]
    0x2da5eaf: mov    r14,QWORD PTR [rax+0xa0]
    0x2da5eb6: call   1efefd0 <GameCore::Unit::Operations::PillageRoute::GetOperationHash()@plt>
    0x2da5ebb: mov    rdi,rbx
    0x2da5ebe: mov    esi,eax
    0x2da5ec0: mov    rax,r14
    0x2da5ec3: add    rsp,0x8
    0x2da5ec7: pop    rbx
    0x2da5ec8: pop    r14
    0x2da5eca: jmp    rax
    */
    xp2::unimplemented(0x2da5ea0);
}

// XP2 pending 0x2da6200
PillageRoute::~PillageRoute() {
    /* XP2 assembly
    0x2da6200: push   rbx
    0x2da6201: mov    rbx,rdi
    0x2da6204: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2da6209: mov    rdi,rbx
    0x2da620c: pop    rbx
    0x2da620d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2da6200);
}

} // namespace xp2::GameCore::Unit::Operations
