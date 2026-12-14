#include "xp2/GameEffects/Effects/AdjustGreatPersonPointsRefundPercent.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234d460
const char * AdjustGreatPersonPointsRefundPercent::GetTypeName() {
    /* XP2 assembly
    0x234d460: lea    rax,[rip+0xb4a8fc]        # 2e97d63 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2633>
    0x234d467: ret
    */
    xp2::unimplemented(0x234d460);
}

// XP2 pending 0x234d470
void AdjustGreatPersonPointsRefundPercent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234d470: ret
    */
    xp2::unimplemented(0x234d470);
}

// XP2 pending 0x2431e60
AdjustGreatPersonPointsRefundPercent::~AdjustGreatPersonPointsRefundPercent() {
    /* XP2 assembly
    0x2431e60: push   rbx
    0x2431e61: mov    rbx,rdi
    0x2431e64: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431e69: mov    rdi,rbx
    0x2431e6c: pop    rbx
    0x2431e6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431e60);
}

// XP2 pending 0x248f600
AdjustGreatPersonPointsRefundPercent::AdjustGreatPersonPointsRefundPercent() {
    /* XP2 assembly
    0x248f600: push   rbx
    0x248f601: mov    rbx,rdi
    0x248f604: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x248f609: mov    rax,QWORD PTR [rip+0x1683758]        # 3b12d68 <vtable for GameEffects::Effects::AdjustGreatPersonPointsRefundPercent+0xd4ce0>
    0x248f610: add    rax,0x10
    0x248f614: mov    QWORD PTR [rbx],rax
    0x248f617: pop    rbx
    0x248f618: ret
    */
    xp2::unimplemented(0x248f600);
}

} // namespace xp2::GameEffects::Effects
