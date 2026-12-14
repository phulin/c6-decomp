#include "xp2/GameEffects/Effects/AdjustInfluencePointsPerTurn.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234db00
const char * AdjustInfluencePointsPerTurn::GetTypeName() {
    /* XP2 assembly
    0x234db00: lea    rax,[rip+0xac4c67]        # 2e1276e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xcbe>
    0x234db07: ret
    */
    xp2::unimplemented(0x234db00);
}

// XP2 pending 0x234db10
void AdjustInfluencePointsPerTurn::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234db10: ret
    */
    xp2::unimplemented(0x234db10);
}

// XP2 pending 0x2431f00
AdjustInfluencePointsPerTurn::~AdjustInfluencePointsPerTurn() {
    /* XP2 assembly
    0x2431f00: push   rbx
    0x2431f01: mov    rbx,rdi
    0x2431f04: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431f09: mov    rdi,rbx
    0x2431f0c: pop    rbx
    0x2431f0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431f00);
}

// XP2 pending 0x24910e0
AdjustInfluencePointsPerTurn::AdjustInfluencePointsPerTurn() {
    /* XP2 assembly
    0x24910e0: push   rbx
    0x24910e1: mov    rbx,rdi
    0x24910e4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24910e9: mov    rax,QWORD PTR [rip+0x168d258]        # 3b1e348 <vtable for GameEffects::Effects::AdjustInfluencePointsPerTurn+0xdffb0>
    0x24910f0: add    rax,0x10
    0x24910f4: mov    QWORD PTR [rbx],rax
    0x24910f7: pop    rbx
    0x24910f8: ret
    */
    xp2::unimplemented(0x24910e0);
}

} // namespace xp2::GameEffects::Effects
