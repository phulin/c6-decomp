#include "xp2/GameEffects/Effects/AdjustCityReligionOnCapture.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2347a60
const char * AdjustCityReligionOnCapture::GetTypeName() {
    /* XP2 assembly
    0x2347a60: lea    rax,[rip+0xb4fa61]        # 2e974c8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1d98>
    0x2347a67: ret
    */
    xp2::unimplemented(0x2347a60);
}

// XP2 pending 0x2347a70
void AdjustCityReligionOnCapture::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2347a70: ret
    */
    xp2::unimplemented(0x2347a70);
}

// XP2 pending 0x2431480
AdjustCityReligionOnCapture::~AdjustCityReligionOnCapture() {
    /* XP2 assembly
    0x2431480: push   rbx
    0x2431481: mov    rbx,rdi
    0x2431484: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431489: mov    rdi,rbx
    0x243148c: pop    rbx
    0x243148d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431480);
}

// XP2 pending 0x2478490
AdjustCityReligionOnCapture::AdjustCityReligionOnCapture() {
    /* XP2 assembly
    0x2478490: push   rbx
    0x2478491: mov    rbx,rdi
    0x2478494: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2478499: mov    rax,QWORD PTR [rip+0x169ff20]        # 3b183c0 <vtable for GameEffects::Effects::AdjustCityReligionOnCapture+0xdcdc8>
    0x24784a0: add    rax,0x10
    0x24784a4: mov    QWORD PTR [rbx],rax
    0x24784a7: pop    rbx
    0x24784a8: ret
    */
    xp2::unimplemented(0x2478490);
}

} // namespace xp2::GameEffects::Effects
