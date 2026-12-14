#include "xp2/GameEffects/Effects/AddDiploYieldModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a1130
const char * AddDiploYieldModifier::GetTypeName() {
    /* XP2 assembly
    0x23a1130: lea    rax,[rip+0xafcadf]        # 2e9dc16 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x84e6>
    0x23a1137: ret
    */
    xp2::unimplemented(0x23a1130);
}

// XP2 pending 0x23a1140
void AddDiploYieldModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a1140: ret
    */
    xp2::unimplemented(0x23a1140);
}

// XP2 pending 0x24357b0
AddDiploYieldModifier::~AddDiploYieldModifier() {
    /* XP2 assembly
    0x24357b0: push   rbx
    0x24357b1: mov    rbx,rdi
    0x24357b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24357b9: mov    rdi,rbx
    0x24357bc: pop    rbx
    0x24357bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24357b0);
}

// XP2 pending 0x2572c10
AddDiploYieldModifier::AddDiploYieldModifier() {
    /* XP2 assembly
    0x2572c10: push   rbx
    0x2572c11: mov    rbx,rdi
    0x2572c14: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2572c19: mov    rax,QWORD PTR [rip+0x1593770]        # 3b06390 <vtable for GameEffects::Effects::AddDiploYieldModifier+0xb66f8>
    0x2572c20: add    rax,0x10
    0x2572c24: mov    QWORD PTR [rbx],rax
    0x2572c27: pop    rbx
    0x2572c28: ret
    */
    xp2::unimplemented(0x2572c10);
}

} // namespace xp2::GameEffects::Effects
