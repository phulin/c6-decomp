#include "xp2/GameEffects/Effects/AdjustGovernorGrievenceScore.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d0e50
const char * AdjustGovernorGrievenceScore::GetTypeName() {
    /* XP2 assembly
    0x23d0e50: lea    rax,[rip+0xad1b32]        # 2ea2989 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd259>
    0x23d0e57: ret
    */
    xp2::unimplemented(0x23d0e50);
}

// XP2 pending 0x23d0e60
void AdjustGovernorGrievenceScore::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d0e60: ret
    */
    xp2::unimplemented(0x23d0e60);
}

// XP2 pending 0x2437a00
AdjustGovernorGrievenceScore::~AdjustGovernorGrievenceScore() {
    /* XP2 assembly
    0x2437a00: push   rbx
    0x2437a01: mov    rbx,rdi
    0x2437a04: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437a09: mov    rdi,rbx
    0x2437a0c: pop    rbx
    0x2437a0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437a00);
}

// XP2 pending 0x25f4850
AdjustGovernorGrievenceScore::AdjustGovernorGrievenceScore() {
    /* XP2 assembly
    0x25f4850: push   rbx
    0x25f4851: mov    rbx,rdi
    0x25f4854: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x25f4859: mov    rax,QWORD PTR [rip+0x15190d0]        # 3b0d930 <vtable for GameEffects::Effects::AdjustGovernorGrievenceScore+0xb3c08>
    0x25f4860: add    rax,0x10
    0x25f4864: mov    QWORD PTR [rbx],rax
    0x25f4867: pop    rbx
    0x25f4868: ret
    */
    xp2::unimplemented(0x25f4850);
}

} // namespace xp2::GameEffects::Effects
