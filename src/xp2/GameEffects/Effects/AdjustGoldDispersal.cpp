#include "xp2/GameEffects/Effects/AdjustGoldDispersal.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234cd20
const char * AdjustGoldDispersal::GetTypeName() {
    /* XP2 assembly
    0x234cd20: lea    rax,[rip+0xb4affa]        # 2e97d21 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x25f1>
    0x234cd27: ret
    */
    xp2::unimplemented(0x234cd20);
}

// XP2 pending 0x234cd30
void AdjustGoldDispersal::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234cd30: ret
    */
    xp2::unimplemented(0x234cd30);
}

// XP2 pending 0x2431da0
AdjustGoldDispersal::~AdjustGoldDispersal() {
    /* XP2 assembly
    0x2431da0: push   rbx
    0x2431da1: mov    rbx,rdi
    0x2431da4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431da9: mov    rdi,rbx
    0x2431dac: pop    rbx
    0x2431dad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431da0);
}

// XP2 pending 0x248d580
AdjustGoldDispersal::AdjustGoldDispersal() {
    /* XP2 assembly
    0x248d580: push   rbx
    0x248d581: mov    rbx,rdi
    0x248d584: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x248d589: mov    rax,QWORD PTR [rip+0x1687e88]        # 3b15418 <vtable for GameEffects::Effects::AdjustGoldDispersal+0xd7750>
    0x248d590: add    rax,0x10
    0x248d594: mov    QWORD PTR [rbx],rax
    0x248d597: pop    rbx
    0x248d598: ret
    */
    xp2::unimplemented(0x248d580);
}

} // namespace xp2::GameEffects::Effects
