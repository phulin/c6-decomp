#include "xp2/GameEffects/Effects/AdjustPlayerStealTechBoosts.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23501a0
const char * AdjustPlayerStealTechBoosts::GetTypeName() {
    /* XP2 assembly
    0x23501a0: lea    rax,[rip+0xac29ba]        # 2e12b61 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x10b1>
    0x23501a7: ret
    */
    xp2::unimplemented(0x23501a0);
}

// XP2 pending 0x23501b0
void AdjustPlayerStealTechBoosts::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23501b0: ret
    */
    xp2::unimplemented(0x23501b0);
}

// XP2 pending 0x2432370
AdjustPlayerStealTechBoosts::~AdjustPlayerStealTechBoosts() {
    /* XP2 assembly
    0x2432370: push   rbx
    0x2432371: mov    rbx,rdi
    0x2432374: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432379: mov    rdi,rbx
    0x243237c: pop    rbx
    0x243237d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432370);
}

// XP2 pending 0x249ca30
AdjustPlayerStealTechBoosts::AdjustPlayerStealTechBoosts() {
    /* XP2 assembly
    0x249ca30: push   rbx
    0x249ca31: mov    rbx,rdi
    0x249ca34: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249ca39: mov    rax,QWORD PTR [rip+0x1671398]        # 3b0ddd8 <vtable for GameEffects::Effects::AdjustPlayerStealTechBoosts+0xce500>
    0x249ca40: add    rax,0x10
    0x249ca44: mov    QWORD PTR [rbx],rax
    0x249ca47: pop    rbx
    0x249ca48: ret
    */
    xp2::unimplemented(0x249ca30);
}

} // namespace xp2::GameEffects::Effects
