#include "xp2/GameEffects/Effects/AdjustPlayerReligiousTourismReduction.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234ff70
const char * AdjustPlayerReligiousTourismReduction::GetTypeName() {
    /* XP2 assembly
    0x234ff70: lea    rax,[rip+0xb483a6]        # 2e9831d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2bed>
    0x234ff77: ret
    */
    xp2::unimplemented(0x234ff70);
}

// XP2 pending 0x234ff80
void AdjustPlayerReligiousTourismReduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234ff80: ret
    */
    xp2::unimplemented(0x234ff80);
}

// XP2 pending 0x2432330
AdjustPlayerReligiousTourismReduction::~AdjustPlayerReligiousTourismReduction() {
    /* XP2 assembly
    0x2432330: push   rbx
    0x2432331: mov    rbx,rdi
    0x2432334: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432339: mov    rdi,rbx
    0x243233c: pop    rbx
    0x243233d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432330);
}

// XP2 pending 0x249bf70
AdjustPlayerReligiousTourismReduction::AdjustPlayerReligiousTourismReduction() {
    /* XP2 assembly
    0x249bf70: push   rbx
    0x249bf71: mov    rbx,rdi
    0x249bf74: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249bf79: mov    rax,QWORD PTR [rip+0x1677940]        # 3b138c0 <vtable for GameEffects::Effects::AdjustPlayerReligiousTourismReduction+0xd4128>
    0x249bf80: add    rax,0x10
    0x249bf84: mov    QWORD PTR [rbx],rax
    0x249bf87: pop    rbx
    0x249bf88: ret
    */
    xp2::unimplemented(0x249bf70);
}

} // namespace xp2::GameEffects::Effects
