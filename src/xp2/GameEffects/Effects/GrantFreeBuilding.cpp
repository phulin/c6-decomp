#include "xp2/GameEffects/Effects/GrantFreeBuilding.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236a150
const char * GrantFreeBuilding::GetTypeName() {
    /* XP2 assembly
    0x236a150: lea    rax,[rip+0xaa97b3]        # 2e1390a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1e5a>
    0x236a157: ret
    */
    xp2::unimplemented(0x236a150);
}

// XP2 pending 0x236a160
void GrantFreeBuilding::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236a160: ret
    */
    xp2::unimplemented(0x236a160);
}

// XP2 pending 0x2434450
GrantFreeBuilding::~GrantFreeBuilding() {
    /* XP2 assembly
    0x2434450: push   rbx
    0x2434451: mov    rbx,rdi
    0x2434454: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434459: mov    rdi,rbx
    0x243445c: pop    rbx
    0x243445d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434450);
}

// XP2 pending 0x24e49c0
GrantFreeBuilding::GrantFreeBuilding() {
    /* XP2 assembly
    0x24e49c0: push   rbx
    0x24e49c1: mov    rbx,rdi
    0x24e49c4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e49c9: mov    rax,QWORD PTR [rip+0x16367d0]        # 3b1b1a0 <vtable for GameEffects::Effects::GrantFreeBuilding+0xd3108>
    0x24e49d0: add    rax,0x10
    0x24e49d4: mov    QWORD PTR [rbx],rax
    0x24e49d7: pop    rbx
    0x24e49d8: ret
    */
    xp2::unimplemented(0x24e49c0);
}

} // namespace xp2::GameEffects::Effects
