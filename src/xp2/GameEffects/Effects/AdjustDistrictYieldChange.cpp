#include "xp2/GameEffects/Effects/AdjustDistrictYieldChange.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234afc0
const char * AdjustDistrictYieldChange::GetTypeName() {
    /* XP2 assembly
    0x234afc0: lea    rax,[rip+0xac7491]        # 2e12458 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x9a8>
    0x234afc7: ret
    */
    xp2::unimplemented(0x234afc0);
}

// XP2 pending 0x234afd0
void AdjustDistrictYieldChange::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234afd0: ret
    */
    xp2::unimplemented(0x234afd0);
}

// XP2 pending 0x2431a20
AdjustDistrictYieldChange::~AdjustDistrictYieldChange() {
    /* XP2 assembly
    0x2431a20: push   rbx
    0x2431a21: mov    rbx,rdi
    0x2431a24: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431a29: mov    rdi,rbx
    0x2431a2c: pop    rbx
    0x2431a2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431a20);
}

// XP2 pending 0x2485990
AdjustDistrictYieldChange::AdjustDistrictYieldChange() {
    /* XP2 assembly
    0x2485990: push   rbx
    0x2485991: mov    rbx,rdi
    0x2485994: call   1f9d890 <GameEffects::Effects::DistrictEffect::DistrictEffect()@plt>
    0x2485999: mov    rax,QWORD PTR [rip+0x16881e0]        # 3b0db80 <vtable for GameEffects::Effects::AdjustDistrictYieldChange+0xd0d18>
    0x24859a0: add    rax,0x10
    0x24859a4: mov    QWORD PTR [rbx],rax
    0x24859a7: pop    rbx
    0x24859a8: ret
    */
    xp2::unimplemented(0x2485990);
}

} // namespace xp2::GameEffects::Effects
