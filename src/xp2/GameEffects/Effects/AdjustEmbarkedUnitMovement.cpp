#include "xp2/GameEffects/Effects/AdjustEmbarkedUnitMovement.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234b4e0
const char * AdjustEmbarkedUnitMovement::GetTypeName() {
    /* XP2 assembly
    0x234b4e0: lea    rax,[rip+0xb4c5cb]        # 2e97ab2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2382>
    0x234b4e7: ret
    */
    xp2::unimplemented(0x234b4e0);
}

// XP2 pending 0x234b4f0
void AdjustEmbarkedUnitMovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234b4f0: ret
    */
    xp2::unimplemented(0x234b4f0);
}

// XP2 pending 0x2431ac0
AdjustEmbarkedUnitMovement::~AdjustEmbarkedUnitMovement() {
    /* XP2 assembly
    0x2431ac0: push   rbx
    0x2431ac1: mov    rbx,rdi
    0x2431ac4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431ac9: mov    rdi,rbx
    0x2431acc: pop    rbx
    0x2431acd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431ac0);
}

// XP2 pending 0x2487470
AdjustEmbarkedUnitMovement::AdjustEmbarkedUnitMovement() {
    /* XP2 assembly
    0x2487470: push   rbx
    0x2487471: mov    rbx,rdi
    0x2487474: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2487479: mov    rax,QWORD PTR [rip+0x1697578]        # 3b1e9f8 <vtable for GameEffects::Effects::AdjustEmbarkedUnitMovement+0xe1870>
    0x2487480: add    rax,0x10
    0x2487484: mov    QWORD PTR [rbx],rax
    0x2487487: pop    rbx
    0x2487488: ret
    */
    xp2::unimplemented(0x2487470);
}

} // namespace xp2::GameEffects::Effects
