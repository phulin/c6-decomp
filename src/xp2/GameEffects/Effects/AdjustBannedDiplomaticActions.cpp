#include "xp2/GameEffects/Effects/AdjustBannedDiplomaticActions.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23cde30
const char * AdjustBannedDiplomaticActions::GetTypeName() {
    /* XP2 assembly
    0x23cde30: lea    rax,[rip+0xad430a]        # 2ea2141 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xca11>
    0x23cde37: ret
    */
    xp2::unimplemented(0x23cde30);
}

// XP2 pending 0x23cde40
void AdjustBannedDiplomaticActions::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cde40: ret
    */
    xp2::unimplemented(0x23cde40);
}

// XP2 pending 0x24374b0
AdjustBannedDiplomaticActions::~AdjustBannedDiplomaticActions() {
    /* XP2 assembly
    0x24374b0: push   rbx
    0x24374b1: mov    rbx,rdi
    0x24374b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24374b9: mov    rdi,rbx
    0x24374bc: pop    rbx
    0x24374bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24374b0);
}

// XP2 pending 0x25e69b0
AdjustBannedDiplomaticActions::AdjustBannedDiplomaticActions() {
    /* XP2 assembly
    0x25e69b0: push   rbx
    0x25e69b1: mov    rbx,rdi
    0x25e69b4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25e69b9: mov    rax,QWORD PTR [rip+0x151fe28]        # 3b067e8 <vtable for GameEffects::Effects::AdjustBannedDiplomaticActions+0xae440>
    0x25e69c0: add    rax,0x10
    0x25e69c4: mov    QWORD PTR [rbx],rax
    0x25e69c7: pop    rbx
    0x25e69c8: ret
    */
    xp2::unimplemented(0x25e69b0);
}

} // namespace xp2::GameEffects::Effects
