#include "xp2/GameEffects/Effects/AdjustPlayerDiplomaticVP.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d32d0
const char * AdjustPlayerDiplomaticVP::GetTypeName() {
    /* XP2 assembly
    0x23d32d0: lea    rax,[rip+0xa3f62f]        # 2e12906 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xe56>
    0x23d32d7: ret
    */
    xp2::unimplemented(0x23d32d0);
}

// XP2 pending 0x23d32e0
void AdjustPlayerDiplomaticVP::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d32e0: ret
    */
    xp2::unimplemented(0x23d32e0);
}

// XP2 pending 0x2437d80
// XP2 pending 0x2437da0
AdjustPlayerDiplomaticVP::~AdjustPlayerDiplomaticVP() {
    /* XP2 assembly
    0x2437d80: push   rbx
    0x2437d81: mov    rbx,rdi
    0x2437d84: lea    rdi,[rbx+0x8]
    0x2437d88: call   1fac7e0 <GameEffects::Effects::TooltippedTrackedValue::~TooltippedTrackedValue()@plt>
    0x2437d8d: mov    rdi,rbx
    0x2437d90: pop    rbx
    0x2437d91: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2437da0: push   rbx
    0x2437da1: mov    rbx,rdi
    0x2437da4: call   1f0f150 <GameEffects::Effects::AdjustPlayerDiplomaticVP::~AdjustPlayerDiplomaticVP()@plt>
    0x2437da9: mov    rdi,rbx
    0x2437dac: pop    rbx
    0x2437dad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437d80);
}

// XP2 pending 0x25fdf90
AdjustPlayerDiplomaticVP::AdjustPlayerDiplomaticVP() {
    /* XP2 assembly
    0x25fdf90: push   r14
    0x25fdf92: push   rbx
    0x25fdf93: push   rax
    0x25fdf94: mov    rbx,rdi
    0x25fdf97: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25fdf9c: lea    rdi,[rbx+0x8]
    0x25fdfa0: call   1f4ec80 <GameEffects::Effects::TooltippedTrackedValue::TooltippedTrackedValue()@plt>
    0x25fdfa5: mov    rax,QWORD PTR [rip+0x151804c]        # 3b15ff8 <vtable for GameEffects::Effects::AdjustPlayerDiplomaticVP+0xbb150>
    0x25fdfac: add    rax,0x10
    0x25fdfb0: mov    QWORD PTR [rbx],rax
    0x25fdfb3: add    rsp,0x8
    0x25fdfb7: pop    rbx
    0x25fdfb8: pop    r14
    0x25fdfba: ret
    0x25fdfbb: mov    r14,rax
    0x25fdfbe: mov    rdi,rbx
    0x25fdfc1: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x25fdfc6: mov    rdi,r14
    0x25fdfc9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x25fdf90);
}

} // namespace xp2::GameEffects::Effects
