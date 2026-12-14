#include "xp2/GameEffects/Effects/AdjustFreeTechBoostWonderEra.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234c8c0
const char * AdjustFreeTechBoostWonderEra::GetTypeName() {
    /* XP2 assembly
    0x234c8c0: lea    rax,[rip+0xb4b3d3]        # 2e97c9a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x256a>
    0x234c8c7: ret
    */
    xp2::unimplemented(0x234c8c0);
}

// XP2 pending 0x234c8d0
void AdjustFreeTechBoostWonderEra::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234c8d0: ret
    */
    xp2::unimplemented(0x234c8d0);
}

// XP2 pending 0x2431d20
AdjustFreeTechBoostWonderEra::~AdjustFreeTechBoostWonderEra() {
    /* XP2 assembly
    0x2431d20: push   rbx
    0x2431d21: mov    rbx,rdi
    0x2431d24: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431d29: mov    rdi,rbx
    0x2431d2c: pop    rbx
    0x2431d2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431d20);
}

// XP2 pending 0x248bfe0
AdjustFreeTechBoostWonderEra::AdjustFreeTechBoostWonderEra() {
    /* XP2 assembly
    0x248bfe0: push   rbx
    0x248bfe1: mov    rbx,rdi
    0x248bfe4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x248bfe9: mov    rax,QWORD PTR [rip+0x1688780]        # 3b14770 <vtable for GameEffects::Effects::AdjustFreeTechBoostWonderEra+0xd6d48>
    0x248bff0: add    rax,0x10
    0x248bff4: mov    QWORD PTR [rbx],rax
    0x248bff7: pop    rbx
    0x248bff8: ret
    */
    xp2::unimplemented(0x248bfe0);
}

} // namespace xp2::GameEffects::Effects
