#include "xp2/GameEffects/Effects/AdjustUnitBarbarianCombat.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23555b0
const char * AdjustUnitBarbarianCombat::GetTypeName() {
    /* XP2 assembly
    0x23555b0: lea    rax,[rip+0xabdb12]        # 2e130c9 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1619>
    0x23555b7: ret
    */
    xp2::unimplemented(0x23555b0);
}

// XP2 pending 0x23555c0
void AdjustUnitBarbarianCombat::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23555c0: ret
    */
    xp2::unimplemented(0x23555c0);
}

// XP2 pending 0x2432bf0
AdjustUnitBarbarianCombat::~AdjustUnitBarbarianCombat() {
    /* XP2 assembly
    0x2432bf0: push   rbx
    0x2432bf1: mov    rbx,rdi
    0x2432bf4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432bf9: mov    rdi,rbx
    0x2432bfc: pop    rbx
    0x2432bfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432bf0);
}

// XP2 pending 0x24b16a0
AdjustUnitBarbarianCombat::AdjustUnitBarbarianCombat() {
    /* XP2 assembly
    0x24b16a0: push   rbx
    0x24b16a1: mov    rbx,rdi
    0x24b16a4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b16a9: mov    rax,QWORD PTR [rip+0x16672a0]        # 3b18950 <vtable for GameEffects::Effects::AdjustUnitBarbarianCombat+0xd6b38>
    0x24b16b0: add    rax,0x10
    0x24b16b4: mov    QWORD PTR [rbx],rax
    0x24b16b7: pop    rbx
    0x24b16b8: ret
    */
    xp2::unimplemented(0x24b16a0);
}

} // namespace xp2::GameEffects::Effects
