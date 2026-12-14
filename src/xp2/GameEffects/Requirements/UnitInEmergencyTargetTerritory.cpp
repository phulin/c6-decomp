#include "xp2/GameEffects/Requirements/UnitInEmergencyTargetTerritory.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23c9ea0
void UnitInEmergencyTargetTerritory::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c9ea0: ret
    */
    xp2::unimplemented(0x23c9ea0);
}

// XP2 pending 0x23c9f80
// XP2 pending 0x23c9fe0
UnitInEmergencyTargetTerritory::~UnitInEmergencyTargetTerritory() {
    /* XP2 assembly
    0x23c9f80: push   r15
    0x23c9f82: push   r14
    0x23c9f84: push   rbx
    0x23c9f85: mov    rbx,rdi
    0x23c9f88: mov    rax,QWORD PTR [rip+0x1752691]        # 3b1c620 <vtable for GameEffects::Requirements::UnitInEmergencyTargetTerritory+0xe6660>
    0x23c9f8f: add    rax,0x10
    0x23c9f93: mov    QWORD PTR [rbx],rax
    0x23c9f96: lea    r14,[rbx+0x88]
    0x23c9f9d: mov    rdi,r14
    0x23c9fa0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c9fa5: mov    rdi,r14
    0x23c9fa8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c9fad: mov    rdi,rbx
    0x23c9fb0: pop    rbx
    0x23c9fb1: pop    r14
    0x23c9fb3: pop    r15
    0x23c9fb5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c9fba: mov    r15,rax
    0x23c9fbd: mov    rdi,r14
    0x23c9fc0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c9fc5: mov    rdi,rbx
    0x23c9fc8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c9fcd: mov    rdi,r15
    0x23c9fd0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23c9fe0: push   rbx
    0x23c9fe1: mov    rbx,rdi
    0x23c9fe4: call   1e0f3b0 <GameEffects::Requirements::UnitInEmergencyTargetTerritory::~UnitInEmergencyTargetTerritory()@plt>
    0x23c9fe9: mov    rdi,rbx
    0x23c9fec: pop    rbx
    0x23c9fed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23c9f80);
}

} // namespace xp2::GameEffects::Requirements
