#include "xp2/GameEffects/Effects/AdjustDuplicateInfluenceTokenWhenRivalGovernment.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234b320
const char * AdjustDuplicateInfluenceTokenWhenRivalGovernment::GetTypeName() {
    /* XP2 assembly
    0x234b320: lea    rax,[rip+0xac71a9]        # 2e124d0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xa20>
    0x234b327: ret
    */
    xp2::unimplemented(0x234b320);
}

// XP2 pending 0x234b330
void AdjustDuplicateInfluenceTokenWhenRivalGovernment::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234b330: ret
    */
    xp2::unimplemented(0x234b330);
}

// XP2 pending 0x2431a80
AdjustDuplicateInfluenceTokenWhenRivalGovernment::~AdjustDuplicateInfluenceTokenWhenRivalGovernment() {
    /* XP2 assembly
    0x2431a80: push   rbx
    0x2431a81: mov    rbx,rdi
    0x2431a84: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431a89: mov    rdi,rbx
    0x2431a8c: pop    rbx
    0x2431a8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431a80);
}

// XP2 pending 0x24869b0
AdjustDuplicateInfluenceTokenWhenRivalGovernment::AdjustDuplicateInfluenceTokenWhenRivalGovernment() {
    /* XP2 assembly
    0x24869b0: push   rbx
    0x24869b1: mov    rbx,rdi
    0x24869b4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24869b9: mov    rax,QWORD PTR [rip+0x169a158]        # 3b20b18 <vtable for GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment+0xe3ad0>
    0x24869c0: add    rax,0x10
    0x24869c4: mov    QWORD PTR [rbx],rax
    0x24869c7: pop    rbx
    0x24869c8: ret
    */
    xp2::unimplemented(0x24869b0);
}

} // namespace xp2::GameEffects::Effects
