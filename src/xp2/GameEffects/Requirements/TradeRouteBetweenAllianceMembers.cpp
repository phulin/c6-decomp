#include "xp2/GameEffects/Requirements/TradeRouteBetweenAllianceMembers.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23c9880
void TradeRouteBetweenAllianceMembers::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c9880: ret
    */
    xp2::unimplemented(0x23c9880);
}

// XP2 pending 0x24371d0
TradeRouteBetweenAllianceMembers::~TradeRouteBetweenAllianceMembers() {
    /* XP2 assembly
    0x24371d0: push   rbx
    0x24371d1: mov    rbx,rdi
    0x24371d4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24371d9: mov    rdi,rbx
    0x24371dc: pop    rbx
    0x24371dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24371d0);
}

// XP2 pending 0x25dc2b0
TradeRouteBetweenAllianceMembers::TradeRouteBetweenAllianceMembers() {
    /* XP2 assembly
    0x25dc2b0: push   rbx
    0x25dc2b1: mov    rbx,rdi
    0x25dc2b4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25dc2b9: mov    rax,QWORD PTR [rip+0x1537bd0]        # 3b13e90 <vtable for GameEffects::Requirements::TradeRouteBetweenAllianceMembers+0xbc888>
    0x25dc2c0: add    rax,0x10
    0x25dc2c4: mov    QWORD PTR [rbx],rax
    0x25dc2c7: pop    rbx
    0x25dc2c8: ret
    */
    xp2::unimplemented(0x25dc2b0);
}

} // namespace xp2::GameEffects::Requirements
