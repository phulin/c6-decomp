#include "xp2/GameEffects/Effects/AdjustGovernmentSlotType.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234cea0
const char * AdjustGovernmentSlotType::GetTypeName() {
    /* XP2 assembly
    0x234cea0: lea    rax,[rip+0xac5afa]        # 2e129a1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xef1>
    0x234cea7: ret
    */
    xp2::unimplemented(0x234cea0);
}

// XP2 pending 0x234ceb0
void AdjustGovernmentSlotType::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234ceb0: ret
    */
    xp2::unimplemented(0x234ceb0);
}

// XP2 pending 0x2431dc0
AdjustGovernmentSlotType::~AdjustGovernmentSlotType() {
    /* XP2 assembly
    0x2431dc0: push   rbx
    0x2431dc1: mov    rbx,rdi
    0x2431dc4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431dc9: mov    rdi,rbx
    0x2431dcc: pop    rbx
    0x2431dcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431dc0);
}

// XP2 pending 0x248dae0
AdjustGovernmentSlotType::AdjustGovernmentSlotType() {
    /* XP2 assembly
    0x248dae0: push   rbx
    0x248dae1: mov    rbx,rdi
    0x248dae4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x248dae9: mov    rax,QWORD PTR [rip+0x168f880]        # 3b1d370 <vtable for GameEffects::Effects::AdjustGovernmentSlotType+0xdf608>
    0x248daf0: add    rax,0x10
    0x248daf4: mov    QWORD PTR [rbx],rax
    0x248daf7: pop    rbx
    0x248daf8: ret
    */
    xp2::unimplemented(0x248dae0);
}

} // namespace xp2::GameEffects::Effects
