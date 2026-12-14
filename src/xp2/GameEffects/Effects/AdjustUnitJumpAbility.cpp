#include "xp2/GameEffects/Effects/AdjustUnitJumpAbility.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d8210
const char * AdjustUnitJumpAbility::GetTypeName() {
    /* XP2 assembly
    0x23d8210: lea    rax,[rip+0xacbba1]        # 2ea3db8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe688>
    0x23d8217: ret
    */
    xp2::unimplemented(0x23d8210);
}

// XP2 pending 0x23d8220
void AdjustUnitJumpAbility::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d8220: ret
    */
    xp2::unimplemented(0x23d8220);
}

// XP2 pending 0x2438610
AdjustUnitJumpAbility::~AdjustUnitJumpAbility() {
    /* XP2 assembly
    0x2438610: push   rbx
    0x2438611: mov    rbx,rdi
    0x2438614: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438619: mov    rdi,rbx
    0x243861c: pop    rbx
    0x243861d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438610);
}

// XP2 pending 0x2614360
AdjustUnitJumpAbility::AdjustUnitJumpAbility() {
    /* XP2 assembly
    0x2614360: push   rbx
    0x2614361: mov    rbx,rdi
    0x2614364: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2614369: mov    rax,QWORD PTR [rip+0x14f3620]        # 3b07990 <vtable for GameEffects::Effects::AdjustUnitJumpAbility+0xaa188>
    0x2614370: add    rax,0x10
    0x2614374: mov    QWORD PTR [rbx],rax
    0x2614377: pop    rbx
    0x2614378: ret
    */
    xp2::unimplemented(0x2614360);
}

} // namespace xp2::GameEffects::Effects
