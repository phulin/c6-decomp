#include "xp2/GameEffects/Requirements/UnitPromotionClassMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23984e0
void UnitPromotionClassMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23984e0: ret
    */
    xp2::unimplemented(0x23984e0);
}

// XP2 pending 0x24356f0
UnitPromotionClassMatches::~UnitPromotionClassMatches() {
    /* XP2 assembly
    0x24356f0: push   rbx
    0x24356f1: mov    rbx,rdi
    0x24356f4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24356f9: mov    rdi,rbx
    0x24356fc: pop    rbx
    0x24356fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24356f0);
}

// XP2 pending 0x255eeb0
UnitPromotionClassMatches::UnitPromotionClassMatches() {
    /* XP2 assembly
    0x255eeb0: push   rbx
    0x255eeb1: mov    rbx,rdi
    0x255eeb4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x255eeb9: mov    rax,QWORD PTR [rip+0x15bec10]        # 3b1dad0 <vtable for GameEffects::Requirements::UnitPromotionClassMatches+0xce678>
    0x255eec0: add    rax,0x10
    0x255eec4: mov    QWORD PTR [rbx],rax
    0x255eec7: pop    rbx
    0x255eec8: ret
    */
    xp2::unimplemented(0x255eeb0);
}

} // namespace xp2::GameEffects::Requirements
