#include "xp2/GameEffects/Effects/AdjustUnitAdvancedPillaging.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2355260
const char * AdjustUnitAdvancedPillaging::GetTypeName() {
    /* XP2 assembly
    0x2355260: lea    rax,[rip+0xb4377e]        # 2e989e5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x32b5>
    0x2355267: ret
    */
    xp2::unimplemented(0x2355260);
}

// XP2 pending 0x2355270
void AdjustUnitAdvancedPillaging::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2355270: ret
    */
    xp2::unimplemented(0x2355270);
}

// XP2 pending 0x2432b70
AdjustUnitAdvancedPillaging::~AdjustUnitAdvancedPillaging() {
    /* XP2 assembly
    0x2432b70: push   rbx
    0x2432b71: mov    rbx,rdi
    0x2432b74: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432b79: mov    rdi,rbx
    0x2432b7c: pop    rbx
    0x2432b7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432b70);
}

// XP2 pending 0x24b0120
AdjustUnitAdvancedPillaging::AdjustUnitAdvancedPillaging() {
    /* XP2 assembly
    0x24b0120: push   rbx
    0x24b0121: mov    rbx,rdi
    0x24b0124: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b0129: mov    rax,QWORD PTR [rip+0x1662550]        # 3b12680 <vtable for GameEffects::Effects::AdjustUnitAdvancedPillaging+0xd0ae8>
    0x24b0130: add    rax,0x10
    0x24b0134: mov    QWORD PTR [rbx],rax
    0x24b0137: pop    rbx
    0x24b0138: ret
    */
    xp2::unimplemented(0x24b0120);
}

} // namespace xp2::GameEffects::Effects
