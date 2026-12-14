#include "xp2/GameEffects/Effects/AdjustUnitMoveAndAttack.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23598d0
const char * AdjustUnitMoveAndAttack::GetTypeName() {
    /* XP2 assembly
    0x23598d0: lea    rax,[rip+0xab9b52]        # 2e13429 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1979>
    0x23598d7: ret
    */
    xp2::unimplemented(0x23598d0);
}

// XP2 pending 0x23598e0
void AdjustUnitMoveAndAttack::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23598e0: ret
    */
    xp2::unimplemented(0x23598e0);
}

// XP2 pending 0x2433330
AdjustUnitMoveAndAttack::~AdjustUnitMoveAndAttack() {
    /* XP2 assembly
    0x2433330: push   rbx
    0x2433331: mov    rbx,rdi
    0x2433334: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433339: mov    rdi,rbx
    0x243333c: pop    rbx
    0x243333d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433330);
}

// XP2 pending 0x24c1e40
AdjustUnitMoveAndAttack::AdjustUnitMoveAndAttack() {
    /* XP2 assembly
    0x24c1e40: push   rbx
    0x24c1e41: mov    rbx,rdi
    0x24c1e44: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c1e49: mov    rax,QWORD PTR [rip+0x1651fb0]        # 3b13e00 <vtable for GameEffects::Effects::AdjustUnitMoveAndAttack+0xd0148>
    0x24c1e50: add    rax,0x10
    0x24c1e54: mov    QWORD PTR [rbx],rax
    0x24c1e57: pop    rbx
    0x24c1e58: ret
    */
    xp2::unimplemented(0x24c1e40);
}

} // namespace xp2::GameEffects::Effects
