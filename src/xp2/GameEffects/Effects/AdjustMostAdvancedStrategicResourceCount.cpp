#include "xp2/GameEffects/Effects/AdjustMostAdvancedStrategicResourceCount.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d1eb0
const char * AdjustMostAdvancedStrategicResourceCount::GetTypeName() {
    /* XP2 assembly
    0x23d1eb0: lea    rax,[rip+0xad0e6c]        # 2ea2d23 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd5f3>
    0x23d1eb7: ret
    */
    xp2::unimplemented(0x23d1eb0);
}

// XP2 pending 0x23d1ec0
void AdjustMostAdvancedStrategicResourceCount::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d1ec0: ret
    */
    xp2::unimplemented(0x23d1ec0);
}

// XP2 pending 0x2437b80
AdjustMostAdvancedStrategicResourceCount::~AdjustMostAdvancedStrategicResourceCount() {
    /* XP2 assembly
    0x2437b80: push   rbx
    0x2437b81: mov    rbx,rdi
    0x2437b84: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437b89: mov    rdi,rbx
    0x2437b8c: pop    rbx
    0x2437b8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437b80);
}

// XP2 pending 0x25f8950
AdjustMostAdvancedStrategicResourceCount::AdjustMostAdvancedStrategicResourceCount() {
    /* XP2 assembly
    0x25f8950: push   rbx
    0x25f8951: mov    rbx,rdi
    0x25f8954: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25f8959: mov    rax,QWORD PTR [rip+0x151e398]        # 3b16cf8 <vtable for GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount+0xbc850>
    0x25f8960: add    rax,0x10
    0x25f8964: mov    QWORD PTR [rbx],rax
    0x25f8967: pop    rbx
    0x25f8968: ret
    */
    xp2::unimplemented(0x25f8950);
}

} // namespace xp2::GameEffects::Effects
