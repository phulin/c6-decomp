#include "xp2/GameEffects/Effects/AdjustGainsAllFollowerBeliefs.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234c9b0
const char * AdjustGainsAllFollowerBeliefs::GetTypeName() {
    /* XP2 assembly
    0x234c9b0: lea    rax,[rip+0xb4b30c]        # 2e97cc3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2593>
    0x234c9b7: ret
    */
    xp2::unimplemented(0x234c9b0);
}

// XP2 pending 0x234c9c0
void AdjustGainsAllFollowerBeliefs::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234c9c0: ret
    */
    xp2::unimplemented(0x234c9c0);
}

// XP2 pending 0x2431d40
AdjustGainsAllFollowerBeliefs::~AdjustGainsAllFollowerBeliefs() {
    /* XP2 assembly
    0x2431d40: push   rbx
    0x2431d41: mov    rbx,rdi
    0x2431d44: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431d49: mov    rdi,rbx
    0x2431d4c: pop    rbx
    0x2431d4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431d40);
}

// XP2 pending 0x248c540
AdjustGainsAllFollowerBeliefs::AdjustGainsAllFollowerBeliefs() {
    /* XP2 assembly
    0x248c540: push   rbx
    0x248c541: mov    rbx,rdi
    0x248c544: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x248c549: mov    rax,QWORD PTR [rip+0x1686bf0]        # 3b13140 <vtable for GameEffects::Effects::AdjustGainsAllFollowerBeliefs+0xd5678>
    0x248c550: add    rax,0x10
    0x248c554: mov    QWORD PTR [rbx],rax
    0x248c557: pop    rbx
    0x248c558: ret
    */
    xp2::unimplemented(0x248c540);
}

} // namespace xp2::GameEffects::Effects
