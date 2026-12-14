#include "xp2/GameEffects/Effects/AdjustUnitBypassWalls.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2355a40
const char * AdjustUnitBypassWalls::GetTypeName() {
    /* XP2 assembly
    0x2355a40: lea    rax,[rip+0xabd6ee]        # 2e13135 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1685>
    0x2355a47: ret
    */
    xp2::unimplemented(0x2355a40);
}

// XP2 pending 0x2355a50
void AdjustUnitBypassWalls::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2355a50: ret
    */
    xp2::unimplemented(0x2355a50);
}

// XP2 pending 0x2432c80
AdjustUnitBypassWalls::~AdjustUnitBypassWalls() {
    /* XP2 assembly
    0x2432c80: push   rbx
    0x2432c81: mov    rbx,rdi
    0x2432c84: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432c89: mov    rdi,rbx
    0x2432c8c: pop    rbx
    0x2432c8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432c80);
}

// XP2 pending 0x24b26c0
AdjustUnitBypassWalls::AdjustUnitBypassWalls() {
    /* XP2 assembly
    0x24b26c0: push   rbx
    0x24b26c1: mov    rbx,rdi
    0x24b26c4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b26c9: mov    rax,QWORD PTR [rip+0x16686f8]        # 3b1adc8 <vtable for GameEffects::Effects::AdjustUnitBypassWalls+0xd8dd0>
    0x24b26d0: add    rax,0x10
    0x24b26d4: mov    QWORD PTR [rbx],rax
    0x24b26d7: pop    rbx
    0x24b26d8: ret
    */
    xp2::unimplemented(0x24b26c0);
}

} // namespace xp2::GameEffects::Effects
