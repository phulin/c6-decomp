#include "xp2/GameEffects/Effects/AdjustDuplicateInfluenceTokenWhenTradeRouteTo.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234b400
const char * AdjustDuplicateInfluenceTokenWhenTradeRouteTo::GetTypeName() {
    /* XP2 assembly
    0x234b400: lea    rax,[rip+0xb4c66f]        # 2e97a76 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2346>
    0x234b407: ret
    */
    xp2::unimplemented(0x234b400);
}

// XP2 pending 0x234b410
void AdjustDuplicateInfluenceTokenWhenTradeRouteTo::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234b410: ret
    */
    xp2::unimplemented(0x234b410);
}

// XP2 pending 0x2431aa0
AdjustDuplicateInfluenceTokenWhenTradeRouteTo::~AdjustDuplicateInfluenceTokenWhenTradeRouteTo() {
    /* XP2 assembly
    0x2431aa0: push   rbx
    0x2431aa1: mov    rbx,rdi
    0x2431aa4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431aa9: mov    rdi,rbx
    0x2431aac: pop    rbx
    0x2431aad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431aa0);
}

// XP2 pending 0x2486f10
AdjustDuplicateInfluenceTokenWhenTradeRouteTo::AdjustDuplicateInfluenceTokenWhenTradeRouteTo() {
    /* XP2 assembly
    0x2486f10: push   rbx
    0x2486f11: mov    rbx,rdi
    0x2486f14: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2486f19: mov    rax,QWORD PTR [rip+0x169af88]        # 3b21ea8 <vtable for GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo+0xe4dc0>
    0x2486f20: add    rax,0x10
    0x2486f24: mov    QWORD PTR [rbx],rax
    0x2486f27: pop    rbx
    0x2486f28: ret
    */
    xp2::unimplemented(0x2486f10);
}

} // namespace xp2::GameEffects::Effects
