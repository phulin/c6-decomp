#include "xp2/GameEffects/Effects/AlliancePlayerResearchAgreement.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23aa620
const char * AlliancePlayerResearchAgreement::GetTypeName() {
    /* XP2 assembly
    0x23aa620: lea    rax,[rip+0xa69002]        # 2e13629 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1b79>
    0x23aa627: ret
    */
    xp2::unimplemented(0x23aa620);
}

// XP2 pending 0x23aa630
void AlliancePlayerResearchAgreement::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23aa630: ret
    */
    xp2::unimplemented(0x23aa630);
}

// XP2 pending 0x24367f0
// XP2 pending 0x2436820
AlliancePlayerResearchAgreement::~AlliancePlayerResearchAgreement() {
    /* XP2 assembly
    0x24367f0: push   rbx
    0x24367f1: mov    rbx,rdi
    0x24367f4: mov    rax,QWORD PTR [rip+0x16e72cd]        # 3b1dac8 <vtable for GameEffects::Effects::AlliancePlayerResearchAgreement+0xc9710>
    0x24367fb: add    rax,0x10
    0x24367ff: mov    QWORD PTR [rbx],rax
    0x2436802: lea    rdi,[rbx+0x8]
    0x2436806: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x243680b: mov    rdi,rbx
    0x243680e: pop    rbx
    0x243680f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2436820: push   rbx
    0x2436821: mov    rbx,rdi
    0x2436824: call   1ec3960 <GameEffects::Effects::AlliancePlayerResearchAgreement::~AlliancePlayerResearchAgreement()@plt>
    0x2436829: mov    rdi,rbx
    0x243682c: pop    rbx
    0x243682d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24367f0);
}

// XP2 pending 0x2598eb0
AlliancePlayerResearchAgreement::AlliancePlayerResearchAgreement() {
    /* XP2 assembly
    0x2598eb0: push   rbx
    0x2598eb1: mov    rbx,rdi
    0x2598eb4: call   1f52bf0 <GameEffects::Effects::AllianceEffect::AllianceEffect()@plt>
    0x2598eb9: mov    rax,QWORD PTR [rip+0x1584c08]        # 3b1dac8 <vtable for GameEffects::Effects::AlliancePlayerResearchAgreement+0xc9710>
    0x2598ec0: add    rax,0x10
    0x2598ec4: mov    QWORD PTR [rbx],rax
    0x2598ec7: xorps  xmm0,xmm0
    0x2598eca: movups XMMWORD PTR [rbx+0x8],xmm0
    0x2598ece: pop    rbx
    0x2598ecf: ret
    */
    xp2::unimplemented(0x2598eb0);
}

} // namespace xp2::GameEffects::Effects
