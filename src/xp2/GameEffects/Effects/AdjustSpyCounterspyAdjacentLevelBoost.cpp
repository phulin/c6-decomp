#include "xp2/GameEffects/Effects/AdjustSpyCounterspyAdjacentLevelBoost.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d6c20
const char * AdjustSpyCounterspyAdjacentLevelBoost::GetTypeName() {
    /* XP2 assembly
    0x23d6c20: lea    rax,[rip+0xaccd99]        # 2ea39c0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe290>
    0x23d6c27: ret
    */
    xp2::unimplemented(0x23d6c20);
}

// XP2 pending 0x23d6c30
void AdjustSpyCounterspyAdjacentLevelBoost::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d6c30: ret
    */
    xp2::unimplemented(0x23d6c30);
}

// XP2 pending 0x2438320
AdjustSpyCounterspyAdjacentLevelBoost::~AdjustSpyCounterspyAdjacentLevelBoost() {
    /* XP2 assembly
    0x2438320: push   rbx
    0x2438321: mov    rbx,rdi
    0x2438324: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438329: mov    rdi,rbx
    0x243832c: pop    rbx
    0x243832d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438320);
}

// XP2 pending 0x260cd20
AdjustSpyCounterspyAdjacentLevelBoost::AdjustSpyCounterspyAdjacentLevelBoost() {
    /* XP2 assembly
    0x260cd20: push   rbx
    0x260cd21: mov    rbx,rdi
    0x260cd24: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x260cd29: mov    rax,QWORD PTR [rip+0x150b250]        # 3b17f80 <vtable for GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost+0xbb538>
    0x260cd30: add    rax,0x10
    0x260cd34: mov    QWORD PTR [rbx],rax
    0x260cd37: pop    rbx
    0x260cd38: ret
    */
    xp2::unimplemented(0x260cd20);
}

} // namespace xp2::GameEffects::Effects
