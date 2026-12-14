#include "xp2/GameEffects/Effects/AdjustCityRequiredPower.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23cf2a0
const char * AdjustCityRequiredPower::GetTypeName() {
    /* XP2 assembly
    0x23cf2a0: lea    rax,[rip+0xad310a]        # 2ea23b1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcc81>
    0x23cf2a7: ret
    */
    xp2::unimplemented(0x23cf2a0);
}

// XP2 pending 0x23cf2b0
void AdjustCityRequiredPower::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cf2b0: ret
    */
    xp2::unimplemented(0x23cf2b0);
}

// XP2 pending 0x2437730
AdjustCityRequiredPower::~AdjustCityRequiredPower() {
    /* XP2 assembly
    0x2437730: push   rbx
    0x2437731: mov    rbx,rdi
    0x2437734: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437739: mov    rdi,rbx
    0x243773c: pop    rbx
    0x243773d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437730);
}

// XP2 pending 0x25ed500
AdjustCityRequiredPower::AdjustCityRequiredPower() {
    /* XP2 assembly
    0x25ed500: push   rbx
    0x25ed501: mov    rbx,rdi
    0x25ed504: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25ed509: mov    rax,QWORD PTR [rip+0x15239c8]        # 3b10ed8 <vtable for GameEffects::Effects::AdjustCityRequiredPower+0xb7ec0>
    0x25ed510: add    rax,0x10
    0x25ed514: mov    QWORD PTR [rbx],rax
    0x25ed517: pop    rbx
    0x25ed518: ret
    */
    xp2::unimplemented(0x25ed500);
}

} // namespace xp2::GameEffects::Effects
