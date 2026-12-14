#include "xp2/GameEffects/Effects/AdjustUnitAttackAndMove.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2355330
const char * AdjustUnitAttackAndMove::GetTypeName() {
    /* XP2 assembly
    0x2355330: lea    rax,[rip+0xb436e9]        # 2e98a20 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x32f0>
    0x2355337: ret
    */
    xp2::unimplemented(0x2355330);
}

// XP2 pending 0x2355340
void AdjustUnitAttackAndMove::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2355340: ret
    */
    xp2::unimplemented(0x2355340);
}

// XP2 pending 0x2432b90
AdjustUnitAttackAndMove::~AdjustUnitAttackAndMove() {
    /* XP2 assembly
    0x2432b90: push   rbx
    0x2432b91: mov    rbx,rdi
    0x2432b94: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432b99: mov    rdi,rbx
    0x2432b9c: pop    rbx
    0x2432b9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432b90);
}

// XP2 pending 0x24b0680
AdjustUnitAttackAndMove::AdjustUnitAttackAndMove() {
    /* XP2 assembly
    0x24b0680: push   rbx
    0x24b0681: mov    rbx,rdi
    0x24b0684: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b0689: mov    rax,QWORD PTR [rip+0x1664fb8]        # 3b15648 <vtable for GameEffects::Effects::AdjustUnitAttackAndMove+0xd3a10>
    0x24b0690: add    rax,0x10
    0x24b0694: mov    QWORD PTR [rbx],rax
    0x24b0697: pop    rbx
    0x24b0698: ret
    */
    xp2::unimplemented(0x24b0680);
}

} // namespace xp2::GameEffects::Effects
