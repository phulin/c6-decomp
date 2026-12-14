#include "xp2/GameEffects/Effects/AdjustUnitGrantExperience.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2357bb0
const char * AdjustUnitGrantExperience::GetTypeName() {
    /* XP2 assembly
    0x2357bb0: lea    rax,[rip+0xabb6b4]        # 2e1326b <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x17bb>
    0x2357bb7: ret
    */
    xp2::unimplemented(0x2357bb0);
}

// XP2 pending 0x2357bc0
void AdjustUnitGrantExperience::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2357bc0: ret
    */
    xp2::unimplemented(0x2357bc0);
}

// XP2 pending 0x2433060
AdjustUnitGrantExperience::~AdjustUnitGrantExperience() {
    /* XP2 assembly
    0x2433060: push   rbx
    0x2433061: mov    rbx,rdi
    0x2433064: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433069: mov    rdi,rbx
    0x243306c: pop    rbx
    0x243306d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433060);
}

// XP2 pending 0x24bad50
AdjustUnitGrantExperience::AdjustUnitGrantExperience() {
    /* XP2 assembly
    0x24bad50: push   rbx
    0x24bad51: mov    rbx,rdi
    0x24bad54: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24bad59: mov    rax,QWORD PTR [rip+0x164c708]        # 3b07468 <vtable for GameEffects::Effects::AdjustUnitGrantExperience+0xc44d0>
    0x24bad60: add    rax,0x10
    0x24bad64: mov    QWORD PTR [rbx],rax
    0x24bad67: pop    rbx
    0x24bad68: ret
    */
    xp2::unimplemented(0x24bad50);
}

} // namespace xp2::GameEffects::Effects
