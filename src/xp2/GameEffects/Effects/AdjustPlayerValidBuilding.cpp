#include "xp2/GameEffects/Effects/AdjustPlayerValidBuilding.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2352050
void AdjustPlayerValidBuilding::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2352050: ret
    */
    xp2::unimplemented(0x2352050);
}

// XP2 pending 0x2432610
AdjustPlayerValidBuilding::~AdjustPlayerValidBuilding() {
    /* XP2 assembly
    0x2432610: push   rbx
    0x2432611: mov    rbx,rdi
    0x2432614: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432619: mov    rdi,rbx
    0x243261c: pop    rbx
    0x243261d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432610);
}

} // namespace xp2::GameEffects::Effects
