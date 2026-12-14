#include "xp2/GameEffects/Effects/AdjustUnitClearTerrainStartMovement.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2355be0
const char * AdjustUnitClearTerrainStartMovement::GetTypeName() {
    /* XP2 assembly
    0x2355be0: lea    rax,[rip+0xabd58f]        # 2e13176 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x16c6>
    0x2355be7: ret
    */
    xp2::unimplemented(0x2355be0);
}

// XP2 pending 0x2355bf0
void AdjustUnitClearTerrainStartMovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2355bf0: ret
    */
    xp2::unimplemented(0x2355bf0);
}

// XP2 pending 0x2432cc0
AdjustUnitClearTerrainStartMovement::~AdjustUnitClearTerrainStartMovement() {
    /* XP2 assembly
    0x2432cc0: push   rbx
    0x2432cc1: mov    rbx,rdi
    0x2432cc4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432cc9: mov    rdi,rbx
    0x2432ccc: pop    rbx
    0x2432ccd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432cc0);
}

// XP2 pending 0x24b3180
AdjustUnitClearTerrainStartMovement::AdjustUnitClearTerrainStartMovement() {
    /* XP2 assembly
    0x24b3180: push   rbx
    0x24b3181: mov    rbx,rdi
    0x24b3184: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b3189: mov    rax,QWORD PTR [rip+0x166ba20]        # 3b1ebb0 <vtable for GameEffects::Effects::AdjustUnitClearTerrainStartMovement+0xdca78>
    0x24b3190: add    rax,0x10
    0x24b3194: mov    QWORD PTR [rbx],rax
    0x24b3197: pop    rbx
    0x24b3198: ret
    */
    xp2::unimplemented(0x24b3180);
}

} // namespace xp2::GameEffects::Effects
