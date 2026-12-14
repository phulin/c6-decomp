#include "xp2/GameEffects/Requirements/UnitInFormation.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2397390
void UnitInFormation::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2397390: ret
    */
    xp2::unimplemented(0x2397390);
}

// XP2 pending 0x2397460
// XP2 pending 0x23974c0
UnitInFormation::~UnitInFormation() {
    /* XP2 assembly
    0x2397460: push   r15
    0x2397462: push   r14
    0x2397464: push   rbx
    0x2397465: mov    rbx,rdi
    0x2397468: mov    rax,QWORD PTR [rip+0x177b0f9]        # 3b12568 <vtable for GameEffects::Requirements::UnitInFormation+0xe2318>
    0x239746f: add    rax,0x10
    0x2397473: mov    QWORD PTR [rbx],rax
    0x2397476: lea    r14,[rbx+0x88]
    0x239747d: mov    rdi,r14
    0x2397480: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2397485: mov    rdi,r14
    0x2397488: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239748d: mov    rdi,rbx
    0x2397490: pop    rbx
    0x2397491: pop    r14
    0x2397493: pop    r15
    0x2397495: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x239749a: mov    r15,rax
    0x239749d: mov    rdi,r14
    0x23974a0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23974a5: mov    rdi,rbx
    0x23974a8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23974ad: mov    rdi,r15
    0x23974b0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23974c0: push   rbx
    0x23974c1: mov    rbx,rdi
    0x23974c4: call   1f4d6d0 <GameEffects::Requirements::UnitInFormation::~UnitInFormation()@plt>
    0x23974c9: mov    rdi,rbx
    0x23974cc: pop    rbx
    0x23974cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2397460);
}

} // namespace xp2::GameEffects::Requirements
