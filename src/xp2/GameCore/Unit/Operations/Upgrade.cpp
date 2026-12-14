#include "xp2/GameCore/Unit/Operations/Upgrade.hpp"
#include "xp2/GameCore/Unit/Operations/Request.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2db9360
GameCore::Unit::Operations::Request Upgrade::MakeRequest() {
    /* XP2 assembly
    0x2db9360: push   rbx
    0x2db9361: mov    rbx,rdi
    0x2db9364: call   1e40820 <GameCore::Unit::Operations::Upgrade::GetOperationType()@plt>
    0x2db9369: mov    rdi,rbx
    0x2db936c: mov    esi,eax
    0x2db936e: call   1f80d90 <GameCore::Unit::Operations::Request::Request(GameCore::UnitOperationTypes)@plt>
    0x2db9373: mov    rax,rbx
    0x2db9376: pop    rbx
    0x2db9377: ret
    */
    xp2::unimplemented(0x2db9360);
}

// XP2 pending 0x2db9390
Upgrade::~Upgrade() {
    /* XP2 assembly
    0x2db9390: push   rbx
    0x2db9391: mov    rbx,rdi
    0x2db9394: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2db9399: mov    rdi,rbx
    0x2db939c: pop    rbx
    0x2db939d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2db9390);
}

} // namespace xp2::GameCore::Unit::Operations
