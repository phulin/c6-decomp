#include "xp2/GameEffects/Effects/AdjustImprovementGoodyHut.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234d620
const char * AdjustImprovementGoodyHut::GetTypeName() {
    /* XP2 assembly
    0x234d620: lea    rax,[rip+0xb4a788]        # 2e97daf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x267f>
    0x234d627: ret
    */
    xp2::unimplemented(0x234d620);
}

// XP2 pending 0x234d630
void AdjustImprovementGoodyHut::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234d630: ret
    */
    xp2::unimplemented(0x234d630);
}

// XP2 pending 0x2431ea0
AdjustImprovementGoodyHut::~AdjustImprovementGoodyHut() {
    /* XP2 assembly
    0x2431ea0: push   rbx
    0x2431ea1: mov    rbx,rdi
    0x2431ea4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431ea9: mov    rdi,rbx
    0x2431eac: pop    rbx
    0x2431ead: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431ea0);
}

// XP2 pending 0x24900c0
AdjustImprovementGoodyHut::AdjustImprovementGoodyHut() {
    /* XP2 assembly
    0x24900c0: push   rbx
    0x24900c1: mov    rbx,rdi
    0x24900c4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24900c9: mov    rax,QWORD PTR [rip+0x167e6d0]        # 3b0e7a0 <vtable for GameEffects::Effects::AdjustImprovementGoodyHut+0xd05d8>
    0x24900d0: add    rax,0x10
    0x24900d4: mov    QWORD PTR [rbx],rax
    0x24900d7: pop    rbx
    0x24900d8: ret
    */
    xp2::unimplemented(0x24900c0);
}

} // namespace xp2::GameEffects::Effects
