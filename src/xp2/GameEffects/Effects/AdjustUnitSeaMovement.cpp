#include "xp2/GameEffects/Effects/AdjustUnitSeaMovement.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x235b100
const char * AdjustUnitSeaMovement::GetTypeName() {
    /* XP2 assembly
    0x235b100: lea    rax,[rip+0xab83ff]        # 2e13506 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1a56>
    0x235b107: ret
    */
    xp2::unimplemented(0x235b100);
}

// XP2 pending 0x235b110
void AdjustUnitSeaMovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235b110: ret
    */
    xp2::unimplemented(0x235b110);
}

// XP2 pending 0x2433640
AdjustUnitSeaMovement::~AdjustUnitSeaMovement() {
    /* XP2 assembly
    0x2433640: push   rbx
    0x2433641: mov    rbx,rdi
    0x2433644: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433649: mov    rdi,rbx
    0x243364c: pop    rbx
    0x243364d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433640);
}

// XP2 pending 0x24c7ad0
AdjustUnitSeaMovement::AdjustUnitSeaMovement() {
    /* XP2 assembly
    0x24c7ad0: push   rbx
    0x24c7ad1: mov    rbx,rdi
    0x24c7ad4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c7ad9: mov    rax,QWORD PTR [rip+0x1650c18]        # 3b186f8 <vtable for GameEffects::Effects::AdjustUnitSeaMovement+0xd3fb0>
    0x24c7ae0: add    rax,0x10
    0x24c7ae4: mov    QWORD PTR [rbx],rax
    0x24c7ae7: pop    rbx
    0x24c7ae8: ret
    */
    xp2::unimplemented(0x24c7ad0);
}

} // namespace xp2::GameEffects::Effects
