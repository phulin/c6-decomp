#include "xp2/GameEffects/Effects/AdjustPlayerTourismFavor.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d5510
const char * AdjustPlayerTourismFavor::GetTypeName() {
    /* XP2 assembly
    0x23d5510: lea    rax,[rip+0xace075]        # 2ea358c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xde5c>
    0x23d5517: ret
    */
    xp2::unimplemented(0x23d5510);
}

// XP2 pending 0x23d5520
void AdjustPlayerTourismFavor::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d5520: ret
    */
    xp2::unimplemented(0x23d5520);
}

// XP2 pending 0x24380e0
AdjustPlayerTourismFavor::~AdjustPlayerTourismFavor() {
    /* XP2 assembly
    0x24380e0: push   rbx
    0x24380e1: mov    rbx,rdi
    0x24380e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24380e9: mov    rdi,rbx
    0x24380ec: pop    rbx
    0x24380ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24380e0);
}

// XP2 pending 0x2606c60
AdjustPlayerTourismFavor::AdjustPlayerTourismFavor() {
    /* XP2 assembly
    0x2606c60: push   rbx
    0x2606c61: mov    rbx,rdi
    0x2606c64: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2606c69: mov    rax,QWORD PTR [rip+0x151a2d8]        # 3b20f48 <vtable for GameEffects::Effects::AdjustPlayerTourismFavor+0xc5040>
    0x2606c70: add    rax,0x10
    0x2606c74: mov    QWORD PTR [rbx],rax
    0x2606c77: pop    rbx
    0x2606c78: ret
    */
    xp2::unimplemented(0x2606c60);
}

} // namespace xp2::GameEffects::Effects
