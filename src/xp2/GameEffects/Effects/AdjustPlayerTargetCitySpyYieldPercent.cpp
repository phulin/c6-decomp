#include "xp2/GameEffects/Effects/AdjustPlayerTargetCitySpyYieldPercent.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2350990
const char * AdjustPlayerTargetCitySpyYieldPercent::GetTypeName() {
    /* XP2 assembly
    0x2350990: lea    rax,[rip+0xac2218]        # 2e12baf <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x10ff>
    0x2350997: ret
    */
    xp2::unimplemented(0x2350990);
}

// XP2 pending 0x23509a0
void AdjustPlayerTargetCitySpyYieldPercent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23509a0: ret
    */
    xp2::unimplemented(0x23509a0);
}

// XP2 pending 0x24323f0
AdjustPlayerTargetCitySpyYieldPercent::~AdjustPlayerTargetCitySpyYieldPercent() {
    /* XP2 assembly
    0x24323f0: push   rbx
    0x24323f1: mov    rbx,rdi
    0x24323f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24323f9: mov    rdi,rbx
    0x24323fc: pop    rbx
    0x24323fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24323f0);
}

// XP2 pending 0x249d560
AdjustPlayerTargetCitySpyYieldPercent::AdjustPlayerTargetCitySpyYieldPercent() {
    /* XP2 assembly
    0x249d560: push   rbx
    0x249d561: mov    rbx,rdi
    0x249d564: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249d569: mov    rax,QWORD PTR [rip+0x166d970]        # 3b0aee0 <vtable for GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent+0xcb4d8>
    0x249d570: add    rax,0x10
    0x249d574: mov    QWORD PTR [rbx],rax
    0x249d577: pop    rbx
    0x249d578: ret
    */
    xp2::unimplemented(0x249d560);
}

} // namespace xp2::GameEffects::Effects
