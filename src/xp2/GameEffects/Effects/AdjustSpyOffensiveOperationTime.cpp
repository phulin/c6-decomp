#include "xp2/GameEffects/Effects/AdjustSpyOffensiveOperationTime.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a8720
const char * AdjustSpyOffensiveOperationTime::GetTypeName() {
    /* XP2 assembly
    0x23a8720: lea    rax,[rip+0xaf663d]        # 2e9ed64 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9634>
    0x23a8727: ret
    */
    xp2::unimplemented(0x23a8720);
}

// XP2 pending 0x23a8730
void AdjustSpyOffensiveOperationTime::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a8730: ret
    */
    xp2::unimplemented(0x23a8730);
}

// XP2 pending 0x2436410
AdjustSpyOffensiveOperationTime::~AdjustSpyOffensiveOperationTime() {
    /* XP2 assembly
    0x2436410: push   rbx
    0x2436411: mov    rbx,rdi
    0x2436414: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436419: mov    rdi,rbx
    0x243641c: pop    rbx
    0x243641d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436410);
}

// XP2 pending 0x2592210
AdjustSpyOffensiveOperationTime::AdjustSpyOffensiveOperationTime() {
    /* XP2 assembly
    0x2592210: push   rbx
    0x2592211: mov    rbx,rdi
    0x2592214: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2592219: mov    rax,QWORD PTR [rip+0x157c4e0]        # 3b0e700 <vtable for GameEffects::Effects::AdjustSpyOffensiveOperationTime+0xbb068>
    0x2592220: add    rax,0x10
    0x2592224: mov    QWORD PTR [rbx],rax
    0x2592227: pop    rbx
    0x2592228: ret
    */
    xp2::unimplemented(0x2592210);
}

} // namespace xp2::GameEffects::Effects
