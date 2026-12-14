#include "xp2/GameEffects/Effects/AdjustImprovementAmenity.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a5420
const char * AdjustImprovementAmenity::GetTypeName() {
    /* XP2 assembly
    0x23a5420: lea    rax,[rip+0xa6d2e0]        # 2e12707 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xc57>
    0x23a5427: ret
    */
    xp2::unimplemented(0x23a5420);
}

// XP2 pending 0x23a5430
void AdjustImprovementAmenity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a5430: ret
    */
    xp2::unimplemented(0x23a5430);
}

// XP2 pending 0x2435eb0
AdjustImprovementAmenity::~AdjustImprovementAmenity() {
    /* XP2 assembly
    0x2435eb0: push   rbx
    0x2435eb1: mov    rbx,rdi
    0x2435eb4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435eb9: mov    rdi,rbx
    0x2435ebc: pop    rbx
    0x2435ebd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435eb0);
}

// XP2 pending 0x2583a70
AdjustImprovementAmenity::AdjustImprovementAmenity() {
    /* XP2 assembly
    0x2583a70: push   rbx
    0x2583a71: mov    rbx,rdi
    0x2583a74: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2583a79: mov    rax,QWORD PTR [rip+0x158ad30]        # 3b0e7b0 <vtable for GameEffects::Effects::AdjustImprovementAmenity+0xbcbf8>
    0x2583a80: add    rax,0x10
    0x2583a84: mov    QWORD PTR [rbx],rax
    0x2583a87: pop    rbx
    0x2583a88: ret
    */
    xp2::unimplemented(0x2583a70);
}

} // namespace xp2::GameEffects::Effects
