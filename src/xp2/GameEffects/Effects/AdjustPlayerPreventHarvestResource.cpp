#include "xp2/GameEffects/Effects/AdjustPlayerPreventHarvestResource.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d4140
const char * AdjustPlayerPreventHarvestResource::GetTypeName() {
    /* XP2 assembly
    0x23d4140: lea    rax,[rip+0xacf11d]        # 2ea3264 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdb34>
    0x23d4147: ret
    */
    xp2::unimplemented(0x23d4140);
}

// XP2 pending 0x23d4150
void AdjustPlayerPreventHarvestResource::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d4150: ret
    */
    xp2::unimplemented(0x23d4150);
}

// XP2 pending 0x2437f20
AdjustPlayerPreventHarvestResource::~AdjustPlayerPreventHarvestResource() {
    /* XP2 assembly
    0x2437f20: push   rbx
    0x2437f21: mov    rbx,rdi
    0x2437f24: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437f29: mov    rdi,rbx
    0x2437f2c: pop    rbx
    0x2437f2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437f20);
}

// XP2 pending 0x2602070
AdjustPlayerPreventHarvestResource::AdjustPlayerPreventHarvestResource() {
    /* XP2 assembly
    0x2602070: push   rbx
    0x2602071: mov    rbx,rdi
    0x2602074: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2602079: mov    rax,QWORD PTR [rip+0x151b078]        # 3b1d0f8 <vtable for GameEffects::Effects::AdjustPlayerPreventHarvestResource+0xc1ab0>
    0x2602080: add    rax,0x10
    0x2602084: mov    QWORD PTR [rbx],rax
    0x2602087: pop    rbx
    0x2602088: ret
    */
    xp2::unimplemented(0x2602070);
}

} // namespace xp2::GameEffects::Effects
