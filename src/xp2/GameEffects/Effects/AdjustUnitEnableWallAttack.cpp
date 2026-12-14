#include "xp2/GameEffects/Effects/AdjustUnitEnableWallAttack.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2356e00
const char * AdjustUnitEnableWallAttack::GetTypeName() {
    /* XP2 assembly
    0x2356e00: lea    rax,[rip+0xabc3c8]        # 2e131cf <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x171f>
    0x2356e07: ret
    */
    xp2::unimplemented(0x2356e00);
}

// XP2 pending 0x2356e10
void AdjustUnitEnableWallAttack::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2356e10: ret
    */
    xp2::unimplemented(0x2356e10);
}

// XP2 pending 0x2432e00
AdjustUnitEnableWallAttack::~AdjustUnitEnableWallAttack() {
    /* XP2 assembly
    0x2432e00: push   rbx
    0x2432e01: mov    rbx,rdi
    0x2432e04: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432e09: mov    rdi,rbx
    0x2432e0c: pop    rbx
    0x2432e0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432e00);
}

// XP2 pending 0x24b5760
AdjustUnitEnableWallAttack::AdjustUnitEnableWallAttack() {
    /* XP2 assembly
    0x24b5760: push   rbx
    0x24b5761: mov    rbx,rdi
    0x24b5764: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b5769: mov    rax,QWORD PTR [rip+0x1656178]        # 3b0b8e8 <vtable for GameEffects::Effects::AdjustUnitEnableWallAttack+0xc9350>
    0x24b5770: add    rax,0x10
    0x24b5774: mov    QWORD PTR [rbx],rax
    0x24b5777: pop    rbx
    0x24b5778: ret
    */
    xp2::unimplemented(0x24b5760);
}

} // namespace xp2::GameEffects::Effects
