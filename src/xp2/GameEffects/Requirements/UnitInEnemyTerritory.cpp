#include "xp2/GameEffects/Requirements/UnitInEnemyTerritory.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23970b0
void UnitInEnemyTerritory::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23970b0: ret
    */
    xp2::unimplemented(0x23970b0);
}

// XP2 pending 0x2397190
// XP2 pending 0x23971f0
UnitInEnemyTerritory::~UnitInEnemyTerritory() {
    /* XP2 assembly
    0x2397190: push   r15
    0x2397192: push   r14
    0x2397194: push   rbx
    0x2397195: mov    rbx,rdi
    0x2397198: mov    rax,QWORD PTR [rip+0x17804b1]        # 3b17650 <vtable for GameEffects::Requirements::UnitInEnemyTerritory+0xe74d0>
    0x239719f: add    rax,0x10
    0x23971a3: mov    QWORD PTR [rbx],rax
    0x23971a6: lea    r14,[rbx+0x88]
    0x23971ad: mov    rdi,r14
    0x23971b0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23971b5: mov    rdi,r14
    0x23971b8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23971bd: mov    rdi,rbx
    0x23971c0: pop    rbx
    0x23971c1: pop    r14
    0x23971c3: pop    r15
    0x23971c5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23971ca: mov    r15,rax
    0x23971cd: mov    rdi,r14
    0x23971d0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23971d5: mov    rdi,rbx
    0x23971d8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23971dd: mov    rdi,r15
    0x23971e0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23971f0: push   rbx
    0x23971f1: mov    rbx,rdi
    0x23971f4: call   1ec55d0 <GameEffects::Requirements::UnitInEnemyTerritory::~UnitInEnemyTerritory()@plt>
    0x23971f9: mov    rdi,rbx
    0x23971fc: pop    rbx
    0x23971fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2397190);
}

} // namespace xp2::GameEffects::Requirements
