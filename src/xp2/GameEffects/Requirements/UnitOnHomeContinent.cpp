#include "xp2/GameEffects/Requirements/UnitOnHomeContinent.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2398270
void UnitOnHomeContinent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2398270: ret
    */
    xp2::unimplemented(0x2398270);
}

// XP2 pending 0x2398350
// XP2 pending 0x23983b0
UnitOnHomeContinent::~UnitOnHomeContinent() {
    /* XP2 assembly
    0x2398350: push   r15
    0x2398352: push   r14
    0x2398354: push   rbx
    0x2398355: mov    rbx,rdi
    0x2398358: mov    rax,QWORD PTR [rip+0x1774421]        # 3b0c780 <vtable for GameEffects::Requirements::UnitOnHomeContinent+0xdc1f0>
    0x239835f: add    rax,0x10
    0x2398363: mov    QWORD PTR [rbx],rax
    0x2398366: lea    r14,[rbx+0x88]
    0x239836d: mov    rdi,r14
    0x2398370: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2398375: mov    rdi,r14
    0x2398378: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239837d: mov    rdi,rbx
    0x2398380: pop    rbx
    0x2398381: pop    r14
    0x2398383: pop    r15
    0x2398385: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x239838a: mov    r15,rax
    0x239838d: mov    rdi,r14
    0x2398390: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2398395: mov    rdi,rbx
    0x2398398: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x239839d: mov    rdi,r15
    0x23983a0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23983b0: push   rbx
    0x23983b1: mov    rbx,rdi
    0x23983b4: call   1fb38f0 <GameEffects::Requirements::UnitOnHomeContinent::~UnitOnHomeContinent()@plt>
    0x23983b9: mov    rdi,rbx
    0x23983bc: pop    rbx
    0x23983bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2398350);
}

} // namespace xp2::GameEffects::Requirements
