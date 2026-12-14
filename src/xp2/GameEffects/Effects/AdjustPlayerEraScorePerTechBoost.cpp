#include "xp2/GameEffects/Effects/AdjustPlayerEraScorePerTechBoost.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a7250
const char * AdjustPlayerEraScorePerTechBoost::GetTypeName() {
    /* XP2 assembly
    0x23a7250: lea    rax,[rip+0xa6b34c]        # 2e125a3 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xaf3>
    0x23a7257: ret
    */
    xp2::unimplemented(0x23a7250);
}

// XP2 pending 0x23a7260
void AdjustPlayerEraScorePerTechBoost::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a7260: ret
    */
    xp2::unimplemented(0x23a7260);
}

// XP2 pending 0x2436210
AdjustPlayerEraScorePerTechBoost::~AdjustPlayerEraScorePerTechBoost() {
    /* XP2 assembly
    0x2436210: push   rbx
    0x2436211: mov    rbx,rdi
    0x2436214: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436219: mov    rdi,rbx
    0x243621c: pop    rbx
    0x243621d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436210);
}

// XP2 pending 0x258cb90
AdjustPlayerEraScorePerTechBoost::AdjustPlayerEraScorePerTechBoost() {
    /* XP2 assembly
    0x258cb90: push   rbx
    0x258cb91: mov    rbx,rdi
    0x258cb94: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258cb99: mov    rax,QWORD PTR [rip+0x1592240]        # 3b1ede0 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerTechBoost+0xcc148>
    0x258cba0: add    rax,0x10
    0x258cba4: mov    QWORD PTR [rbx],rax
    0x258cba7: pop    rbx
    0x258cba8: ret
    */
    xp2::unimplemented(0x258cb90);
}

} // namespace xp2::GameEffects::Effects
