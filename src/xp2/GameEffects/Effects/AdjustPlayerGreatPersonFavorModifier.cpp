#include "xp2/GameEffects/Effects/AdjustPlayerGreatPersonFavorModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d3b50
const char * AdjustPlayerGreatPersonFavorModifier::GetTypeName() {
    /* XP2 assembly
    0x23d3b50: lea    rax,[rip+0xacf652]        # 2ea31a9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xda79>
    0x23d3b57: ret
    */
    xp2::unimplemented(0x23d3b50);
}

// XP2 pending 0x23d3b60
void AdjustPlayerGreatPersonFavorModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d3b60: ret
    */
    xp2::unimplemented(0x23d3b60);
}

// XP2 pending 0x2437e60
AdjustPlayerGreatPersonFavorModifier::~AdjustPlayerGreatPersonFavorModifier() {
    /* XP2 assembly
    0x2437e60: push   rbx
    0x2437e61: mov    rbx,rdi
    0x2437e64: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437e69: mov    rdi,rbx
    0x2437e6c: pop    rbx
    0x2437e6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437e60);
}

// XP2 pending 0x2600030
AdjustPlayerGreatPersonFavorModifier::AdjustPlayerGreatPersonFavorModifier() {
    /* XP2 assembly
    0x2600030: push   rbx
    0x2600031: mov    rbx,rdi
    0x2600034: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2600039: mov    rax,QWORD PTR [rip+0x150b2a8]        # 3b0b2e8 <vtable for GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier+0xb0060>
    0x2600040: add    rax,0x10
    0x2600044: mov    QWORD PTR [rbx],rax
    0x2600047: pop    rbx
    0x2600048: ret
    */
    xp2::unimplemented(0x2600030);
}

} // namespace xp2::GameEffects::Effects
