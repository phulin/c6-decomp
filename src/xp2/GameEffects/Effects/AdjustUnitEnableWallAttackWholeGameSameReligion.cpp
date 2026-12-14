#include "xp2/GameEffects/Effects/AdjustUnitEnableWallAttackWholeGameSameReligion.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2356ef0
const char * AdjustUnitEnableWallAttackWholeGameSameReligion::GetTypeName() {
    /* XP2 assembly
    0x2356ef0: lea    rax,[rip+0xb41d35]        # 2e98c2c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x34fc>
    0x2356ef7: ret
    */
    xp2::unimplemented(0x2356ef0);
}

// XP2 pending 0x2356f00
void AdjustUnitEnableWallAttackWholeGameSameReligion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2356f00: ret
    */
    xp2::unimplemented(0x2356f00);
}

// XP2 pending 0x2432e20
AdjustUnitEnableWallAttackWholeGameSameReligion::~AdjustUnitEnableWallAttackWholeGameSameReligion() {
    /* XP2 assembly
    0x2432e20: push   rbx
    0x2432e21: mov    rbx,rdi
    0x2432e24: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432e29: mov    rdi,rbx
    0x2432e2c: pop    rbx
    0x2432e2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432e20);
}

// XP2 pending 0x24b5cb0
AdjustUnitEnableWallAttackWholeGameSameReligion::AdjustUnitEnableWallAttackWholeGameSameReligion() {
    /* XP2 assembly
    0x24b5cb0: push   rbx
    0x24b5cb1: mov    rbx,rdi
    0x24b5cb4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24b5cb9: mov    rax,QWORD PTR [rip+0x165b098]        # 3b10d58 <vtable for GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion+0xce720>
    0x24b5cc0: add    rax,0x10
    0x24b5cc4: mov    QWORD PTR [rbx],rax
    0x24b5cc7: pop    rbx
    0x24b5cc8: ret
    */
    xp2::unimplemented(0x24b5cb0);
}

} // namespace xp2::GameEffects::Effects
