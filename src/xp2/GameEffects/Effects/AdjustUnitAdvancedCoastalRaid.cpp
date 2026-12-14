#include "xp2/GameEffects/Effects/AdjustUnitAdvancedCoastalRaid.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d75f0
const char * AdjustUnitAdvancedCoastalRaid::GetTypeName() {
    /* XP2 assembly
    0x23d75f0: lea    rax,[rip+0xacc575]        # 2ea3b6c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe43c>
    0x23d75f7: ret
    */
    xp2::unimplemented(0x23d75f0);
}

// XP2 pending 0x23d7600
void AdjustUnitAdvancedCoastalRaid::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d7600: ret
    */
    xp2::unimplemented(0x23d7600);
}

// XP2 pending 0x2438440
AdjustUnitAdvancedCoastalRaid::~AdjustUnitAdvancedCoastalRaid() {
    /* XP2 assembly
    0x2438440: push   rbx
    0x2438441: mov    rbx,rdi
    0x2438444: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438449: mov    rdi,rbx
    0x243844c: pop    rbx
    0x243844d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438440);
}

// XP2 pending 0x260fd80
AdjustUnitAdvancedCoastalRaid::AdjustUnitAdvancedCoastalRaid() {
    /* XP2 assembly
    0x260fd80: push   rbx
    0x260fd81: mov    rbx,rdi
    0x260fd84: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x260fd89: mov    rax,QWORD PTR [rip+0x150a098]        # 3b19e28 <vtable for GameEffects::Effects::AdjustUnitAdvancedCoastalRaid+0xbce40>
    0x260fd90: add    rax,0x10
    0x260fd94: mov    QWORD PTR [rbx],rax
    0x260fd97: pop    rbx
    0x260fd98: ret
    */
    xp2::unimplemented(0x260fd80);
}

} // namespace xp2::GameEffects::Effects
