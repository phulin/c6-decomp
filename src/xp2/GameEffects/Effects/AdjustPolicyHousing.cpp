#include "xp2/GameEffects/Effects/AdjustPolicyHousing.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2353400
const char * AdjustPolicyHousing::GetTypeName() {
    /* XP2 assembly
    0x2353400: lea    rax,[rip+0xabfb07]        # 2e12f0e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x145e>
    0x2353407: ret
    */
    xp2::unimplemented(0x2353400);
}

// XP2 pending 0x2353410
void AdjustPolicyHousing::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2353410: ret
    */
    xp2::unimplemented(0x2353410);
}

// XP2 pending 0x2432810
AdjustPolicyHousing::~AdjustPolicyHousing() {
    /* XP2 assembly
    0x2432810: push   rbx
    0x2432811: mov    rbx,rdi
    0x2432814: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432819: mov    rdi,rbx
    0x243281c: pop    rbx
    0x243281d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432810);
}

// XP2 pending 0x24a7ec0
AdjustPolicyHousing::AdjustPolicyHousing() {
    /* XP2 assembly
    0x24a7ec0: push   rbx
    0x24a7ec1: mov    rbx,rdi
    0x24a7ec4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24a7ec9: mov    rax,QWORD PTR [rip+0x1665708]        # 3b0d5d8 <vtable for GameEffects::Effects::AdjustPolicyHousing+0xcc920>
    0x24a7ed0: add    rax,0x10
    0x24a7ed4: mov    QWORD PTR [rbx],rax
    0x24a7ed7: pop    rbx
    0x24a7ed8: ret
    */
    xp2::unimplemented(0x24a7ec0);
}

} // namespace xp2::GameEffects::Effects
