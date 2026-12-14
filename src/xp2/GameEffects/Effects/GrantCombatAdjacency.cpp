#include "xp2/GameEffects/Effects/GrantCombatAdjacency.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236a090
const char * GrantCombatAdjacency::GetTypeName() {
    /* XP2 assembly
    0x236a090: lea    rax,[rip+0xaa98f2]        # 2e13989 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1ed9>
    0x236a097: ret
    */
    xp2::unimplemented(0x236a090);
}

// XP2 pending 0x236a0a0
void GrantCombatAdjacency::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236a0a0: ret
    */
    xp2::unimplemented(0x236a0a0);
}

// XP2 pending 0x2434430
GrantCombatAdjacency::~GrantCombatAdjacency() {
    /* XP2 assembly
    0x2434430: push   rbx
    0x2434431: mov    rbx,rdi
    0x2434434: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434439: mov    rdi,rbx
    0x243443c: pop    rbx
    0x243443d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434430);
}

// XP2 pending 0x24e4460
GrantCombatAdjacency::GrantCombatAdjacency() {
    /* XP2 assembly
    0x24e4460: push   rbx
    0x24e4461: mov    rbx,rdi
    0x24e4464: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24e4469: mov    rax,QWORD PTR [rip+0x1635020]        # 3b19490 <vtable for GameEffects::Effects::GrantCombatAdjacency+0xd1498>
    0x24e4470: add    rax,0x10
    0x24e4474: mov    QWORD PTR [rbx],rax
    0x24e4477: pop    rbx
    0x24e4478: ret
    */
    xp2::unimplemented(0x24e4460);
}

} // namespace xp2::GameEffects::Effects
