#include "xp2/GameEffects/Effects/AdjustCityHappinessGreatPerson.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2346cd0
const char * AdjustCityHappinessGreatPerson::GetTypeName() {
    /* XP2 assembly
    0x2346cd0: lea    rax,[rip+0xb50710]        # 2e973e7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1cb7>
    0x2346cd7: ret
    */
    xp2::unimplemented(0x2346cd0);
}

// XP2 pending 0x2346ce0
void AdjustCityHappinessGreatPerson::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2346ce0: ret
    */
    xp2::unimplemented(0x2346ce0);
}

// XP2 pending 0x24312e0
AdjustCityHappinessGreatPerson::~AdjustCityHappinessGreatPerson() {
    /* XP2 assembly
    0x24312e0: push   rbx
    0x24312e1: mov    rbx,rdi
    0x24312e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24312e9: mov    rdi,rbx
    0x24312ec: pop    rbx
    0x24312ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24312e0);
}

// XP2 pending 0x2473d10
AdjustCityHappinessGreatPerson::AdjustCityHappinessGreatPerson() {
    /* XP2 assembly
    0x2473d10: push   rbx
    0x2473d11: mov    rbx,rdi
    0x2473d14: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2473d19: mov    rax,QWORD PTR [rip+0x169f340]        # 3b13060 <vtable for GameEffects::Effects::AdjustCityHappinessGreatPerson+0xd8288>
    0x2473d20: add    rax,0x10
    0x2473d24: mov    QWORD PTR [rbx],rax
    0x2473d27: pop    rbx
    0x2473d28: ret
    */
    xp2::unimplemented(0x2473d10);
}

} // namespace xp2::GameEffects::Effects
