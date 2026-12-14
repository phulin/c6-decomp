#include "xp2/GameEffects/Effects/AdjustCityFreePower.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23ceab0
const char * AdjustCityFreePower::GetTypeName() {
    /* XP2 assembly
    0x23ceab0: lea    rax,[rip+0xa433ff]        # 2e11eb6 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x406>
    0x23ceab7: ret
    */
    xp2::unimplemented(0x23ceab0);
}

// XP2 pending 0x23ceac0
void AdjustCityFreePower::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ceac0: ret
    */
    xp2::unimplemented(0x23ceac0);
}

// XP2 pending 0x2437630
AdjustCityFreePower::~AdjustCityFreePower() {
    /* XP2 assembly
    0x2437630: push   rbx
    0x2437631: mov    rbx,rdi
    0x2437634: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437639: mov    rdi,rbx
    0x243763c: pop    rbx
    0x243763d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437630);
}

// XP2 pending 0x25eaa40
AdjustCityFreePower::AdjustCityFreePower() {
    /* XP2 assembly
    0x25eaa40: push   rbx
    0x25eaa41: mov    rbx,rdi
    0x25eaa44: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x25eaa49: mov    rax,QWORD PTR [rip+0x151efc8]        # 3b09a18 <vtable for GameEffects::Effects::AdjustCityFreePower+0xb0ef0>
    0x25eaa50: add    rax,0x10
    0x25eaa54: mov    QWORD PTR [rbx],rax
    0x25eaa57: pop    rbx
    0x25eaa58: ret
    */
    xp2::unimplemented(0x25eaa40);
}

} // namespace xp2::GameEffects::Effects
