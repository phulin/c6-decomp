#include "xp2/GameEffects/Effects/AddSequesteredCarbon.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23ccbe0
void AddSequesteredCarbon::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ccbe0: ret
    */
    xp2::unimplemented(0x23ccbe0);
}

// XP2 pending 0x24372e0
AddSequesteredCarbon::~AddSequesteredCarbon() {
    /* XP2 assembly
    0x24372e0: push   rbx
    0x24372e1: mov    rbx,rdi
    0x24372e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24372e9: mov    rdi,rbx
    0x24372ec: pop    rbx
    0x24372ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24372e0);
}

// XP2 pending 0x25e23a0
AddSequesteredCarbon::AddSequesteredCarbon() {
    /* XP2 assembly
    0x25e23a0: push   rbx
    0x25e23a1: mov    rbx,rdi
    0x25e23a4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25e23a9: mov    rax,QWORD PTR [rip+0x152b620]        # 3b0d9d0 <vtable for GameEffects::Effects::AddSequesteredCarbon+0xb5e38>
    0x25e23b0: add    rax,0x10
    0x25e23b4: mov    QWORD PTR [rbx],rax
    0x25e23b7: pop    rbx
    0x25e23b8: ret
    */
    xp2::unimplemented(0x25e23a0);
}

} // namespace xp2::GameEffects::Effects
