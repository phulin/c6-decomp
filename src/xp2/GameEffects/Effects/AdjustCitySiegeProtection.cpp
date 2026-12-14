#include "xp2/GameEffects/Effects/AdjustCitySiegeProtection.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a3b40
const char * AdjustCitySiegeProtection::GetTypeName() {
    /* XP2 assembly
    0x23a3b40: lea    rax,[rip+0xa6e56a]        # 2e120b1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x601>
    0x23a3b47: ret
    */
    xp2::unimplemented(0x23a3b40);
}

// XP2 pending 0x23a3b50
void AdjustCitySiegeProtection::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a3b50: ret
    */
    xp2::unimplemented(0x23a3b50);
}

// XP2 pending 0x2435c70
AdjustCitySiegeProtection::~AdjustCitySiegeProtection() {
    /* XP2 assembly
    0x2435c70: push   rbx
    0x2435c71: mov    rbx,rdi
    0x2435c74: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435c79: mov    rdi,rbx
    0x2435c7c: pop    rbx
    0x2435c7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435c70);
}

// XP2 pending 0x257e870
AdjustCitySiegeProtection::AdjustCitySiegeProtection() {
    /* XP2 assembly
    0x257e870: push   rbx
    0x257e871: mov    rbx,rdi
    0x257e874: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x257e879: mov    rax,QWORD PTR [rip+0x1588f90]        # 3b07810 <vtable for GameEffects::Effects::AdjustCitySiegeProtection+0xb65b8>
    0x257e880: add    rax,0x10
    0x257e884: mov    QWORD PTR [rbx],rax
    0x257e887: pop    rbx
    0x257e888: ret
    */
    xp2::unimplemented(0x257e870);
}

} // namespace xp2::GameEffects::Effects
