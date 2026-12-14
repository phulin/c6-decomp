#include "xp2/GameEffects/Effects/AdjustFlatBonus.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234c290
const char * AdjustFlatBonus::GetTypeName() {
    /* XP2 assembly
    0x234c290: lea    rax,[rip+0xac63a8]        # 2e1263f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xb8f>
    0x234c297: ret
    */
    xp2::unimplemented(0x234c290);
}

// XP2 pending 0x234c2a0
void AdjustFlatBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234c2a0: ret
    */
    xp2::unimplemented(0x234c2a0);
}

// XP2 pending 0x2431c50
AdjustFlatBonus::~AdjustFlatBonus() {
    /* XP2 assembly
    0x2431c50: push   rbx
    0x2431c51: mov    rbx,rdi
    0x2431c54: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431c59: mov    rdi,rbx
    0x2431c5c: pop    rbx
    0x2431c5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431c50);
}

// XP2 pending 0x2489fa0
AdjustFlatBonus::AdjustFlatBonus() {
    /* XP2 assembly
    0x2489fa0: push   rbx
    0x2489fa1: mov    rbx,rdi
    0x2489fa4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2489fa9: mov    rax,QWORD PTR [rip+0x1696aa0]        # 3b20a50 <vtable for GameEffects::Effects::AdjustFlatBonus+0xe33e8>
    0x2489fb0: add    rax,0x10
    0x2489fb4: mov    QWORD PTR [rbx],rax
    0x2489fb7: pop    rbx
    0x2489fb8: ret
    */
    xp2::unimplemented(0x2489fa0);
}

} // namespace xp2::GameEffects::Effects
