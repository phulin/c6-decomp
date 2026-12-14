#include "xp2/GameEffects/Effects/AdjustPlayerUnitDistrictPercent.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2351db0
void AdjustPlayerUnitDistrictPercent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2351db0: ret
    */
    xp2::unimplemented(0x2351db0);
}

// XP2 pending 0x24325b0
AdjustPlayerUnitDistrictPercent::~AdjustPlayerUnitDistrictPercent() {
    /* XP2 assembly
    0x24325b0: push   rbx
    0x24325b1: mov    rbx,rdi
    0x24325b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24325b9: mov    rdi,rbx
    0x24325bc: pop    rbx
    0x24325bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24325b0);
}

// XP2 pending 0x24a2220
AdjustPlayerUnitDistrictPercent::AdjustPlayerUnitDistrictPercent() {
    /* XP2 assembly
    0x24a2220: push   rbx
    0x24a2221: mov    rbx,rdi
    0x24a2224: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a2229: mov    rax,QWORD PTR [rip+0x1675190]        # 3b173c0 <vtable for GameEffects::Effects::AdjustPlayerUnitDistrictPercent+0xd70f8>
    0x24a2230: add    rax,0x10
    0x24a2234: mov    QWORD PTR [rbx],rax
    0x24a2237: pop    rbx
    0x24a2238: ret
    */
    xp2::unimplemented(0x24a2220);
}

} // namespace xp2::GameEffects::Effects
