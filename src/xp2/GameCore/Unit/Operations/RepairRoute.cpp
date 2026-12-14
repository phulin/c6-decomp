#include "xp2/GameCore/Unit/Operations/RepairRoute.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2daa8d0
GameCore::UnitOperationTypes RepairRoute::GetOperationType() {
    /* XP2 assembly
    0x2daa8d0: push   r14
    0x2daa8d2: push   rbx
    0x2daa8d3: push   rax
    0x2daa8d4: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2daa8d9: mov    rbx,rax
    0x2daa8dc: mov    rax,QWORD PTR [rbx]
    0x2daa8df: mov    r14,QWORD PTR [rax+0xa0]
    0x2daa8e6: call   1f54ca0 <GameCore::Unit::Operations::RepairRoute::GetOperationHash()@plt>
    0x2daa8eb: mov    rdi,rbx
    0x2daa8ee: mov    esi,eax
    0x2daa8f0: mov    rax,r14
    0x2daa8f3: add    rsp,0x8
    0x2daa8f7: pop    rbx
    0x2daa8f8: pop    r14
    0x2daa8fa: jmp    rax
    */
    xp2::unimplemented(0x2daa8d0);
}

// XP2 pending 0x2daaa60
RepairRoute::~RepairRoute() {
    /* XP2 assembly
    0x2daaa60: push   rbx
    0x2daaa61: mov    rbx,rdi
    0x2daaa64: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2daaa69: mov    rdi,rbx
    0x2daaa6c: pop    rbx
    0x2daaa6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2daaa60);
}

} // namespace xp2::GameCore::Unit::Operations
