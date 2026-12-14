#include "xp2/GameEffects/Effects/AdjustFreeCivicBoostWonderEra.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234c6e0
const char * AdjustFreeCivicBoostWonderEra::GetTypeName() {
    /* XP2 assembly
    0x234c6e0: lea    rax,[rip+0xb4b54f]        # 2e97c36 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2506>
    0x234c6e7: ret
    */
    xp2::unimplemented(0x234c6e0);
}

// XP2 pending 0x234c6f0
void AdjustFreeCivicBoostWonderEra::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234c6f0: ret
    */
    xp2::unimplemented(0x234c6f0);
}

// XP2 pending 0x2431ce0
AdjustFreeCivicBoostWonderEra::~AdjustFreeCivicBoostWonderEra() {
    /* XP2 assembly
    0x2431ce0: push   rbx
    0x2431ce1: mov    rbx,rdi
    0x2431ce4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431ce9: mov    rdi,rbx
    0x2431cec: pop    rbx
    0x2431ced: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431ce0);
}

// XP2 pending 0x248b520
AdjustFreeCivicBoostWonderEra::AdjustFreeCivicBoostWonderEra() {
    /* XP2 assembly
    0x248b520: push   rbx
    0x248b521: mov    rbx,rdi
    0x248b524: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x248b529: mov    rax,QWORD PTR [rip+0x1684bb8]        # 3b100e8 <vtable for GameEffects::Effects::AdjustFreeCivicBoostWonderEra+0xd2800>
    0x248b530: add    rax,0x10
    0x248b534: mov    QWORD PTR [rbx],rax
    0x248b537: pop    rbx
    0x248b538: ret
    */
    xp2::unimplemented(0x248b520);
}

} // namespace xp2::GameEffects::Effects
