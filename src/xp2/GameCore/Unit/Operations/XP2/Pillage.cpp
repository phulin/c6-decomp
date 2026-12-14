#include "xp2/GameCore/Unit/Operations/XP2/Pillage.hpp"

namespace xp2::GameCore::Unit::Operations::XP2 {

// XP2 pending 0x2dc6d70
GameCore::UnitOperationTypes Pillage::GetOperationType() {
    /* XP2 assembly
    0x2dc6d70: push   r14
    0x2dc6d72: push   rbx
    0x2dc6d73: push   rax
    0x2dc6d74: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2dc6d79: mov    rbx,rax
    0x2dc6d7c: mov    rax,QWORD PTR [rbx]
    0x2dc6d7f: mov    r14,QWORD PTR [rax+0xa0]
    0x2dc6d86: call   1ed8040 <GameCore::Unit::Operations::XP2::Pillage::GetOperationHash()@plt>
    0x2dc6d8b: mov    rdi,rbx
    0x2dc6d8e: mov    esi,eax
    0x2dc6d90: mov    rax,r14
    0x2dc6d93: add    rsp,0x8
    0x2dc6d97: pop    rbx
    0x2dc6d98: pop    r14
    0x2dc6d9a: jmp    rax
    */
    xp2::unimplemented(0x2dc6d70);
}

// XP2 pending 0x2dc7290
Pillage::~Pillage() {
    /* XP2 assembly
    0x2dc7290: push   rbx
    0x2dc7291: mov    rbx,rdi
    0x2dc7294: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dc7299: mov    rdi,rbx
    0x2dc729c: pop    rbx
    0x2dc729d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dc7290);
}

} // namespace xp2::GameCore::Unit::Operations::XP2
