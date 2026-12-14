#include "xp2/GameCore/Unit/Operations/XP2/Repair.hpp"

namespace xp2::GameCore::Unit::Operations::XP2 {

// XP2 pending 0x2dc7c00
GameCore::UnitOperationTypes Repair::GetOperationType() {
    /* XP2 assembly
    0x2dc7c00: push   r14
    0x2dc7c02: push   rbx
    0x2dc7c03: push   rax
    0x2dc7c04: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2dc7c09: mov    rbx,rax
    0x2dc7c0c: mov    rax,QWORD PTR [rbx]
    0x2dc7c0f: mov    r14,QWORD PTR [rax+0xa0]
    0x2dc7c16: call   1efebe0 <GameCore::Unit::Operations::XP2::Repair::GetOperationHash()@plt>
    0x2dc7c1b: mov    rdi,rbx
    0x2dc7c1e: mov    esi,eax
    0x2dc7c20: mov    rax,r14
    0x2dc7c23: add    rsp,0x8
    0x2dc7c27: pop    rbx
    0x2dc7c28: pop    r14
    0x2dc7c2a: jmp    rax
    */
    xp2::unimplemented(0x2dc7c00);
}

// XP2 pending 0x2dc7ee0
Repair::~Repair() {
    /* XP2 assembly
    0x2dc7ee0: push   rbx
    0x2dc7ee1: mov    rbx,rdi
    0x2dc7ee4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dc7ee9: mov    rdi,rbx
    0x2dc7eec: pop    rbx
    0x2dc7eed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dc7ee0);
}

} // namespace xp2::GameCore::Unit::Operations::XP2
