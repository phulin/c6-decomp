#include "xp2/GameEffects/Effects/KillEmergencyTargetSpyInCity.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23aea40
const char * KillEmergencyTargetSpyInCity::GetTypeName() {
    /* XP2 assembly
    0x23aea40: lea    rax,[rip+0xaf0af2]        # 2e9f539 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9e09>
    0x23aea47: ret
    */
    xp2::unimplemented(0x23aea40);
}

// XP2 pending 0x23aea50
void KillEmergencyTargetSpyInCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23aea50: ret
    */
    xp2::unimplemented(0x23aea50);
}

// XP2 pending 0x2436dc0
// XP2 pending 0x2436df0
KillEmergencyTargetSpyInCity::~KillEmergencyTargetSpyInCity() {
    /* XP2 assembly
    0x2436dc0: push   rbx
    0x2436dc1: mov    rbx,rdi
    0x2436dc4: mov    rax,QWORD PTR [rip+0x16e508d]        # 3b1be58 <vtable for GameEffects::Effects::KillEmergencyTargetSpyInCity+0xc6920>
    0x2436dcb: add    rax,0x10
    0x2436dcf: mov    QWORD PTR [rbx],rax
    0x2436dd2: lea    rdi,[rbx+0x8]
    0x2436dd6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2436ddb: mov    rdi,rbx
    0x2436dde: pop    rbx
    0x2436ddf: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2436df0: push   rbx
    0x2436df1: mov    rbx,rdi
    0x2436df4: call   1f52c90 <GameEffects::Effects::KillEmergencyTargetSpyInCity::~KillEmergencyTargetSpyInCity()@plt>
    0x2436df9: mov    rdi,rbx
    0x2436dfc: pop    rbx
    0x2436dfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436dc0);
}

// XP2 pending 0x25a1f70
KillEmergencyTargetSpyInCity::KillEmergencyTargetSpyInCity() {
    /* XP2 assembly
    0x25a1f70: push   rbx
    0x25a1f71: mov    rbx,rdi
    0x25a1f74: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25a1f79: mov    rax,QWORD PTR [rip+0x1579ed8]        # 3b1be58 <vtable for GameEffects::Effects::KillEmergencyTargetSpyInCity+0xc6920>
    0x25a1f80: add    rax,0x10
    0x25a1f84: mov    QWORD PTR [rbx],rax
    0x25a1f87: xorps  xmm0,xmm0
    0x25a1f8a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x25a1f8e: pop    rbx
    0x25a1f8f: ret
    */
    xp2::unimplemented(0x25a1f70);
}

} // namespace xp2::GameEffects::Effects
