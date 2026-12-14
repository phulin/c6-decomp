#include "xp2/GameEffects/Effects/AdjustPlayerGovernorPoints.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a76c0
const char * AdjustPlayerGovernorPoints::GetTypeName() {
    /* XP2 assembly
    0x23a76c0: lea    rax,[rip+0xa6b304]        # 2e129cb <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xf1b>
    0x23a76c7: ret
    */
    xp2::unimplemented(0x23a76c0);
}

// XP2 pending 0x23a76d0
void AdjustPlayerGovernorPoints::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a76d0: ret
    */
    xp2::unimplemented(0x23a76d0);
}

// XP2 pending 0x2436290
AdjustPlayerGovernorPoints::~AdjustPlayerGovernorPoints() {
    /* XP2 assembly
    0x2436290: push   rbx
    0x2436291: mov    rbx,rdi
    0x2436294: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436299: mov    rdi,rbx
    0x243629c: pop    rbx
    0x243629d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436290);
}

// XP2 pending 0x258e110
AdjustPlayerGovernorPoints::AdjustPlayerGovernorPoints() {
    /* XP2 assembly
    0x258e110: push   rbx
    0x258e111: mov    rbx,rdi
    0x258e114: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258e119: mov    rax,QWORD PTR [rip+0x158a3f8]        # 3b18518 <vtable for GameEffects::Effects::AdjustPlayerGovernorPoints+0xc5600>
    0x258e120: add    rax,0x10
    0x258e124: mov    QWORD PTR [rbx],rax
    0x258e127: pop    rbx
    0x258e128: ret
    */
    xp2::unimplemented(0x258e110);
}

} // namespace xp2::GameEffects::Effects
