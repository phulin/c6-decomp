#include "xp2/GameCore/Unit/Operations/XP2/CoastalRaid.hpp"

namespace xp2::GameCore::Unit::Operations::XP2 {

// XP2 pending 0x2dc5e60
GameCore::UnitOperationTypes CoastalRaid::GetOperationType() {
    /* XP2 assembly
    0x2dc5e60: push   r14
    0x2dc5e62: push   rbx
    0x2dc5e63: push   rax
    0x2dc5e64: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2dc5e69: mov    rbx,rax
    0x2dc5e6c: mov    rax,QWORD PTR [rbx]
    0x2dc5e6f: mov    r14,QWORD PTR [rax+0xa0]
    0x2dc5e76: call   1f17460 <GameCore::Unit::Operations::XP2::CoastalRaid::GetOperationHash()@plt>
    0x2dc5e7b: mov    rdi,rbx
    0x2dc5e7e: mov    esi,eax
    0x2dc5e80: mov    rax,r14
    0x2dc5e83: add    rsp,0x8
    0x2dc5e87: pop    rbx
    0x2dc5e88: pop    r14
    0x2dc5e8a: jmp    rax
    */
    xp2::unimplemented(0x2dc5e60);
}

// XP2 pending 0x2dc68e0
CoastalRaid::~CoastalRaid() {
    /* XP2 assembly
    0x2dc68e0: push   rbx
    0x2dc68e1: mov    rbx,rdi
    0x2dc68e4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dc68e9: mov    rdi,rbx
    0x2dc68ec: pop    rbx
    0x2dc68ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dc68e0);
}

} // namespace xp2::GameCore::Unit::Operations::XP2
