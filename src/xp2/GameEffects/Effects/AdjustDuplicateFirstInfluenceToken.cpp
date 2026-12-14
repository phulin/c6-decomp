#include "xp2/GameEffects/Effects/AdjustDuplicateFirstInfluenceToken.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234b200
const char * AdjustDuplicateFirstInfluenceToken::GetTypeName() {
    /* XP2 assembly
    0x234b200: lea    rax,[rip+0xac729b]        # 2e124a2 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x9f2>
    0x234b207: ret
    */
    xp2::unimplemented(0x234b200);
}

// XP2 pending 0x234b210
void AdjustDuplicateFirstInfluenceToken::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234b210: ret
    */
    xp2::unimplemented(0x234b210);
}

// XP2 pending 0x2431a60
AdjustDuplicateFirstInfluenceToken::~AdjustDuplicateFirstInfluenceToken() {
    /* XP2 assembly
    0x2431a60: push   rbx
    0x2431a61: mov    rbx,rdi
    0x2431a64: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431a69: mov    rdi,rbx
    0x2431a6c: pop    rbx
    0x2431a6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431a60);
}

// XP2 pending 0x2486450
AdjustDuplicateFirstInfluenceToken::AdjustDuplicateFirstInfluenceToken() {
    /* XP2 assembly
    0x2486450: push   rbx
    0x2486451: mov    rbx,rdi
    0x2486454: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2486459: mov    rax,QWORD PTR [rip+0x1685cc8]        # 3b0c128 <vtable for GameEffects::Effects::AdjustDuplicateFirstInfluenceToken+0xcf180>
    0x2486460: add    rax,0x10
    0x2486464: mov    QWORD PTR [rbx],rax
    0x2486467: pop    rbx
    0x2486468: ret
    */
    xp2::unimplemented(0x2486450);
}

} // namespace xp2::GameEffects::Effects
