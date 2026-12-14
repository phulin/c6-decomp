#include "xp2/GameEffects/Effects/AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2352640
const char * AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource::GetTypeName() {
    /* XP2 assembly
    0x2352640: lea    rax,[rip+0xac06ec]        # 2e12d33 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1283>
    0x2352647: ret
    */
    xp2::unimplemented(0x2352640);
}

// XP2 pending 0x2352650
void AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2352650: ret
    */
    xp2::unimplemented(0x2352650);
}

// XP2 pending 0x24326e0
AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource::~AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource() {
    /* XP2 assembly
    0x24326e0: push   rbx
    0x24326e1: mov    rbx,rdi
    0x24326e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24326e9: mov    rdi,rbx
    0x24326ec: pop    rbx
    0x24326ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24326e0);
}

// XP2 pending 0x24a50b0
AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource() {
    /* XP2 assembly
    0x24a50b0: push   rbx
    0x24a50b1: mov    rbx,rdi
    0x24a50b4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a50b9: mov    rax,QWORD PTR [rip+0x166e170]        # 3b13230 <vtable for GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource+0xd2a68>
    0x24a50c0: add    rax,0x10
    0x24a50c4: mov    QWORD PTR [rbx],rax
    0x24a50c7: pop    rbx
    0x24a50c8: ret
    */
    xp2::unimplemented(0x24a50b0);
}

} // namespace xp2::GameEffects::Effects
