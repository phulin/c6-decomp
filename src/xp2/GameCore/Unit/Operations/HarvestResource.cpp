#include "xp2/GameCore/Unit/Operations/HarvestResource.hpp"
#include "xp2/GameCore/Unit/Operations/Request.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2d9f0a0
GameCore::UnitOperationTypes HarvestResource::GetOperationType() {
    /* XP2 assembly
    0x2d9f0a0: push   r14
    0x2d9f0a2: push   rbx
    0x2d9f0a3: push   rax
    0x2d9f0a4: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2d9f0a9: mov    rbx,rax
    0x2d9f0ac: mov    rax,QWORD PTR [rbx]
    0x2d9f0af: mov    r14,QWORD PTR [rax+0xa0]
    0x2d9f0b6: call   1e75520 <GameCore::Unit::Operations::HarvestResource::GetOperationHash()@plt>
    0x2d9f0bb: mov    rdi,rbx
    0x2d9f0be: mov    esi,eax
    0x2d9f0c0: mov    rax,r14
    0x2d9f0c3: add    rsp,0x8
    0x2d9f0c7: pop    rbx
    0x2d9f0c8: pop    r14
    0x2d9f0ca: jmp    rax
    */
    xp2::unimplemented(0x2d9f0a0);
}

// XP2 pending 0x2d9fb40
GameCore::Unit::Operations::Request HarvestResource::MakeRequest() {
    /* XP2 assembly
    0x2d9fb40: push   rbx
    0x2d9fb41: mov    rbx,rdi
    0x2d9fb44: call   1eabc00 <GameCore::Unit::Operations::HarvestResource::GetOperationType()@plt>
    0x2d9fb49: mov    rdi,rbx
    0x2d9fb4c: mov    esi,eax
    0x2d9fb4e: call   1f80d90 <GameCore::Unit::Operations::Request::Request(GameCore::UnitOperationTypes)@plt>
    0x2d9fb53: mov    rax,rbx
    0x2d9fb56: pop    rbx
    0x2d9fb57: ret
    */
    xp2::unimplemented(0x2d9fb40);
}

// XP2 pending 0x2d9fb80
HarvestResource::~HarvestResource() {
    /* XP2 assembly
    0x2d9fb80: push   rbx
    0x2d9fb81: mov    rbx,rdi
    0x2d9fb84: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2d9fb89: mov    rdi,rbx
    0x2d9fb8c: pop    rbx
    0x2d9fb8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d9fb80);
}

} // namespace xp2::GameCore::Unit::Operations
