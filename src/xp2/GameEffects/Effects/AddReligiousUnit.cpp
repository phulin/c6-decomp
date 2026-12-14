#include "xp2/GameEffects/Effects/AddReligiousUnit.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23445f0
const char * AddReligiousUnit::GetTypeName() {
    /* XP2 assembly
    0x23445f0: lea    rax,[rip+0xacd5fe]        # 2e11bf5 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x145>
    0x23445f7: ret
    */
    xp2::unimplemented(0x23445f0);
}

// XP2 pending 0x2344600
void AddReligiousUnit::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2344600: ret
    */
    xp2::unimplemented(0x2344600);
}

// XP2 pending 0x2430f50
AddReligiousUnit::~AddReligiousUnit() {
    /* XP2 assembly
    0x2430f50: push   rbx
    0x2430f51: mov    rbx,rdi
    0x2430f54: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2430f59: mov    rdi,rbx
    0x2430f5c: pop    rbx
    0x2430f5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2430f50);
}

// XP2 pending 0x246baf0
AddReligiousUnit::AddReligiousUnit() {
    /* XP2 assembly
    0x246baf0: push   rbx
    0x246baf1: mov    rbx,rdi
    0x246baf4: call   1f98900 <GameEffects::Effects::BeliefEffect::BeliefEffect()@plt>
    0x246baf9: mov    rax,QWORD PTR [rip+0x16a2610]        # 3b0e110 <vtable for GameEffects::Effects::AddReligiousUnit+0xd4258>
    0x246bb00: add    rax,0x10
    0x246bb04: mov    QWORD PTR [rbx],rax
    0x246bb07: pop    rbx
    0x246bb08: ret
    */
    xp2::unimplemented(0x246baf0);
}

} // namespace xp2::GameEffects::Effects
