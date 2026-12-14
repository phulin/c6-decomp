#include "xp2/GameEffects/Effects/AdjustCorpsArmyPrereq.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2349bb0
const char * AdjustCorpsArmyPrereq::GetTypeName() {
    /* XP2 assembly
    0x2349bb0: lea    rax,[rip+0xb4dc65]        # 2e9781c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x20ec>
    0x2349bb7: ret
    */
    xp2::unimplemented(0x2349bb0);
}

// XP2 pending 0x2349bc0
void AdjustCorpsArmyPrereq::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2349bc0: ret
    */
    xp2::unimplemented(0x2349bc0);
}

// XP2 pending 0x24317d0
AdjustCorpsArmyPrereq::~AdjustCorpsArmyPrereq() {
    /* XP2 assembly
    0x24317d0: push   rbx
    0x24317d1: mov    rbx,rdi
    0x24317d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24317d9: mov    rdi,rbx
    0x24317dc: pop    rbx
    0x24317dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24317d0);
}

// XP2 pending 0x247fda0
AdjustCorpsArmyPrereq::AdjustCorpsArmyPrereq() {
    /* XP2 assembly
    0x247fda0: push   rbx
    0x247fda1: mov    rbx,rdi
    0x247fda4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x247fda9: mov    rax,QWORD PTR [rip+0x1688ac8]        # 3b08878 <vtable for GameEffects::Effects::AdjustCorpsArmyPrereq+0xcc4d0>
    0x247fdb0: add    rax,0x10
    0x247fdb4: mov    QWORD PTR [rbx],rax
    0x247fdb7: pop    rbx
    0x247fdb8: ret
    */
    xp2::unimplemented(0x247fda0);
}

} // namespace xp2::GameEffects::Effects
