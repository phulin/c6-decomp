#include "xp2/GameEffects/Effects/AdjustDistrictAttackRange.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23cfe00
const char * AdjustDistrictAttackRange::GetTypeName() {
    /* XP2 assembly
    0x23cfe00: lea    rax,[rip+0xad27eb]        # 2ea25f2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcec2>
    0x23cfe07: ret
    */
    xp2::unimplemented(0x23cfe00);
}

// XP2 pending 0x23cfe10
void AdjustDistrictAttackRange::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cfe10: ret
    */
    xp2::unimplemented(0x23cfe10);
}

// XP2 pending 0x2437870
AdjustDistrictAttackRange::~AdjustDistrictAttackRange() {
    /* XP2 assembly
    0x2437870: push   rbx
    0x2437871: mov    rbx,rdi
    0x2437874: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437879: mov    rdi,rbx
    0x243787c: pop    rbx
    0x243787d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437870);
}

// XP2 pending 0x25f0ac0
AdjustDistrictAttackRange::AdjustDistrictAttackRange() {
    /* XP2 assembly
    0x25f0ac0: push   rbx
    0x25f0ac1: mov    rbx,rdi
    0x25f0ac4: call   1f9d890 <GameEffects::Effects::DistrictEffect::DistrictEffect()@plt>
    0x25f0ac9: mov    rax,QWORD PTR [rip+0x1530298]        # 3b20d68 <vtable for GameEffects::Effects::AdjustDistrictAttackRange+0xc7720>
    0x25f0ad0: add    rax,0x10
    0x25f0ad4: mov    QWORD PTR [rbx],rax
    0x25f0ad7: pop    rbx
    0x25f0ad8: ret
    */
    xp2::unimplemented(0x25f0ac0);
}

} // namespace xp2::GameEffects::Effects
