#include "xp2/GameEffects/Effects/AlliancePlayerEnvoyPointsPerAllyTributary.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23aa340
const char * AlliancePlayerEnvoyPointsPerAllyTributary::GetTypeName() {
    /* XP2 assembly
    0x23aa340: lea    rax,[rip+0xa6927f]        # 2e135c6 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1b16>
    0x23aa347: ret
    */
    xp2::unimplemented(0x23aa340);
}

// XP2 pending 0x23aa350
void AlliancePlayerEnvoyPointsPerAllyTributary::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23aa350: ret
    */
    xp2::unimplemented(0x23aa350);
}

// XP2 pending 0x2436750
// XP2 pending 0x2436780
AlliancePlayerEnvoyPointsPerAllyTributary::~AlliancePlayerEnvoyPointsPerAllyTributary() {
    /* XP2 assembly
    0x2436750: push   rbx
    0x2436751: mov    rbx,rdi
    0x2436754: mov    rax,QWORD PTR [rip+0x16d1955]        # 3b080b0 <vtable for GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary+0xb3e38>
    0x243675b: add    rax,0x10
    0x243675f: mov    QWORD PTR [rbx],rax
    0x2436762: lea    rdi,[rbx+0x8]
    0x2436766: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x243676b: mov    rdi,rbx
    0x243676e: pop    rbx
    0x243676f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2436780: push   rbx
    0x2436781: mov    rbx,rdi
    0x2436784: call   1ed2840 <GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary::~AlliancePlayerEnvoyPointsPerAllyTributary()@plt>
    0x2436789: mov    rdi,rbx
    0x243678c: pop    rbx
    0x243678d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436750);
}

// XP2 pending 0x25983f0
AlliancePlayerEnvoyPointsPerAllyTributary::AlliancePlayerEnvoyPointsPerAllyTributary() {
    /* XP2 assembly
    0x25983f0: push   rbx
    0x25983f1: mov    rbx,rdi
    0x25983f4: call   1f52bf0 <GameEffects::Effects::AllianceEffect::AllianceEffect()@plt>
    0x25983f9: mov    rax,QWORD PTR [rip+0x156fcb0]        # 3b080b0 <vtable for GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary+0xb3e38>
    0x2598400: add    rax,0x10
    0x2598404: mov    QWORD PTR [rbx],rax
    0x2598407: xorps  xmm0,xmm0
    0x259840a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x259840e: pop    rbx
    0x259840f: ret
    */
    xp2::unimplemented(0x25983f0);
}

} // namespace xp2::GameEffects::Effects
