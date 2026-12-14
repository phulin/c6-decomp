#include "xp2/GameEffects/Effects/AdjustUnitMovement.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2359990
const char * AdjustUnitMovement::GetTypeName() {
    /* XP2 assembly
    0x2359990: lea    rax,[rip+0xab991f]        # 2e132b6 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1806>
    0x2359997: ret
    */
    xp2::unimplemented(0x2359990);
}

// XP2 pending 0x23599a0
void AdjustUnitMovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23599a0: ret
    */
    xp2::unimplemented(0x23599a0);
}

// XP2 pending 0x2433350
AdjustUnitMovement::~AdjustUnitMovement() {
    /* XP2 assembly
    0x2433350: push   rbx
    0x2433351: mov    rbx,rdi
    0x2433354: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433359: mov    rdi,rbx
    0x243335c: pop    rbx
    0x243335d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433350);
}

// XP2 pending 0x24c23a0
AdjustUnitMovement::AdjustUnitMovement() {
    /* XP2 assembly
    0x24c23a0: push   rbx
    0x24c23a1: mov    rbx,rdi
    0x24c23a4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c23a9: mov    rax,QWORD PTR [rip+0x16474a0]        # 3b09850 <vtable for GameEffects::Effects::AdjustUnitMovement+0xc5af8>
    0x24c23b0: add    rax,0x10
    0x24c23b4: mov    QWORD PTR [rbx],rax
    0x24c23b7: pop    rbx
    0x24c23b8: ret
    */
    xp2::unimplemented(0x24c23a0);
}

} // namespace xp2::GameEffects::Effects
