#include "xp2/GameEffects/Effects/AlliancePlayersShareSuzerain.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23aabf0
const char * AlliancePlayersShareSuzerain::GetTypeName() {
    /* XP2 assembly
    0x23aabf0: lea    rax,[rip+0xaf444f]        # 2e9f046 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9916>
    0x23aabf7: ret
    */
    xp2::unimplemented(0x23aabf0);
}

// XP2 pending 0x23aac00
void AlliancePlayersShareSuzerain::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23aac00: ret
    */
    xp2::unimplemented(0x23aac00);
}

// XP2 pending 0x2436930
// XP2 pending 0x2436960
AlliancePlayersShareSuzerain::~AlliancePlayersShareSuzerain() {
    /* XP2 assembly
    0x2436930: push   rbx
    0x2436931: mov    rbx,rdi
    0x2436934: mov    rax,QWORD PTR [rip+0x16dfc6d]        # 3b165a8 <vtable for GameEffects::Effects::AlliancePlayersShareSuzerain+0xc1f70>
    0x243693b: add    rax,0x10
    0x243693f: mov    QWORD PTR [rbx],rax
    0x2436942: lea    rdi,[rbx+0x8]
    0x2436946: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x243694b: mov    rdi,rbx
    0x243694e: pop    rbx
    0x243694f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2436960: push   rbx
    0x2436961: mov    rbx,rdi
    0x2436964: call   1e3c5b0 <GameEffects::Effects::AlliancePlayersShareSuzerain::~AlliancePlayersShareSuzerain()@plt>
    0x2436969: mov    rdi,rbx
    0x243696c: pop    rbx
    0x243696d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436930);
}

// XP2 pending 0x259a430
AlliancePlayersShareSuzerain::AlliancePlayersShareSuzerain() {
    /* XP2 assembly
    0x259a430: push   rbx
    0x259a431: mov    rbx,rdi
    0x259a434: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x259a439: mov    rax,QWORD PTR [rip+0x157c168]        # 3b165a8 <vtable for GameEffects::Effects::AlliancePlayersShareSuzerain+0xc1f70>
    0x259a440: add    rax,0x10
    0x259a444: mov    QWORD PTR [rbx],rax
    0x259a447: xorps  xmm0,xmm0
    0x259a44a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x259a44e: pop    rbx
    0x259a44f: ret
    */
    xp2::unimplemented(0x259a430);
}

} // namespace xp2::GameEffects::Effects
