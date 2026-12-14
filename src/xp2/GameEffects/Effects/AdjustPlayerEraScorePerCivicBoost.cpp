#include "xp2/GameEffects/Effects/AdjustPlayerEraScorePerCivicBoost.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a62e0
const char * AdjustPlayerEraScorePerCivicBoost::GetTypeName() {
    /* XP2 assembly
    0x23a62e0: lea    rax,[rip+0xa6c28d]        # 2e12574 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xac4>
    0x23a62e7: ret
    */
    xp2::unimplemented(0x23a62e0);
}

// XP2 pending 0x23a62f0
void AdjustPlayerEraScorePerCivicBoost::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a62f0: ret
    */
    xp2::unimplemented(0x23a62f0);
}

// XP2 pending 0x2436070
AdjustPlayerEraScorePerCivicBoost::~AdjustPlayerEraScorePerCivicBoost() {
    /* XP2 assembly
    0x2436070: push   rbx
    0x2436071: mov    rbx,rdi
    0x2436074: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436079: mov    rdi,rbx
    0x243607c: pop    rbx
    0x243607d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436070);
}

// XP2 pending 0x25885b0
AdjustPlayerEraScorePerCivicBoost::AdjustPlayerEraScorePerCivicBoost() {
    /* XP2 assembly
    0x25885b0: push   rbx
    0x25885b1: mov    rbx,rdi
    0x25885b4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25885b9: mov    rax,QWORD PTR [rip+0x1586288]        # 3b0e848 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost+0xbc3d0>
    0x25885c0: add    rax,0x10
    0x25885c4: mov    QWORD PTR [rbx],rax
    0x25885c7: pop    rbx
    0x25885c8: ret
    */
    xp2::unimplemented(0x25885b0);
}

} // namespace xp2::GameEffects::Effects
