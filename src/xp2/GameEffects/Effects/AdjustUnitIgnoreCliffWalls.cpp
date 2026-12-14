#include "xp2/GameEffects/Effects/AdjustUnitIgnoreCliffWalls.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2358850
const char * AdjustUnitIgnoreCliffWalls::GetTypeName() {
    /* XP2 assembly
    0x2358850: lea    rax,[rip+0xb4079f]        # 2e98ff6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x38c6>
    0x2358857: ret
    */
    xp2::unimplemented(0x2358850);
}

// XP2 pending 0x2358860
void AdjustUnitIgnoreCliffWalls::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2358860: ret
    */
    xp2::unimplemented(0x2358860);
}

// XP2 pending 0x2433180
AdjustUnitIgnoreCliffWalls::~AdjustUnitIgnoreCliffWalls() {
    /* XP2 assembly
    0x2433180: push   rbx
    0x2433181: mov    rbx,rdi
    0x2433184: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433189: mov    rdi,rbx
    0x243318c: pop    rbx
    0x243318d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433180);
}

// XP2 pending 0x24bddb0
AdjustUnitIgnoreCliffWalls::AdjustUnitIgnoreCliffWalls() {
    /* XP2 assembly
    0x24bddb0: push   rbx
    0x24bddb1: mov    rbx,rdi
    0x24bddb4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24bddb9: mov    rax,QWORD PTR [rip+0x165b038]        # 3b18df8 <vtable for GameEffects::Effects::AdjustUnitIgnoreCliffWalls+0xd58c0>
    0x24bddc0: add    rax,0x10
    0x24bddc4: mov    QWORD PTR [rbx],rax
    0x24bddc7: pop    rbx
    0x24bddc8: ret
    */
    xp2::unimplemented(0x24bddb0);
}

} // namespace xp2::GameEffects::Effects
