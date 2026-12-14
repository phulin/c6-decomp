#include "xp2/GameEffects/Requirements/UnitIsLevied.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23f4380
void UnitIsLevied::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23f4380: ret
    */
    xp2::unimplemented(0x23f4380);
}

// XP2 pending 0x23f4450
// XP2 pending 0x23f44b0
UnitIsLevied::~UnitIsLevied() {
    /* XP2 assembly
    0x23f4450: push   r15
    0x23f4452: push   r14
    0x23f4454: push   rbx
    0x23f4455: mov    rbx,rdi
    0x23f4458: mov    rax,QWORD PTR [rip+0x171f7d9]        # 3b13c38 <vtable for GameEffects::Requirements::UnitIsLevied+0xdb828>
    0x23f445f: add    rax,0x10
    0x23f4463: mov    QWORD PTR [rbx],rax
    0x23f4466: lea    r14,[rbx+0x88]
    0x23f446d: mov    rdi,r14
    0x23f4470: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23f4475: mov    rdi,r14
    0x23f4478: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f447d: mov    rdi,rbx
    0x23f4480: pop    rbx
    0x23f4481: pop    r14
    0x23f4483: pop    r15
    0x23f4485: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f448a: mov    r15,rax
    0x23f448d: mov    rdi,r14
    0x23f4490: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f4495: mov    rdi,rbx
    0x23f4498: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f449d: mov    rdi,r15
    0x23f44a0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23f44b0: push   rbx
    0x23f44b1: mov    rbx,rdi
    0x23f44b4: call   1e2db80 <GameEffects::Requirements::UnitIsLevied::~UnitIsLevied()@plt>
    0x23f44b9: mov    rdi,rbx
    0x23f44bc: pop    rbx
    0x23f44bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23f4450);
}

} // namespace xp2::GameEffects::Requirements
