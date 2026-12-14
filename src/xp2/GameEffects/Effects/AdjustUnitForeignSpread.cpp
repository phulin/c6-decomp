#include "xp2/GameEffects/Effects/AdjustUnitForeignSpread.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2357910
const char * AdjustUnitForeignSpread::GetTypeName() {
    /* XP2 assembly
    0x2357910: lea    rax,[rip+0xb4151d]        # 2e98e34 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3704>
    0x2357917: ret
    */
    xp2::unimplemented(0x2357910);
}

// XP2 pending 0x2357920
void AdjustUnitForeignSpread::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2357920: ret
    */
    xp2::unimplemented(0x2357920);
}

// XP2 pending 0x2432fd0
// XP2 pending 0x2433000
AdjustUnitForeignSpread::~AdjustUnitForeignSpread() {
    /* XP2 assembly
    0x2432fd0: push   rbx
    0x2432fd1: mov    rbx,rdi
    0x2432fd4: mov    rax,QWORD PTR [rip+0x16dcc5d]        # 3b0fc38 <vtable for GameEffects::Effects::AdjustUnitForeignSpread+0xcce80>
    0x2432fdb: add    rax,0x10
    0x2432fdf: mov    QWORD PTR [rbx],rax
    0x2432fe2: lea    rdi,[rbx+0x10]
    0x2432fe6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2432feb: mov    rdi,rbx
    0x2432fee: pop    rbx
    0x2432fef: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2433000: push   rbx
    0x2433001: mov    rbx,rdi
    0x2433004: call   1e07a50 <GameEffects::Effects::AdjustUnitForeignSpread::~AdjustUnitForeignSpread()@plt>
    0x2433009: mov    rdi,rbx
    0x243300c: pop    rbx
    0x243300d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432fd0);
}

// XP2 pending 0x24b9d30
AdjustUnitForeignSpread::AdjustUnitForeignSpread() {
    /* XP2 assembly
    0x24b9d30: push   rbx
    0x24b9d31: mov    rbx,rdi
    0x24b9d34: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b9d39: mov    rax,QWORD PTR [rip+0x1655ef8]        # 3b0fc38 <vtable for GameEffects::Effects::AdjustUnitForeignSpread+0xcce80>
    0x24b9d40: add    rax,0x10
    0x24b9d44: mov    QWORD PTR [rbx],rax
    0x24b9d47: xorps  xmm0,xmm0
    0x24b9d4a: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24b9d4e: pop    rbx
    0x24b9d4f: ret
    */
    xp2::unimplemented(0x24b9d30);
}

} // namespace xp2::GameEffects::Effects
