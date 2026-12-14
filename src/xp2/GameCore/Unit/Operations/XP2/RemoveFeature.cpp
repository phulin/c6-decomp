#include "xp2/GameCore/Unit/Operations/XP2/RemoveFeature.hpp"

namespace xp2::GameCore::Unit::Operations::XP2 {

// XP2 pending 0x2dc7350
GameCore::UnitOperationTypes RemoveFeature::GetOperationType() {
    /* XP2 assembly
    0x2dc7350: push   r14
    0x2dc7352: push   rbx
    0x2dc7353: push   rax
    0x2dc7354: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2dc7359: mov    rbx,rax
    0x2dc735c: mov    rax,QWORD PTR [rbx]
    0x2dc735f: mov    r14,QWORD PTR [rax+0xa0]
    0x2dc7366: call   1e90a50 <GameCore::Unit::Operations::XP2::RemoveFeature::GetOperationHash()@plt>
    0x2dc736b: mov    rdi,rbx
    0x2dc736e: mov    esi,eax
    0x2dc7370: mov    rax,r14
    0x2dc7373: add    rsp,0x8
    0x2dc7377: pop    rbx
    0x2dc7378: pop    r14
    0x2dc737a: jmp    rax
    */
    xp2::unimplemented(0x2dc7350);
}

// XP2 pending 0x2dc78c0
RemoveFeature::~RemoveFeature() {
    /* XP2 assembly
    0x2dc78c0: push   rbx
    0x2dc78c1: mov    rbx,rdi
    0x2dc78c4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dc78c9: mov    rdi,rbx
    0x2dc78cc: pop    rbx
    0x2dc78cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dc78c0);
}

} // namespace xp2::GameCore::Unit::Operations::XP2
