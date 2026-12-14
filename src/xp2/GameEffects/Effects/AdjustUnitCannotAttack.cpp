#include "xp2/GameEffects/Effects/AdjustUnitCannotAttack.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2355b10
const char * AdjustUnitCannotAttack::GetTypeName() {
    /* XP2 assembly
    0x2355b10: lea    rax,[rip+0xabd63e]        # 2e13155 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x16a5>
    0x2355b17: ret
    */
    xp2::unimplemented(0x2355b10);
}

// XP2 pending 0x2355b20
void AdjustUnitCannotAttack::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2355b20: ret
    */
    xp2::unimplemented(0x2355b20);
}

// XP2 pending 0x2432ca0
AdjustUnitCannotAttack::~AdjustUnitCannotAttack() {
    /* XP2 assembly
    0x2432ca0: push   rbx
    0x2432ca1: mov    rbx,rdi
    0x2432ca4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432ca9: mov    rdi,rbx
    0x2432cac: pop    rbx
    0x2432cad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432ca0);
}

// XP2 pending 0x24b2c20
AdjustUnitCannotAttack::AdjustUnitCannotAttack() {
    /* XP2 assembly
    0x24b2c20: push   rbx
    0x24b2c21: mov    rbx,rdi
    0x24b2c24: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b2c29: mov    rax,QWORD PTR [rip+0x1656a68]        # 3b09698 <vtable for GameEffects::Effects::AdjustUnitCannotAttack+0xc7600>
    0x24b2c30: add    rax,0x10
    0x24b2c34: mov    QWORD PTR [rbx],rax
    0x24b2c37: pop    rbx
    0x24b2c38: ret
    */
    xp2::unimplemented(0x24b2c20);
}

} // namespace xp2::GameEffects::Effects
