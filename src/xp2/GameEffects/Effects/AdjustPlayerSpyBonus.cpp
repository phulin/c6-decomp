#include "xp2/GameEffects/Effects/AdjustPlayerSpyBonus.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2350050
const char * AdjustPlayerSpyBonus::GetTypeName() {
    /* XP2 assembly
    0x2350050: lea    rax,[rip+0xac2aeb]        # 2e12b42 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1092>
    0x2350057: ret
    */
    xp2::unimplemented(0x2350050);
}

// XP2 pending 0x2350060
void AdjustPlayerSpyBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2350060: ret
    */
    xp2::unimplemented(0x2350060);
}

// XP2 pending 0x2432350
AdjustPlayerSpyBonus::~AdjustPlayerSpyBonus() {
    /* XP2 assembly
    0x2432350: push   rbx
    0x2432351: mov    rbx,rdi
    0x2432354: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432359: mov    rdi,rbx
    0x243235c: pop    rbx
    0x243235d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432350);
}

// XP2 pending 0x249c4d0
AdjustPlayerSpyBonus::AdjustPlayerSpyBonus() {
    /* XP2 assembly
    0x249c4d0: push   rbx
    0x249c4d1: mov    rbx,rdi
    0x249c4d4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249c4d9: mov    rax,QWORD PTR [rip+0x1684ab0]        # 3b20f90 <vtable for GameEffects::Effects::AdjustPlayerSpyBonus+0xe1758>
    0x249c4e0: add    rax,0x10
    0x249c4e4: mov    QWORD PTR [rbx],rax
    0x249c4e7: pop    rbx
    0x249c4e8: ret
    */
    xp2::unimplemented(0x249c4d0);
}

} // namespace xp2::GameEffects::Effects
