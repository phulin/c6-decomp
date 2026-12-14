#include "xp2/GameEffects/Requirements/OpponentUnitPromotionClassMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x237bb90
void OpponentUnitPromotionClassMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237bb90: ret
    */
    xp2::unimplemented(0x237bb90);
}

// XP2 pending 0x24351c0
OpponentUnitPromotionClassMatches::~OpponentUnitPromotionClassMatches() {
    /* XP2 assembly
    0x24351c0: push   rbx
    0x24351c1: mov    rbx,rdi
    0x24351c4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24351c9: mov    rdi,rbx
    0x24351cc: pop    rbx
    0x24351cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24351c0);
}

// XP2 pending 0x2515d60
OpponentUnitPromotionClassMatches::OpponentUnitPromotionClassMatches() {
    /* XP2 assembly
    0x2515d60: push   rbx
    0x2515d61: mov    rbx,rdi
    0x2515d64: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2515d69: mov    rax,QWORD PTR [rip+0x15f3478]        # 3b091e8 <vtable for GameEffects::Requirements::OpponentUnitPromotionClassMatches+0xbcf40>
    0x2515d70: add    rax,0x10
    0x2515d74: mov    QWORD PTR [rbx],rax
    0x2515d77: pop    rbx
    0x2515d78: ret
    */
    xp2::unimplemented(0x2515d60);
}

} // namespace xp2::GameEffects::Requirements
