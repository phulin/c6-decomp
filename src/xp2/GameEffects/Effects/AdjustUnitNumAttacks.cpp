#include "xp2/GameEffects/Effects/AdjustUnitNumAttacks.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2359de0
const char * AdjustUnitNumAttacks::GetTypeName() {
    /* XP2 assembly
    0x2359de0: lea    rax,[rip+0xb3f4d3]        # 2e992ba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3b8a>
    0x2359de7: ret
    */
    xp2::unimplemented(0x2359de0);
}

// XP2 pending 0x2359df0
void AdjustUnitNumAttacks::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2359df0: ret
    */
    xp2::unimplemented(0x2359df0);
}

// XP2 pending 0x2433450
AdjustUnitNumAttacks::~AdjustUnitNumAttacks() {
    /* XP2 assembly
    0x2433450: push   rbx
    0x2433451: mov    rbx,rdi
    0x2433454: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433459: mov    rdi,rbx
    0x243345c: pop    rbx
    0x243345d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433450);
}

// XP2 pending 0x24c3e80
AdjustUnitNumAttacks::AdjustUnitNumAttacks() {
    /* XP2 assembly
    0x24c3e80: push   rbx
    0x24c3e81: mov    rbx,rdi
    0x24c3e84: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c3e89: mov    rax,QWORD PTR [rip+0x164c978]        # 3b10808 <vtable for GameEffects::Effects::AdjustUnitNumAttacks+0xcc790>
    0x24c3e90: add    rax,0x10
    0x24c3e94: mov    QWORD PTR [rbx],rax
    0x24c3e97: pop    rbx
    0x24c3e98: ret
    */
    xp2::unimplemented(0x24c3e80);
}

} // namespace xp2::GameEffects::Effects
