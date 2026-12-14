#include "xp2/GameEffects/Effects/AdjustLoyaltyFromGreatWorksCitizenModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d1ce0
const char * AdjustLoyaltyFromGreatWorksCitizenModifier::GetTypeName() {
    /* XP2 assembly
    0x23d1ce0: lea    rax,[rip+0xad0fe2]        # 2ea2cc9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd599>
    0x23d1ce7: ret
    */
    xp2::unimplemented(0x23d1ce0);
}

// XP2 pending 0x23d1cf0
void AdjustLoyaltyFromGreatWorksCitizenModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d1cf0: ret
    */
    xp2::unimplemented(0x23d1cf0);
}

// XP2 pending 0x2437b40
AdjustLoyaltyFromGreatWorksCitizenModifier::~AdjustLoyaltyFromGreatWorksCitizenModifier() {
    /* XP2 assembly
    0x2437b40: push   rbx
    0x2437b41: mov    rbx,rdi
    0x2437b44: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437b49: mov    rdi,rbx
    0x2437b4c: pop    rbx
    0x2437b4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437b40);
}

// XP2 pending 0x25f7e90
AdjustLoyaltyFromGreatWorksCitizenModifier::AdjustLoyaltyFromGreatWorksCitizenModifier() {
    /* XP2 assembly
    0x25f7e90: push   rbx
    0x25f7e91: mov    rbx,rdi
    0x25f7e94: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25f7e99: mov    rax,QWORD PTR [rip+0x15220c0]        # 3b19f60 <vtable for GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier+0xbfbf8>
    0x25f7ea0: add    rax,0x10
    0x25f7ea4: mov    QWORD PTR [rbx],rax
    0x25f7ea7: pop    rbx
    0x25f7ea8: ret
    */
    xp2::unimplemented(0x25f7e90);
}

} // namespace xp2::GameEffects::Effects
