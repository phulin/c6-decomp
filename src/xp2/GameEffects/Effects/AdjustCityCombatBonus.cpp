#include "xp2/GameEffects/Effects/AdjustCityCombatBonus.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a2c70
const char * AdjustCityCombatBonus::GetTypeName() {
    /* XP2 assembly
    0x23a2c70: lea    rax,[rip+0xa6f14d]        # 2e11dc4 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x314>
    0x23a2c77: ret
    */
    xp2::unimplemented(0x23a2c70);
}

// XP2 pending 0x23a2c80
void AdjustCityCombatBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a2c80: ret
    */
    xp2::unimplemented(0x23a2c80);
}

// XP2 pending 0x2435a70
AdjustCityCombatBonus::~AdjustCityCombatBonus() {
    /* XP2 assembly
    0x2435a70: push   rbx
    0x2435a71: mov    rbx,rdi
    0x2435a74: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435a79: mov    rdi,rbx
    0x2435a7c: pop    rbx
    0x2435a7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435a70);
}

// XP2 pending 0x2579230
AdjustCityCombatBonus::AdjustCityCombatBonus() {
    /* XP2 assembly
    0x2579230: push   rbx
    0x2579231: mov    rbx,rdi
    0x2579234: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2579239: mov    rax,QWORD PTR [rip+0x15a4608]        # 3b1d848 <vtable for GameEffects::Effects::AdjustCityCombatBonus+0xccff0>
    0x2579240: add    rax,0x10
    0x2579244: mov    QWORD PTR [rbx],rax
    0x2579247: pop    rbx
    0x2579248: ret
    */
    xp2::unimplemented(0x2579230);
}

} // namespace xp2::GameEffects::Effects
