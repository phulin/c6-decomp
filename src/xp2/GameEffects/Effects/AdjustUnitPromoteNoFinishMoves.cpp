#include "xp2/GameEffects/Effects/AdjustUnitPromoteNoFinishMoves.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x235a840
const char * AdjustUnitPromoteNoFinishMoves::GetTypeName() {
    /* XP2 assembly
    0x235a840: lea    rax,[rip+0xb3eb1f]        # 2e99366 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3c36>
    0x235a847: ret
    */
    xp2::unimplemented(0x235a840);
}

// XP2 pending 0x235a850
void AdjustUnitPromoteNoFinishMoves::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235a850: ret
    */
    xp2::unimplemented(0x235a850);
}

// XP2 pending 0x2433570
AdjustUnitPromoteNoFinishMoves::~AdjustUnitPromoteNoFinishMoves() {
    /* XP2 assembly
    0x2433570: push   rbx
    0x2433571: mov    rbx,rdi
    0x2433574: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433579: mov    rdi,rbx
    0x243357c: pop    rbx
    0x243357d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433570);
}

// XP2 pending 0x24c5f50
AdjustUnitPromoteNoFinishMoves::AdjustUnitPromoteNoFinishMoves() {
    /* XP2 assembly
    0x24c5f50: push   rbx
    0x24c5f51: mov    rbx,rdi
    0x24c5f54: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c5f59: mov    rax,QWORD PTR [rip+0x164c8a8]        # 3b12808 <vtable for GameEffects::Effects::AdjustUnitPromoteNoFinishMoves+0xce3e0>
    0x24c5f60: add    rax,0x10
    0x24c5f64: mov    QWORD PTR [rbx],rax
    0x24c5f67: pop    rbx
    0x24c5f68: ret
    */
    xp2::unimplemented(0x24c5f50);
}

} // namespace xp2::GameEffects::Effects
