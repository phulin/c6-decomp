#include "xp2/GameEffects/Effects/AdjustDisableInfluence.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a4730
const char * AdjustDisableInfluence::GetTypeName() {
    /* XP2 assembly
    0x23a4730: lea    rax,[rip+0xaf99ab]        # 2e9e0e2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x89b2>
    0x23a4737: ret
    */
    xp2::unimplemented(0x23a4730);
}

// XP2 pending 0x23a4740
void AdjustDisableInfluence::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a4740: ret
    */
    xp2::unimplemented(0x23a4740);
}

// XP2 pending 0x2435d80
AdjustDisableInfluence::~AdjustDisableInfluence() {
    /* XP2 assembly
    0x2435d80: push   rbx
    0x2435d81: mov    rbx,rdi
    0x2435d84: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435d89: mov    rdi,rbx
    0x2435d8c: pop    rbx
    0x2435d8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435d80);
}

// XP2 pending 0x2580e70
AdjustDisableInfluence::AdjustDisableInfluence() {
    /* XP2 assembly
    0x2580e70: push   rbx
    0x2580e71: mov    rbx,rdi
    0x2580e74: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2580e79: mov    rax,QWORD PTR [rip+0x1586210]        # 3b07090 <vtable for GameEffects::Effects::AdjustDisableInfluence+0xb59f8>
    0x2580e80: add    rax,0x10
    0x2580e84: mov    QWORD PTR [rbx],rax
    0x2580e87: pop    rbx
    0x2580e88: ret
    */
    xp2::unimplemented(0x2580e70);
}

} // namespace xp2::GameEffects::Effects
