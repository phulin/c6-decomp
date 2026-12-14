#include "xp2/GameEffects/Effects/AdjustUnitIgnoreTerrainCost.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2358c00
const char * AdjustUnitIgnoreTerrainCost::GetTypeName() {
    /* XP2 assembly
    0x2358c00: lea    rax,[rip+0xaba688]        # 2e1328f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x17df>
    0x2358c07: ret
    */
    xp2::unimplemented(0x2358c00);
}

// XP2 pending 0x2358c10
void AdjustUnitIgnoreTerrainCost::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2358c10: ret
    */
    xp2::unimplemented(0x2358c10);
}

// XP2 pending 0x2433200
AdjustUnitIgnoreTerrainCost::~AdjustUnitIgnoreTerrainCost() {
    /* XP2 assembly
    0x2433200: push   rbx
    0x2433201: mov    rbx,rdi
    0x2433204: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433209: mov    rdi,rbx
    0x243320c: pop    rbx
    0x243320d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433200);
}

// XP2 pending 0x24bf330
AdjustUnitIgnoreTerrainCost::AdjustUnitIgnoreTerrainCost() {
    /* XP2 assembly
    0x24bf330: push   rbx
    0x24bf331: mov    rbx,rdi
    0x24bf334: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24bf339: mov    rax,QWORD PTR [rip+0x1651d00]        # 3b11040 <vtable for GameEffects::Effects::AdjustUnitIgnoreTerrainCost+0xcd888>
    0x24bf340: add    rax,0x10
    0x24bf344: mov    QWORD PTR [rbx],rax
    0x24bf347: pop    rbx
    0x24bf348: ret
    */
    xp2::unimplemented(0x24bf330);
}

} // namespace xp2::GameEffects::Effects
