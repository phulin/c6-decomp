#include "xp2/GameEffects/Effects/AdjustTourismBombValueImprovement.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d74d0
const char * AdjustTourismBombValueImprovement::GetTypeName() {
    /* XP2 assembly
    0x23d74d0: lea    rax,[rip+0xacc669]        # 2ea3b40 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe410>
    0x23d74d7: ret
    */
    xp2::unimplemented(0x23d74d0);
}

// XP2 pending 0x23d74e0
void AdjustTourismBombValueImprovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d74e0: ret
    */
    xp2::unimplemented(0x23d74e0);
}

// XP2 pending 0x2438420
AdjustTourismBombValueImprovement::~AdjustTourismBombValueImprovement() {
    /* XP2 assembly
    0x2438420: push   rbx
    0x2438421: mov    rbx,rdi
    0x2438424: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438429: mov    rdi,rbx
    0x243842c: pop    rbx
    0x243842d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438420);
}

// XP2 pending 0x260f820
AdjustTourismBombValueImprovement::AdjustTourismBombValueImprovement() {
    /* XP2 assembly
    0x260f820: push   rbx
    0x260f821: mov    rbx,rdi
    0x260f824: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x260f829: mov    rax,QWORD PTR [rip+0x14f6640]        # 3b05e70 <vtable for GameEffects::Effects::AdjustTourismBombValueImprovement+0xa8f28>
    0x260f830: add    rax,0x10
    0x260f834: mov    QWORD PTR [rbx],rax
    0x260f837: pop    rbx
    0x260f838: ret
    */
    xp2::unimplemented(0x260f820);
}

} // namespace xp2::GameEffects::Effects
