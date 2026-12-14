#include "xp2/GameEffects/Effects/AdjustRandomEventModifiedDamageOpposingPlayer.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d62b0
const char * AdjustRandomEventModifiedDamageOpposingPlayer::GetTypeName() {
    /* XP2 assembly
    0x23d62b0: lea    rax,[rip+0xacd57a]        # 2ea3831 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe101>
    0x23d62b7: ret
    */
    xp2::unimplemented(0x23d62b0);
}

// XP2 pending 0x23d62c0
void AdjustRandomEventModifiedDamageOpposingPlayer::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d62c0: ret
    */
    xp2::unimplemented(0x23d62c0);
}

// XP2 pending 0x2438200
AdjustRandomEventModifiedDamageOpposingPlayer::~AdjustRandomEventModifiedDamageOpposingPlayer() {
    /* XP2 assembly
    0x2438200: push   rbx
    0x2438201: mov    rbx,rdi
    0x2438204: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438209: mov    rdi,rbx
    0x243820c: pop    rbx
    0x243820d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438200);
}

// XP2 pending 0x2609cc0
AdjustRandomEventModifiedDamageOpposingPlayer::AdjustRandomEventModifiedDamageOpposingPlayer() {
    /* XP2 assembly
    0x2609cc0: push   rbx
    0x2609cc1: mov    rbx,rdi
    0x2609cc4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2609cc9: mov    rax,QWORD PTR [rip+0x1517d18]        # 3b219e8 <vtable for GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer+0xc5540>
    0x2609cd0: add    rax,0x10
    0x2609cd4: mov    QWORD PTR [rbx],rax
    0x2609cd7: pop    rbx
    0x2609cd8: ret
    */
    xp2::unimplemented(0x2609cc0);
}

} // namespace xp2::GameEffects::Effects
