#include "xp2/GameEffects/Effects/AdjustPlayerJointWarExperience.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234f180
const char * AdjustPlayerJointWarExperience::GetTypeName() {
    /* XP2 assembly
    0x234f180: lea    rax,[rip+0xb48f48]        # 2e980cf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x299f>
    0x234f187: ret
    */
    xp2::unimplemented(0x234f180);
}

// XP2 pending 0x234f190
void AdjustPlayerJointWarExperience::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234f190: ret
    */
    xp2::unimplemented(0x234f190);
}

// XP2 pending 0x2432190
AdjustPlayerJointWarExperience::~AdjustPlayerJointWarExperience() {
    /* XP2 assembly
    0x2432190: push   rbx
    0x2432191: mov    rbx,rdi
    0x2432194: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432199: mov    rdi,rbx
    0x243219c: pop    rbx
    0x243219d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432190);
}

// XP2 pending 0x2497820
AdjustPlayerJointWarExperience::AdjustPlayerJointWarExperience() {
    /* XP2 assembly
    0x2497820: push   rbx
    0x2497821: mov    rbx,rdi
    0x2497824: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2497829: mov    rax,QWORD PTR [rip+0x168a0c0]        # 3b218f0 <vtable for GameEffects::Effects::AdjustPlayerJointWarExperience+0xe2978>
    0x2497830: add    rax,0x10
    0x2497834: mov    QWORD PTR [rbx],rax
    0x2497837: pop    rbx
    0x2497838: ret
    */
    xp2::unimplemented(0x2497820);
}

} // namespace xp2::GameEffects::Effects
