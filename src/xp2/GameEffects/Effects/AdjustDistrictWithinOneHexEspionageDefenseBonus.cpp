#include "xp2/GameEffects/Effects/AdjustDistrictWithinOneHexEspionageDefenseBonus.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234add0
const char * AdjustDistrictWithinOneHexEspionageDefenseBonus::GetTypeName() {
    /* XP2 assembly
    0x234add0: lea    rax,[rip+0xb4cc08]        # 2e979df <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x22af>
    0x234add7: ret
    */
    xp2::unimplemented(0x234add0);
}

// XP2 pending 0x234ade0
void AdjustDistrictWithinOneHexEspionageDefenseBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234ade0: ret
    */
    xp2::unimplemented(0x234ade0);
}

// XP2 pending 0x24319e0
AdjustDistrictWithinOneHexEspionageDefenseBonus::~AdjustDistrictWithinOneHexEspionageDefenseBonus() {
    /* XP2 assembly
    0x24319e0: push   rbx
    0x24319e1: mov    rbx,rdi
    0x24319e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24319e9: mov    rdi,rbx
    0x24319ec: pop    rbx
    0x24319ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24319e0);
}

// XP2 pending 0x2484ed0
AdjustDistrictWithinOneHexEspionageDefenseBonus::AdjustDistrictWithinOneHexEspionageDefenseBonus() {
    /* XP2 assembly
    0x2484ed0: push   rbx
    0x2484ed1: mov    rbx,rdi
    0x2484ed4: call   1f9d890 <GameEffects::Effects::DistrictEffect::DistrictEffect()@plt>
    0x2484ed9: mov    rax,QWORD PTR [rip+0x168f200]        # 3b140e0 <vtable for GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus+0xd73b8>
    0x2484ee0: add    rax,0x10
    0x2484ee4: mov    QWORD PTR [rbx],rax
    0x2484ee7: pop    rbx
    0x2484ee8: ret
    */
    xp2::unimplemented(0x2484ed0);
}

} // namespace xp2::GameEffects::Effects
