#include "xp2/GameEffects/Effects/AdjustUnitDamage.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23569b0
void AdjustUnitDamage::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23569b0: ret
    */
    xp2::unimplemented(0x23569b0);
}

// XP2 pending 0x2432d90
AdjustUnitDamage::~AdjustUnitDamage() {
    /* XP2 assembly
    0x2432d90: push   rbx
    0x2432d91: mov    rbx,rdi
    0x2432d94: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432d99: mov    rdi,rbx
    0x2432d9c: pop    rbx
    0x2432d9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432d90);
}

} // namespace xp2::GameEffects::Effects
