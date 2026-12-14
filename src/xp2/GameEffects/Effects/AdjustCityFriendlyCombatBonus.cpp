#include "xp2/GameEffects/Effects/AdjustCityFriendlyCombatBonus.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23ced60
const char * AdjustCityFriendlyCombatBonus::GetTypeName() {
    /* XP2 assembly
    0x23ced60: lea    rax,[rip+0xad353d]        # 2ea22a4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcb74>
    0x23ced67: ret
    */
    xp2::unimplemented(0x23ced60);
}

// XP2 pending 0x23ced70
void AdjustCityFriendlyCombatBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ced70: ret
    */
    xp2::unimplemented(0x23ced70);
}

// XP2 pending 0x2437650
AdjustCityFriendlyCombatBonus::~AdjustCityFriendlyCombatBonus() {
    /* XP2 assembly
    0x2437650: push   rbx
    0x2437651: mov    rbx,rdi
    0x2437654: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437659: mov    rdi,rbx
    0x243765c: pop    rbx
    0x243765d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437650);
}

// XP2 pending 0x25eafa0
AdjustCityFriendlyCombatBonus::AdjustCityFriendlyCombatBonus() {
    /* XP2 assembly
    0x25eafa0: push   rbx
    0x25eafa1: mov    rbx,rdi
    0x25eafa4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25eafa9: mov    rax,QWORD PTR [rip+0x152bbc0]        # 3b16b70 <vtable for GameEffects::Effects::AdjustCityFriendlyCombatBonus+0xbdfb8>
    0x25eafb0: add    rax,0x10
    0x25eafb4: mov    QWORD PTR [rbx],rax
    0x25eafb7: pop    rbx
    0x25eafb8: ret
    */
    xp2::unimplemented(0x25eafa0);
}

} // namespace xp2::GameEffects::Effects
