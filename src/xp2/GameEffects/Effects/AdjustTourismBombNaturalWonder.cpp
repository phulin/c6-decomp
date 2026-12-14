#include "xp2/GameEffects/Effects/AdjustTourismBombNaturalWonder.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d7280
const char * AdjustTourismBombNaturalWonder::GetTypeName() {
    /* XP2 assembly
    0x23d7280: lea    rax,[rip+0xacc864]        # 2ea3aeb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe3bb>
    0x23d7287: ret
    */
    xp2::unimplemented(0x23d7280);
}

// XP2 pending 0x23d7290
void AdjustTourismBombNaturalWonder::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d7290: ret
    */
    xp2::unimplemented(0x23d7290);
}

// XP2 pending 0x24383e0
AdjustTourismBombNaturalWonder::~AdjustTourismBombNaturalWonder() {
    /* XP2 assembly
    0x24383e0: push   rbx
    0x24383e1: mov    rbx,rdi
    0x24383e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24383e9: mov    rdi,rbx
    0x24383ec: pop    rbx
    0x24383ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24383e0);
}

// XP2 pending 0x260ed60
AdjustTourismBombNaturalWonder::AdjustTourismBombNaturalWonder() {
    /* XP2 assembly
    0x260ed60: push   rbx
    0x260ed61: mov    rbx,rdi
    0x260ed64: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x260ed69: mov    rax,QWORD PTR [rip+0x15057b0]        # 3b14520 <vtable for GameEffects::Effects::AdjustTourismBombNaturalWonder+0xb7718>
    0x260ed70: add    rax,0x10
    0x260ed74: mov    QWORD PTR [rbx],rax
    0x260ed77: pop    rbx
    0x260ed78: ret
    */
    xp2::unimplemented(0x260ed60);
}

} // namespace xp2::GameEffects::Effects
