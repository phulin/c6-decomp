#include "xp2/GameEffects/Requirements/TradeRouteBetweenEmergencyMembers.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23c9ad0
void TradeRouteBetweenEmergencyMembers::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c9ad0: ret
    */
    xp2::unimplemented(0x23c9ad0);
}

// XP2 pending 0x2437210
TradeRouteBetweenEmergencyMembers::~TradeRouteBetweenEmergencyMembers() {
    /* XP2 assembly
    0x2437210: push   rbx
    0x2437211: mov    rbx,rdi
    0x2437214: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2437219: mov    rdi,rbx
    0x243721c: pop    rbx
    0x243721d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437210);
}

// XP2 pending 0x25dd270
TradeRouteBetweenEmergencyMembers::TradeRouteBetweenEmergencyMembers() {
    /* XP2 assembly
    0x25dd270: push   rbx
    0x25dd271: mov    rbx,rdi
    0x25dd274: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25dd279: mov    rax,QWORD PTR [rip+0x153bfa8]        # 3b19228 <vtable for GameEffects::Requirements::TradeRouteBetweenEmergencyMembers+0xc1a60>
    0x25dd280: add    rax,0x10
    0x25dd284: mov    QWORD PTR [rbx],rax
    0x25dd287: pop    rbx
    0x25dd288: ret
    */
    xp2::unimplemented(0x25dd270);
}

} // namespace xp2::GameEffects::Requirements
