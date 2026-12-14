#include "xp2/GameEffects/Effects/AdjustTourismBombRange.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d7360
const char * AdjustTourismBombRange::GetTypeName() {
    /* XP2 assembly
    0x23d7360: lea    rax,[rip+0xacc7b3]        # 2ea3b1a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe3ea>
    0x23d7367: ret
    */
    xp2::unimplemented(0x23d7360);
}

// XP2 pending 0x23d7370
void AdjustTourismBombRange::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d7370: ret
    */
    xp2::unimplemented(0x23d7370);
}

// XP2 pending 0x2438400
AdjustTourismBombRange::~AdjustTourismBombRange() {
    /* XP2 assembly
    0x2438400: push   rbx
    0x2438401: mov    rbx,rdi
    0x2438404: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438409: mov    rdi,rbx
    0x243840c: pop    rbx
    0x243840d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438400);
}

// XP2 pending 0x260f2c0
AdjustTourismBombRange::AdjustTourismBombRange() {
    /* XP2 assembly
    0x260f2c0: push   rbx
    0x260f2c1: mov    rbx,rdi
    0x260f2c4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x260f2c9: mov    rax,QWORD PTR [rip+0x1503e20]        # 3b130f0 <vtable for GameEffects::Effects::AdjustTourismBombRange+0xb6248>
    0x260f2d0: add    rax,0x10
    0x260f2d4: mov    QWORD PTR [rbx],rax
    0x260f2d7: pop    rbx
    0x260f2d8: ret
    */
    xp2::unimplemented(0x260f2c0);
}

} // namespace xp2::GameEffects::Effects
