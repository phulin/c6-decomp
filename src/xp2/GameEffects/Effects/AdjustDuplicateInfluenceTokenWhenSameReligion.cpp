#include "xp2/GameEffects/Effects/AdjustDuplicateInfluenceTokenWhenSameReligion.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a4f60
const char * AdjustDuplicateInfluenceTokenWhenSameReligion::GetTypeName() {
    /* XP2 assembly
    0x23a4f60: lea    rax,[rip+0xaf91e9]        # 2e9e150 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8a20>
    0x23a4f67: ret
    */
    xp2::unimplemented(0x23a4f60);
}

// XP2 pending 0x23a4f70
void AdjustDuplicateInfluenceTokenWhenSameReligion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a4f70: ret
    */
    xp2::unimplemented(0x23a4f70);
}

// XP2 pending 0x2435e50
AdjustDuplicateInfluenceTokenWhenSameReligion::~AdjustDuplicateInfluenceTokenWhenSameReligion() {
    /* XP2 assembly
    0x2435e50: push   rbx
    0x2435e51: mov    rbx,rdi
    0x2435e54: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435e59: mov    rdi,rbx
    0x2435e5c: pop    rbx
    0x2435e5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435e50);
}

// XP2 pending 0x2582a10
AdjustDuplicateInfluenceTokenWhenSameReligion::AdjustDuplicateInfluenceTokenWhenSameReligion() {
    /* XP2 assembly
    0x2582a10: push   rbx
    0x2582a11: mov    rbx,rdi
    0x2582a14: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2582a19: mov    rax,QWORD PTR [rip+0x158fcb8]        # 3b126d8 <vtable for GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion+0xc0d20>
    0x2582a20: add    rax,0x10
    0x2582a24: mov    QWORD PTR [rbx],rax
    0x2582a27: pop    rbx
    0x2582a28: ret
    */
    xp2::unimplemented(0x2582a10);
}

} // namespace xp2::GameEffects::Effects
