#include "xp2/GameEffects/Effects/AdjustPlayerTradeRouteTourismModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23513f0
const char * AdjustPlayerTradeRouteTourismModifier::GetTypeName() {
    /* XP2 assembly
    0x23513f0: lea    rax,[rip+0xac184c]        # 2e12c43 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1193>
    0x23513f7: ret
    */
    xp2::unimplemented(0x23513f0);
}

// XP2 pending 0x2351400
void AdjustPlayerTradeRouteTourismModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2351400: ret
    */
    xp2::unimplemented(0x2351400);
}

// XP2 pending 0x24324f0
AdjustPlayerTradeRouteTourismModifier::~AdjustPlayerTradeRouteTourismModifier() {
    /* XP2 assembly
    0x24324f0: push   rbx
    0x24324f1: mov    rbx,rdi
    0x24324f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24324f9: mov    rdi,rbx
    0x24324fc: pop    rbx
    0x24324fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24324f0);
}

// XP2 pending 0x24a0160
AdjustPlayerTradeRouteTourismModifier::AdjustPlayerTradeRouteTourismModifier() {
    /* XP2 assembly
    0x24a0160: push   rbx
    0x24a0161: mov    rbx,rdi
    0x24a0164: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a0169: mov    rax,QWORD PTR [rip+0x167cc28]        # 3b1cd98 <vtable for GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier+0xdce90>
    0x24a0170: add    rax,0x10
    0x24a0174: mov    QWORD PTR [rbx],rax
    0x24a0177: pop    rbx
    0x24a0178: ret
    */
    xp2::unimplemented(0x24a0160);
}

} // namespace xp2::GameEffects::Effects
