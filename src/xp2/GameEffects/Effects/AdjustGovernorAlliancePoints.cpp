#include "xp2/GameEffects/Effects/AdjustGovernorAlliancePoints.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d0d70
const char * AdjustGovernorAlliancePoints::GetTypeName() {
    /* XP2 assembly
    0x23d0d70: lea    rax,[rip+0xad1beb]        # 2ea2962 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd232>
    0x23d0d77: ret
    */
    xp2::unimplemented(0x23d0d70);
}

// XP2 pending 0x23d0d80
void AdjustGovernorAlliancePoints::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d0d80: ret
    */
    xp2::unimplemented(0x23d0d80);
}

// XP2 pending 0x24379e0
AdjustGovernorAlliancePoints::~AdjustGovernorAlliancePoints() {
    /* XP2 assembly
    0x24379e0: push   rbx
    0x24379e1: mov    rbx,rdi
    0x24379e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24379e9: mov    rdi,rbx
    0x24379ec: pop    rbx
    0x24379ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24379e0);
}

// XP2 pending 0x25f42f0
AdjustGovernorAlliancePoints::AdjustGovernorAlliancePoints() {
    /* XP2 assembly
    0x25f42f0: push   rbx
    0x25f42f1: mov    rbx,rdi
    0x25f42f4: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x25f42f9: mov    rax,QWORD PTR [rip+0x1527590]        # 3b1b890 <vtable for GameEffects::Effects::AdjustGovernorAlliancePoints+0xc1c08>
    0x25f4300: add    rax,0x10
    0x25f4304: mov    QWORD PTR [rbx],rax
    0x25f4307: pop    rbx
    0x25f4308: ret
    */
    xp2::unimplemented(0x25f42f0);
}

} // namespace xp2::GameEffects::Effects
