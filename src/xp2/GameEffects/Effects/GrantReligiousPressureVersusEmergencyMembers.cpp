#include "xp2/GameEffects/Effects/GrantReligiousPressureVersusEmergencyMembers.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23ae5d0
const char * GrantReligiousPressureVersusEmergencyMembers::GetTypeName() {
    /* XP2 assembly
    0x23ae5d0: lea    rax,[rip+0xaf0f3c]        # 2e9f513 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9de3>
    0x23ae5d7: ret
    */
    xp2::unimplemented(0x23ae5d0);
}

// XP2 pending 0x23ae5e0
void GrantReligiousPressureVersusEmergencyMembers::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ae5e0: ret
    */
    xp2::unimplemented(0x23ae5e0);
}

// XP2 pending 0x2436d70
// XP2 pending 0x2436da0
GrantReligiousPressureVersusEmergencyMembers::~GrantReligiousPressureVersusEmergencyMembers() {
    /* XP2 assembly
    0x2436d70: push   rbx
    0x2436d71: mov    rbx,rdi
    0x2436d74: mov    rax,QWORD PTR [rip+0x16df255]        # 3b15fd0 <vtable for GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers+0xc0b38>
    0x2436d7b: add    rax,0x10
    0x2436d7f: mov    QWORD PTR [rbx],rax
    0x2436d82: lea    rdi,[rbx+0x8]
    0x2436d86: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2436d8b: mov    rdi,rbx
    0x2436d8e: pop    rbx
    0x2436d8f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2436da0: push   rbx
    0x2436da1: mov    rbx,rdi
    0x2436da4: call   1ed0b60 <GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers::~GrantReligiousPressureVersusEmergencyMembers()@plt>
    0x2436da9: mov    rdi,rbx
    0x2436dac: pop    rbx
    0x2436dad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436d70);
}

// XP2 pending 0x25a1a10
GrantReligiousPressureVersusEmergencyMembers::GrantReligiousPressureVersusEmergencyMembers() {
    /* XP2 assembly
    0x25a1a10: push   rbx
    0x25a1a11: mov    rbx,rdi
    0x25a1a14: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25a1a19: mov    rax,QWORD PTR [rip+0x15745b0]        # 3b15fd0 <vtable for GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers+0xc0b38>
    0x25a1a20: add    rax,0x10
    0x25a1a24: mov    QWORD PTR [rbx],rax
    0x25a1a27: xorps  xmm0,xmm0
    0x25a1a2a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x25a1a2e: pop    rbx
    0x25a1a2f: ret
    */
    xp2::unimplemented(0x25a1a10);
}

} // namespace xp2::GameEffects::Effects
