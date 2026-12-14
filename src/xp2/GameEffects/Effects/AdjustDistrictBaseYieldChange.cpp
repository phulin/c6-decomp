#include "xp2/GameEffects/Effects/AdjustDistrictBaseYieldChange.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234a2a0
const char * AdjustDistrictBaseYieldChange::GetTypeName() {
    /* XP2 assembly
    0x234a2a0: lea    rax,[rip+0xac8188]        # 2e1242f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x97f>
    0x234a2a7: ret
    */
    xp2::unimplemented(0x234a2a0);
}

// XP2 pending 0x234a2b0
void AdjustDistrictBaseYieldChange::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234a2b0: ret
    */
    xp2::unimplemented(0x234a2b0);
}

// XP2 pending 0x24318a0
AdjustDistrictBaseYieldChange::~AdjustDistrictBaseYieldChange() {
    /* XP2 assembly
    0x24318a0: push   rbx
    0x24318a1: mov    rbx,rdi
    0x24318a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24318a9: mov    rdi,rbx
    0x24318ac: pop    rbx
    0x24318ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24318a0);
}

// XP2 pending 0x2481910
AdjustDistrictBaseYieldChange::AdjustDistrictBaseYieldChange() {
    /* XP2 assembly
    0x2481910: push   rbx
    0x2481911: mov    rbx,rdi
    0x2481914: call   1f9d890 <GameEffects::Effects::DistrictEffect::DistrictEffect()@plt>
    0x2481919: mov    rax,QWORD PTR [rip+0x169b398]        # 3b1ccb8 <vtable for GameEffects::Effects::AdjustDistrictBaseYieldChange+0xe05d0>
    0x2481920: add    rax,0x10
    0x2481924: mov    QWORD PTR [rbx],rax
    0x2481927: pop    rbx
    0x2481928: ret
    */
    xp2::unimplemented(0x2481910);
}

} // namespace xp2::GameEffects::Effects
