#include "xp2/GameEffects/Effects/AdjustResourceYieldByCount.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2353da0
const char * AdjustResourceYieldByCount::GetTypeName() {
    /* XP2 assembly
    0x2353da0: lea    rax,[rip+0xb44ae4]        # 2e9888b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x315b>
    0x2353da7: ret
    */
    xp2::unimplemented(0x2353da0);
}

// XP2 pending 0x2353db0
void AdjustResourceYieldByCount::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2353db0: ret
    */
    xp2::unimplemented(0x2353db0);
}

// XP2 pending 0x2432940
AdjustResourceYieldByCount::~AdjustResourceYieldByCount() {
    /* XP2 assembly
    0x2432940: push   rbx
    0x2432941: mov    rbx,rdi
    0x2432944: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432949: mov    rdi,rbx
    0x243294c: pop    rbx
    0x243294d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432940);
}

// XP2 pending 0x24aa9c0
AdjustResourceYieldByCount::AdjustResourceYieldByCount() {
    /* XP2 assembly
    0x24aa9c0: push   rbx
    0x24aa9c1: mov    rbx,rdi
    0x24aa9c4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24aa9c9: mov    rax,QWORD PTR [rip+0x166c720]        # 3b170f0 <vtable for GameEffects::Effects::AdjustResourceYieldByCount+0xd5f48>
    0x24aa9d0: add    rax,0x10
    0x24aa9d4: mov    QWORD PTR [rbx],rax
    0x24aa9d7: pop    rbx
    0x24aa9d8: ret
    */
    xp2::unimplemented(0x24aa9c0);
}

} // namespace xp2::GameEffects::Effects
