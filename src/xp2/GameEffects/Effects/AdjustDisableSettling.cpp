#include "xp2/GameEffects/Effects/AdjustDisableSettling.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a4930
const char * AdjustDisableSettling::GetTypeName() {
    /* XP2 assembly
    0x23a4930: lea    rax,[rip+0xaf97eb]        # 2e9e122 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x89f2>
    0x23a4937: ret
    */
    xp2::unimplemented(0x23a4930);
}

// XP2 pending 0x23a4940
void AdjustDisableSettling::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a4940: ret
    */
    xp2::unimplemented(0x23a4940);
}

// XP2 pending 0x2435dc0
AdjustDisableSettling::~AdjustDisableSettling() {
    /* XP2 assembly
    0x2435dc0: push   rbx
    0x2435dc1: mov    rbx,rdi
    0x2435dc4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435dc9: mov    rdi,rbx
    0x2435dcc: pop    rbx
    0x2435dcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435dc0);
}

// XP2 pending 0x2581930
AdjustDisableSettling::AdjustDisableSettling() {
    /* XP2 assembly
    0x2581930: push   rbx
    0x2581931: mov    rbx,rdi
    0x2581934: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2581939: mov    rax,QWORD PTR [rip+0x158d810]        # 3b0f150 <vtable for GameEffects::Effects::AdjustDisableSettling+0xbd978>
    0x2581940: add    rax,0x10
    0x2581944: mov    QWORD PTR [rbx],rax
    0x2581947: pop    rbx
    0x2581948: ret
    */
    xp2::unimplemented(0x2581930);
}

} // namespace xp2::GameEffects::Effects
