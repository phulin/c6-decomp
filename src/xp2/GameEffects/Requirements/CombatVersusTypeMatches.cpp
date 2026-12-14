#include "xp2/GameEffects/Requirements/CombatVersusTypeMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b4c80
void CombatVersusTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b4c80: ret
    */
    xp2::unimplemented(0x23b4c80);
}

// XP2 pending 0x2437070
CombatVersusTypeMatches::~CombatVersusTypeMatches() {
    /* XP2 assembly
    0x2437070: push   rbx
    0x2437071: mov    rbx,rdi
    0x2437074: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2437079: mov    rdi,rbx
    0x243707c: pop    rbx
    0x243707d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437070);
}

// XP2 pending 0x25b1d50
CombatVersusTypeMatches::CombatVersusTypeMatches() {
    /* XP2 assembly
    0x25b1d50: push   rbx
    0x25b1d51: mov    rbx,rdi
    0x25b1d54: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25b1d59: mov    rax,QWORD PTR [rip+0x1567a10]        # 3b19770 <vtable for GameEffects::Requirements::CombatVersusTypeMatches+0xc34e8>
    0x25b1d60: add    rax,0x10
    0x25b1d64: mov    QWORD PTR [rbx],rax
    0x25b1d67: pop    rbx
    0x25b1d68: ret
    */
    xp2::unimplemented(0x25b1d50);
}

} // namespace xp2::GameEffects::Requirements
