#include "xp2/GameEffects/Effects/AdjustPlayerYieldModifierPerTributary.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2352c70
const char * AdjustPlayerYieldModifierPerTributary::GetTypeName() {
    /* XP2 assembly
    0x2352c70: lea    rax,[rip+0xac016c]        # 2e12de3 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1333>
    0x2352c77: ret
    */
    xp2::unimplemented(0x2352c70);
}

// XP2 pending 0x2352c80
void AdjustPlayerYieldModifierPerTributary::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2352c80: ret
    */
    xp2::unimplemented(0x2352c80);
}

// XP2 pending 0x2432760
AdjustPlayerYieldModifierPerTributary::~AdjustPlayerYieldModifierPerTributary() {
    /* XP2 assembly
    0x2432760: push   rbx
    0x2432761: mov    rbx,rdi
    0x2432764: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432769: mov    rdi,rbx
    0x243276c: pop    rbx
    0x243276d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432760);
}

// XP2 pending 0x24a6630
AdjustPlayerYieldModifierPerTributary::AdjustPlayerYieldModifierPerTributary() {
    /* XP2 assembly
    0x24a6630: push   rbx
    0x24a6631: mov    rbx,rdi
    0x24a6634: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a6639: mov    rax,QWORD PTR [rip+0x1671108]        # 3b17748 <vtable for GameEffects::Effects::AdjustPlayerYieldModifierPerTributary+0xd6d00>
    0x24a6640: add    rax,0x10
    0x24a6644: mov    QWORD PTR [rbx],rax
    0x24a6647: pop    rbx
    0x24a6648: ret
    */
    xp2::unimplemented(0x24a6630);
}

} // namespace xp2::GameEffects::Effects
