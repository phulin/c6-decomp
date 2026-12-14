#include "xp2/GameEffects/Effects/GrantAllTechnologyBoostByEra.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2369ac0
const char * GrantAllTechnologyBoostByEra::GetTypeName() {
    /* XP2 assembly
    0x2369ac0: lea    rax,[rip+0xaa9e1a]        # 2e138e1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1e31>
    0x2369ac7: ret
    */
    xp2::unimplemented(0x2369ac0);
}

// XP2 pending 0x2369ad0
void GrantAllTechnologyBoostByEra::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2369ad0: ret
    */
    xp2::unimplemented(0x2369ad0);
}

// XP2 pending 0x2434370
GrantAllTechnologyBoostByEra::~GrantAllTechnologyBoostByEra() {
    /* XP2 assembly
    0x2434370: push   rbx
    0x2434371: mov    rbx,rdi
    0x2434374: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434379: mov    rdi,rbx
    0x243437c: pop    rbx
    0x243437d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434370);
}

// XP2 pending 0x24e2460
GrantAllTechnologyBoostByEra::GrantAllTechnologyBoostByEra() {
    /* XP2 assembly
    0x24e2460: push   rbx
    0x24e2461: mov    rbx,rdi
    0x24e2464: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24e2469: mov    rax,QWORD PTR [rip+0x16397b0]        # 3b1bc20 <vtable for GameEffects::Effects::GrantAllTechnologyBoostByEra+0xd3fe8>
    0x24e2470: add    rax,0x10
    0x24e2474: mov    QWORD PTR [rbx],rax
    0x24e2477: pop    rbx
    0x24e2478: ret
    */
    xp2::unimplemented(0x24e2460);
}

} // namespace xp2::GameEffects::Effects
