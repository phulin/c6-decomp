#include "xp2/GameEffects/Effects/AdjustGainsFounderBeliefMajorityReligion.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234caa0
const char * AdjustGainsFounderBeliefMajorityReligion::GetTypeName() {
    /* XP2 assembly
    0x234caa0: lea    rax,[rip+0xb4b245]        # 2e97cec <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x25bc>
    0x234caa7: ret
    */
    xp2::unimplemented(0x234caa0);
}

// XP2 pending 0x234cab0
void AdjustGainsFounderBeliefMajorityReligion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234cab0: ret
    */
    xp2::unimplemented(0x234cab0);
}

// XP2 pending 0x2431d60
AdjustGainsFounderBeliefMajorityReligion::~AdjustGainsFounderBeliefMajorityReligion() {
    /* XP2 assembly
    0x2431d60: push   rbx
    0x2431d61: mov    rbx,rdi
    0x2431d64: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431d69: mov    rdi,rbx
    0x2431d6c: pop    rbx
    0x2431d6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431d60);
}

// XP2 pending 0x248caa0
AdjustGainsFounderBeliefMajorityReligion::AdjustGainsFounderBeliefMajorityReligion() {
    /* XP2 assembly
    0x248caa0: push   rbx
    0x248caa1: mov    rbx,rdi
    0x248caa4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x248caa9: mov    rax,QWORD PTR [rip+0x168b5f8]        # 3b180a8 <vtable for GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion+0xda540>
    0x248cab0: add    rax,0x10
    0x248cab4: mov    QWORD PTR [rbx],rax
    0x248cab7: pop    rbx
    0x248cab8: ret
    */
    xp2::unimplemented(0x248caa0);
}

} // namespace xp2::GameEffects::Effects
