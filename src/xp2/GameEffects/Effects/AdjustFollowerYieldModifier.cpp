#include "xp2/GameEffects/Effects/AdjustFollowerYieldModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234c3e0
const char * AdjustFollowerYieldModifier::GetTypeName() {
    /* XP2 assembly
    0x234c3e0: lea    rax,[rip+0xb4b7ce]        # 2e97bb5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2485>
    0x234c3e7: ret
    */
    xp2::unimplemented(0x234c3e0);
}

// XP2 pending 0x234c3f0
void AdjustFollowerYieldModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234c3f0: ret
    */
    xp2::unimplemented(0x234c3f0);
}

// XP2 pending 0x2431c80
AdjustFollowerYieldModifier::~AdjustFollowerYieldModifier() {
    /* XP2 assembly
    0x2431c80: push   rbx
    0x2431c81: mov    rbx,rdi
    0x2431c84: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431c89: mov    rdi,rbx
    0x2431c8c: pop    rbx
    0x2431c8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431c80);
}

// XP2 pending 0x248a500
AdjustFollowerYieldModifier::AdjustFollowerYieldModifier() {
    /* XP2 assembly
    0x248a500: push   rbx
    0x248a501: mov    rbx,rdi
    0x248a504: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x248a509: mov    rax,QWORD PTR [rip+0x1696ed0]        # 3b213e0 <vtable for GameEffects::Effects::AdjustFollowerYieldModifier+0xe3cd8>
    0x248a510: add    rax,0x10
    0x248a514: mov    QWORD PTR [rbx],rax
    0x248a517: pop    rbx
    0x248a518: ret
    */
    xp2::unimplemented(0x248a500);
}

} // namespace xp2::GameEffects::Effects
