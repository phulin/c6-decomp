#include "xp2/GameEffects/Requirements/UnitDamageMinimum.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23961c0
void UnitDamageMinimum::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23961c0: ret
    */
    xp2::unimplemented(0x23961c0);
}

// XP2 pending 0x24355b0
UnitDamageMinimum::~UnitDamageMinimum() {
    /* XP2 assembly
    0x24355b0: push   rbx
    0x24355b1: mov    rbx,rdi
    0x24355b4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24355b9: mov    rdi,rbx
    0x24355bc: pop    rbx
    0x24355bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24355b0);
}

// XP2 pending 0x2555ca0
UnitDamageMinimum::UnitDamageMinimum() {
    /* XP2 assembly
    0x2555ca0: push   rbx
    0x2555ca1: mov    rbx,rdi
    0x2555ca4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2555ca9: mov    rax,QWORD PTR [rip+0x15c6920]        # 3b1c5d0 <vtable for GameEffects::Requirements::UnitDamageMinimum+0xcdb38>
    0x2555cb0: add    rax,0x10
    0x2555cb4: mov    QWORD PTR [rbx],rax
    0x2555cb7: pop    rbx
    0x2555cb8: ret
    */
    xp2::unimplemented(0x2555ca0);
}

} // namespace xp2::GameEffects::Requirements
