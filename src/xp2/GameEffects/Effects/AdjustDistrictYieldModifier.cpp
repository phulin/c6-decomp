#include "xp2/GameEffects/Effects/AdjustDistrictYieldModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234b0e0
const char * AdjustDistrictYieldModifier::GetTypeName() {
    /* XP2 assembly
    0x234b0e0: lea    rax,[rip+0xac7395]        # 2e1247c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x9cc>
    0x234b0e7: ret
    */
    xp2::unimplemented(0x234b0e0);
}

// XP2 pending 0x234b0f0
void AdjustDistrictYieldModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234b0f0: ret
    */
    xp2::unimplemented(0x234b0f0);
}

// XP2 pending 0x2431a40
AdjustDistrictYieldModifier::~AdjustDistrictYieldModifier() {
    /* XP2 assembly
    0x2431a40: push   rbx
    0x2431a41: mov    rbx,rdi
    0x2431a44: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431a49: mov    rdi,rbx
    0x2431a4c: pop    rbx
    0x2431a4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431a40);
}

// XP2 pending 0x2485ef0
AdjustDistrictYieldModifier::AdjustDistrictYieldModifier() {
    /* XP2 assembly
    0x2485ef0: push   rbx
    0x2485ef1: mov    rbx,rdi
    0x2485ef4: call   1f9d890 <GameEffects::Effects::DistrictEffect::DistrictEffect()@plt>
    0x2485ef9: mov    rax,QWORD PTR [rip+0x16886f0]        # 3b0e5f0 <vtable for GameEffects::Effects::AdjustDistrictYieldModifier+0xd16e8>
    0x2485f00: add    rax,0x10
    0x2485f04: mov    QWORD PTR [rbx],rax
    0x2485f07: pop    rbx
    0x2485f08: ret
    */
    xp2::unimplemented(0x2485ef0);
}

} // namespace xp2::GameEffects::Effects
