#include "xp2/GameEffects/Effects/AdjustAnyoneCondemnsFavor.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23cd9a0
const char * AdjustAnyoneCondemnsFavor::GetTypeName() {
    /* XP2 assembly
    0x23cd9a0: lea    rax,[rip+0xad4712]        # 2ea20b9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc989>
    0x23cd9a7: ret
    */
    xp2::unimplemented(0x23cd9a0);
}

// XP2 pending 0x23cd9b0
void AdjustAnyoneCondemnsFavor::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cd9b0: ret
    */
    xp2::unimplemented(0x23cd9b0);
}

// XP2 pending 0x2437430
AdjustAnyoneCondemnsFavor::~AdjustAnyoneCondemnsFavor() {
    /* XP2 assembly
    0x2437430: push   rbx
    0x2437431: mov    rbx,rdi
    0x2437434: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437439: mov    rdi,rbx
    0x243743c: pop    rbx
    0x243743d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437430);
}

// XP2 pending 0x25e5430
AdjustAnyoneCondemnsFavor::AdjustAnyoneCondemnsFavor() {
    /* XP2 assembly
    0x25e5430: push   rbx
    0x25e5431: mov    rbx,rdi
    0x25e5434: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x25e5439: mov    rax,QWORD PTR [rip+0x153b0d0]        # 3b20510 <vtable for GameEffects::Effects::AdjustAnyoneCondemnsFavor+0xc83d8>
    0x25e5440: add    rax,0x10
    0x25e5444: mov    QWORD PTR [rbx],rax
    0x25e5447: pop    rbx
    0x25e5448: ret
    */
    xp2::unimplemented(0x25e5430);
}

} // namespace xp2::GameEffects::Effects
