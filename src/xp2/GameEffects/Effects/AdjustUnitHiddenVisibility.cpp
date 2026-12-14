#include "xp2/GameEffects/Effects/AdjustUnitHiddenVisibility.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2358680
const char * AdjustUnitHiddenVisibility::GetTypeName() {
    /* XP2 assembly
    0x2358680: lea    rax,[rip+0xb4091b]        # 2e98fa2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3872>
    0x2358687: ret
    */
    xp2::unimplemented(0x2358680);
}

// XP2 pending 0x2358690
void AdjustUnitHiddenVisibility::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2358690: ret
    */
    xp2::unimplemented(0x2358690);
}

// XP2 pending 0x2433140
AdjustUnitHiddenVisibility::~AdjustUnitHiddenVisibility() {
    /* XP2 assembly
    0x2433140: push   rbx
    0x2433141: mov    rbx,rdi
    0x2433144: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433149: mov    rdi,rbx
    0x243314c: pop    rbx
    0x243314d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433140);
}

// XP2 pending 0x24bd2f0
AdjustUnitHiddenVisibility::AdjustUnitHiddenVisibility() {
    /* XP2 assembly
    0x24bd2f0: push   rbx
    0x24bd2f1: mov    rbx,rdi
    0x24bd2f4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24bd2f9: mov    rax,QWORD PTR [rip+0x165a4e0]        # 3b177e0 <vtable for GameEffects::Effects::AdjustUnitHiddenVisibility+0xd43e8>
    0x24bd300: add    rax,0x10
    0x24bd304: mov    QWORD PTR [rbx],rax
    0x24bd307: pop    rbx
    0x24bd308: ret
    */
    xp2::unimplemented(0x24bd2f0);
}

} // namespace xp2::GameEffects::Effects
