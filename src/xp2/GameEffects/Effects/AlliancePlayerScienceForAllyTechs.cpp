#include "xp2/GameEffects/Effects/AlliancePlayerScienceForAllyTechs.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23aa7a0
const char * AlliancePlayerScienceForAllyTechs::GetTypeName() {
    /* XP2 assembly
    0x23aa7a0: lea    rax,[rip+0xa68ea5]        # 2e1364c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1b9c>
    0x23aa7a7: ret
    */
    xp2::unimplemented(0x23aa7a0);
}

// XP2 pending 0x23aa7b0
void AlliancePlayerScienceForAllyTechs::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23aa7b0: ret
    */
    xp2::unimplemented(0x23aa7b0);
}

// XP2 pending 0x2436840
// XP2 pending 0x2436870
AlliancePlayerScienceForAllyTechs::~AlliancePlayerScienceForAllyTechs() {
    /* XP2 assembly
    0x2436840: push   rbx
    0x2436841: mov    rbx,rdi
    0x2436844: mov    rax,QWORD PTR [rip+0x16e5a2d]        # 3b1c278 <vtable for GameEffects::Effects::AlliancePlayerScienceForAllyTechs+0xc7e20>
    0x243684b: add    rax,0x10
    0x243684f: mov    QWORD PTR [rbx],rax
    0x2436852: lea    rdi,[rbx+0x8]
    0x2436856: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x243685b: mov    rdi,rbx
    0x243685e: pop    rbx
    0x243685f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2436870: push   rbx
    0x2436871: mov    rbx,rdi
    0x2436874: call   1ef8a60 <GameEffects::Effects::AlliancePlayerScienceForAllyTechs::~AlliancePlayerScienceForAllyTechs()@plt>
    0x2436879: mov    rdi,rbx
    0x243687c: pop    rbx
    0x243687d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436840);
}

// XP2 pending 0x2599410
AlliancePlayerScienceForAllyTechs::AlliancePlayerScienceForAllyTechs() {
    /* XP2 assembly
    0x2599410: push   rbx
    0x2599411: mov    rbx,rdi
    0x2599414: call   1f52bf0 <GameEffects::Effects::AllianceEffect::AllianceEffect()@plt>
    0x2599419: mov    rax,QWORD PTR [rip+0x1582e58]        # 3b1c278 <vtable for GameEffects::Effects::AlliancePlayerScienceForAllyTechs+0xc7e20>
    0x2599420: add    rax,0x10
    0x2599424: mov    QWORD PTR [rbx],rax
    0x2599427: xorps  xmm0,xmm0
    0x259942a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x259942e: pop    rbx
    0x259942f: ret
    */
    xp2::unimplemented(0x2599410);
}

} // namespace xp2::GameEffects::Effects
