#include "xp2/GameEffects/Effects/AdjustPlayerTokenOnTradeRouteStarted.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2350bd0
const char * AdjustPlayerTokenOnTradeRouteStarted::GetTypeName() {
    /* XP2 assembly
    0x2350bd0: lea    rax,[rip+0xac203a]        # 2e12c11 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1161>
    0x2350bd7: ret
    */
    xp2::unimplemented(0x2350bd0);
}

// XP2 pending 0x2350be0
void AdjustPlayerTokenOnTradeRouteStarted::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2350be0: ret
    */
    xp2::unimplemented(0x2350be0);
}

// XP2 pending 0x2432430
AdjustPlayerTokenOnTradeRouteStarted::~AdjustPlayerTokenOnTradeRouteStarted() {
    /* XP2 assembly
    0x2432430: push   rbx
    0x2432431: mov    rbx,rdi
    0x2432434: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432439: mov    rdi,rbx
    0x243243c: pop    rbx
    0x243243d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432430);
}

// XP2 pending 0x249e020
AdjustPlayerTokenOnTradeRouteStarted::AdjustPlayerTokenOnTradeRouteStarted() {
    /* XP2 assembly
    0x249e020: push   rbx
    0x249e021: mov    rbx,rdi
    0x249e024: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249e029: mov    rax,QWORD PTR [rip+0x167b708]        # 3b19738 <vtable for GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted+0xd9bf0>
    0x249e030: add    rax,0x10
    0x249e034: mov    QWORD PTR [rbx],rax
    0x249e037: pop    rbx
    0x249e038: ret
    */
    xp2::unimplemented(0x249e020);
}

} // namespace xp2::GameEffects::Effects
