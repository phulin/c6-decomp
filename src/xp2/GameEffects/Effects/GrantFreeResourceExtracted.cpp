#include "xp2/GameEffects/Effects/GrantFreeResourceExtracted.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23dcb50
const char * GrantFreeResourceExtracted::GetTypeName() {
    /* XP2 assembly
    0x23dcb50: lea    rax,[rip+0xa36e78]        # 2e139cf <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1f1f>
    0x23dcb57: ret
    */
    xp2::unimplemented(0x23dcb50);
}

// XP2 pending 0x23dcb60
void GrantFreeResourceExtracted::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23dcb60: ret
    */
    xp2::unimplemented(0x23dcb60);
}

// XP2 pending 0x2438b60
GrantFreeResourceExtracted::~GrantFreeResourceExtracted() {
    /* XP2 assembly
    0x2438b60: push   rbx
    0x2438b61: mov    rbx,rdi
    0x2438b64: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438b69: mov    rdi,rbx
    0x2438b6c: pop    rbx
    0x2438b6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438b60);
}

// XP2 pending 0x261ea60
GrantFreeResourceExtracted::GrantFreeResourceExtracted() {
    /* XP2 assembly
    0x261ea60: push   rbx
    0x261ea61: mov    rbx,rdi
    0x261ea64: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x261ea69: mov    rax,QWORD PTR [rip+0x14f0518]        # 3b0ef88 <vtable for GameEffects::Effects::GrantFreeResourceExtracted+0xb0350>
    0x261ea70: add    rax,0x10
    0x261ea74: mov    QWORD PTR [rbx],rax
    0x261ea77: pop    rbx
    0x261ea78: ret
    */
    xp2::unimplemented(0x261ea60);
}

} // namespace xp2::GameEffects::Effects
