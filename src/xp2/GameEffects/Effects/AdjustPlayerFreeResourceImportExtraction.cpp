#include "xp2/GameEffects/Effects/AdjustPlayerFreeResourceImportExtraction.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d3a30
const char * AdjustPlayerFreeResourceImportExtraction::GetTypeName() {
    /* XP2 assembly
    0x23d3a30: lea    rax,[rip+0xacf73d]        # 2ea3174 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xda44>
    0x23d3a37: ret
    */
    xp2::unimplemented(0x23d3a30);
}

// XP2 pending 0x23d3a40
void AdjustPlayerFreeResourceImportExtraction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d3a40: ret
    */
    xp2::unimplemented(0x23d3a40);
}

// XP2 pending 0x2437e40
AdjustPlayerFreeResourceImportExtraction::~AdjustPlayerFreeResourceImportExtraction() {
    /* XP2 assembly
    0x2437e40: push   rbx
    0x2437e41: mov    rbx,rdi
    0x2437e44: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437e49: mov    rdi,rbx
    0x2437e4c: pop    rbx
    0x2437e4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437e40);
}

// XP2 pending 0x25ffad0
AdjustPlayerFreeResourceImportExtraction::AdjustPlayerFreeResourceImportExtraction() {
    /* XP2 assembly
    0x25ffad0: push   rbx
    0x25ffad1: mov    rbx,rdi
    0x25ffad4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25ffad9: mov    rax,QWORD PTR [rip+0x151d7b0]        # 3b1d290 <vtable for GameEffects::Effects::AdjustPlayerFreeResourceImportExtraction+0xc20a8>
    0x25ffae0: add    rax,0x10
    0x25ffae4: mov    QWORD PTR [rbx],rax
    0x25ffae7: pop    rbx
    0x25ffae8: ret
    */
    xp2::unimplemented(0x25ffad0);
}

} // namespace xp2::GameEffects::Effects
