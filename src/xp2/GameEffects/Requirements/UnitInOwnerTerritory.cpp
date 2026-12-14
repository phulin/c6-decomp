#include "xp2/GameEffects/Requirements/UnitInOwnerTerritory.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23975b0
void UnitInOwnerTerritory::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23975b0: ret
    */
    xp2::unimplemented(0x23975b0);
}

// XP2 pending 0x2397720
// XP2 pending 0x23977a0
UnitInOwnerTerritory::~UnitInOwnerTerritory() {
    /* XP2 assembly
    0x2397720: push   r15
    0x2397722: push   r14
    0x2397724: push   rbx
    0x2397725: mov    r15,rdi
    0x2397728: mov    rax,QWORD PTR [rip+0x1783d19]        # 3b1b448 <vtable for GameEffects::Requirements::UnitInOwnerTerritory+0xeb128>
    0x239772f: add    rax,0x10
    0x2397733: mov    QWORD PTR [r15],rax
    0x2397736: lea    r14,[r15+0x88]
    0x239773d: mov    rdi,r14
    0x2397740: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2397745: lea    rbx,[r15+0x98]
    0x239774c: mov    rdi,rbx
    0x239774f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2397754: mov    rdi,rbx
    0x2397757: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239775c: mov    rdi,r14
    0x239775f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2397764: mov    rdi,r15
    0x2397767: pop    rbx
    0x2397768: pop    r14
    0x239776a: pop    r15
    0x239776c: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2397771: mov    rbx,rax
    0x2397774: lea    rdi,[r15+0x98]
    0x239777b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2397780: mov    rdi,r14
    0x2397783: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2397788: mov    rdi,r15
    0x239778b: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2397790: mov    rdi,rbx
    0x2397793: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23977a0: push   rbx
    0x23977a1: mov    rbx,rdi
    0x23977a4: call   1f959d0 <GameEffects::Requirements::UnitInOwnerTerritory::~UnitInOwnerTerritory()@plt>
    0x23977a9: mov    rdi,rbx
    0x23977ac: pop    rbx
    0x23977ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2397720);
}

} // namespace xp2::GameEffects::Requirements
