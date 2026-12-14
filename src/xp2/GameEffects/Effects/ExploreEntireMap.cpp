#include "xp2/GameEffects/Effects/ExploreEntireMap.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2369820
void ExploreEntireMap::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2369820: ret
    */
    xp2::unimplemented(0x2369820);
}

// XP2 pending 0x2434300
ExploreEntireMap::~ExploreEntireMap() {
    /* XP2 assembly
    0x2434300: push   rbx
    0x2434301: mov    rbx,rdi
    0x2434304: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434309: mov    rdi,rbx
    0x243430c: pop    rbx
    0x243430d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434300);
}

// XP2 pending 0x24e1440
ExploreEntireMap::ExploreEntireMap() {
    /* XP2 assembly
    0x24e1440: push   rbx
    0x24e1441: mov    rbx,rdi
    0x24e1444: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24e1449: mov    rax,QWORD PTR [rip+0x162d6c0]        # 3b0eb10 <vtable for GameEffects::Effects::ExploreEntireMap+0xc7148>
    0x24e1450: add    rax,0x10
    0x24e1454: mov    QWORD PTR [rbx],rax
    0x24e1457: pop    rbx
    0x24e1458: ret
    */
    xp2::unimplemented(0x24e1440);
}

} // namespace xp2::GameEffects::Effects
