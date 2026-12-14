#include "xp2/GameEffects/Effects/AdjustWonderProduction.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x235cbb0
const char * AdjustWonderProduction::GetTypeName() {
    /* XP2 assembly
    0x235cbb0: lea    rax,[rip+0xb3cb1a]        # 2e996d1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3fa1>
    0x235cbb7: ret
    */
    xp2::unimplemented(0x235cbb0);
}

// XP2 pending 0x235cbc0
void AdjustWonderProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235cbc0: ret
    */
    xp2::unimplemented(0x235cbc0);
}

// XP2 pending 0x24338e0
AdjustWonderProduction::~AdjustWonderProduction() {
    /* XP2 assembly
    0x24338e0: push   rbx
    0x24338e1: mov    rbx,rdi
    0x24338e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24338e9: mov    rdi,rbx
    0x24338ec: pop    rbx
    0x24338ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24338e0);
}

// XP2 pending 0x24cdbc0
AdjustWonderProduction::AdjustWonderProduction() {
    /* XP2 assembly
    0x24cdbc0: push   rbx
    0x24cdbc1: mov    rbx,rdi
    0x24cdbc4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24cdbc9: mov    rax,QWORD PTR [rip+0x164de78]        # 3b1ba48 <vtable for GameEffects::Effects::AdjustWonderProduction+0xd67c0>
    0x24cdbd0: add    rax,0x10
    0x24cdbd4: mov    QWORD PTR [rbx],rax
    0x24cdbd7: pop    rbx
    0x24cdbd8: ret
    */
    xp2::unimplemented(0x24cdbc0);
}

} // namespace xp2::GameEffects::Effects
