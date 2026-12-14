#include "xp2/GameEffects/Effects/AdjustPlayerYieldChangePerTributary.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23527f0
const char * AdjustPlayerYieldChangePerTributary::GetTypeName() {
    /* XP2 assembly
    0x23527f0: lea    rax,[rip+0xac0581]        # 2e12d78 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x12c8>
    0x23527f7: ret
    */
    xp2::unimplemented(0x23527f0);
}

// XP2 pending 0x2352800
void AdjustPlayerYieldChangePerTributary::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2352800: ret
    */
    xp2::unimplemented(0x2352800);
}

// XP2 pending 0x2432700
AdjustPlayerYieldChangePerTributary::~AdjustPlayerYieldChangePerTributary() {
    /* XP2 assembly
    0x2432700: push   rbx
    0x2432701: mov    rbx,rdi
    0x2432704: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432709: mov    rdi,rbx
    0x243270c: pop    rbx
    0x243270d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432700);
}

// XP2 pending 0x24a5610
AdjustPlayerYieldChangePerTributary::AdjustPlayerYieldChangePerTributary() {
    /* XP2 assembly
    0x24a5610: push   rbx
    0x24a5611: mov    rbx,rdi
    0x24a5614: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a5619: mov    rax,QWORD PTR [rip+0x16746e8]        # 3b19d08 <vtable for GameEffects::Effects::AdjustPlayerYieldChangePerTributary+0xd94a0>
    0x24a5620: add    rax,0x10
    0x24a5624: mov    QWORD PTR [rbx],rax
    0x24a5627: pop    rbx
    0x24a5628: ret
    */
    xp2::unimplemented(0x24a5610);
}

} // namespace xp2::GameEffects::Effects
