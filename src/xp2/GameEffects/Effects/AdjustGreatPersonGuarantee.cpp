#include "xp2/GameEffects/Effects/AdjustGreatPersonGuarantee.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234cf70
const char * AdjustGreatPersonGuarantee::GetTypeName() {
    /* XP2 assembly
    0x234cf70: lea    rax,[rip+0xb4adc7]        # 2e97d3e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x260e>
    0x234cf77: ret
    */
    xp2::unimplemented(0x234cf70);
}

// XP2 pending 0x234cf80
void AdjustGreatPersonGuarantee::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234cf80: ret
    */
    xp2::unimplemented(0x234cf80);
}

// XP2 pending 0x2431de0
AdjustGreatPersonGuarantee::~AdjustGreatPersonGuarantee() {
    /* XP2 assembly
    0x2431de0: push   rbx
    0x2431de1: mov    rbx,rdi
    0x2431de4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431de9: mov    rdi,rbx
    0x2431dec: pop    rbx
    0x2431ded: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431de0);
}

// XP2 pending 0x248e040
AdjustGreatPersonGuarantee::AdjustGreatPersonGuarantee() {
    /* XP2 assembly
    0x248e040: push   rbx
    0x248e041: mov    rbx,rdi
    0x248e044: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x248e049: mov    rax,QWORD PTR [rip+0x167e7e8]        # 3b0c838 <vtable for GameEffects::Effects::AdjustGreatPersonGuarantee+0xcea30>
    0x248e050: add    rax,0x10
    0x248e054: mov    QWORD PTR [rbx],rax
    0x248e057: pop    rbx
    0x248e058: ret
    */
    xp2::unimplemented(0x248e040);
}

} // namespace xp2::GameEffects::Effects
