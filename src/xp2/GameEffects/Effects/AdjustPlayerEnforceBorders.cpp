#include "xp2/GameEffects/Effects/AdjustPlayerEnforceBorders.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234e5b0
const char * AdjustPlayerEnforceBorders::GetTypeName() {
    /* XP2 assembly
    0x234e5b0: lea    rax,[rip+0xb49980]        # 2e97f37 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2807>
    0x234e5b7: ret
    */
    xp2::unimplemented(0x234e5b0);
}

// XP2 pending 0x234e5c0
void AdjustPlayerEnforceBorders::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234e5c0: ret
    */
    xp2::unimplemented(0x234e5c0);
}

// XP2 pending 0x2432040
AdjustPlayerEnforceBorders::~AdjustPlayerEnforceBorders() {
    /* XP2 assembly
    0x2432040: push   rbx
    0x2432041: mov    rbx,rdi
    0x2432044: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432049: mov    rdi,rbx
    0x243204c: pop    rbx
    0x243204d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432040);
}

// XP2 pending 0x24946e0
AdjustPlayerEnforceBorders::AdjustPlayerEnforceBorders() {
    /* XP2 assembly
    0x24946e0: push   rbx
    0x24946e1: mov    rbx,rdi
    0x24946e4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24946e9: mov    rax,QWORD PTR [rip+0x1677338]        # 3b0ba28 <vtable for GameEffects::Effects::AdjustPlayerEnforceBorders+0xcd050>
    0x24946f0: add    rax,0x10
    0x24946f4: mov    QWORD PTR [rbx],rax
    0x24946f7: pop    rbx
    0x24946f8: ret
    */
    xp2::unimplemented(0x24946e0);
}

} // namespace xp2::GameEffects::Effects
