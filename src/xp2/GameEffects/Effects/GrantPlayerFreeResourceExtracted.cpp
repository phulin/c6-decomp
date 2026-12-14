#include "xp2/GameEffects/Effects/GrantPlayerFreeResourceExtracted.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23dcef0
const char * GrantPlayerFreeResourceExtracted::GetTypeName() {
    /* XP2 assembly
    0x23dcef0: lea    rax,[rip+0xac761f]        # 2ea4516 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xede6>
    0x23dcef7: ret
    */
    xp2::unimplemented(0x23dcef0);
}

// XP2 pending 0x23dcf00
void GrantPlayerFreeResourceExtracted::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23dcf00: ret
    */
    xp2::unimplemented(0x23dcf00);
}

// XP2 pending 0x2438ba0
GrantPlayerFreeResourceExtracted::~GrantPlayerFreeResourceExtracted() {
    /* XP2 assembly
    0x2438ba0: push   rbx
    0x2438ba1: mov    rbx,rdi
    0x2438ba4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438ba9: mov    rdi,rbx
    0x2438bac: pop    rbx
    0x2438bad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438ba0);
}

// XP2 pending 0x261f520
GrantPlayerFreeResourceExtracted::GrantPlayerFreeResourceExtracted() {
    /* XP2 assembly
    0x261f520: push   rbx
    0x261f521: mov    rbx,rdi
    0x261f524: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x261f529: mov    rax,QWORD PTR [rip+0x1500ad8]        # 3b20008 <vtable for GameEffects::Effects::GrantPlayerFreeResourceExtracted+0xc1290>
    0x261f530: add    rax,0x10
    0x261f534: mov    QWORD PTR [rbx],rax
    0x261f537: pop    rbx
    0x261f538: ret
    */
    xp2::unimplemented(0x261f520);
}

} // namespace xp2::GameEffects::Effects
