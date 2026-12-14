#include "xp2/GameEffects/Requirements/TradeRouteBetweenEmergencyMemberAndTarget.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23c99b0
void TradeRouteBetweenEmergencyMemberAndTarget::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c99b0: ret
    */
    xp2::unimplemented(0x23c99b0);
}

// XP2 pending 0x24371f0
TradeRouteBetweenEmergencyMemberAndTarget::~TradeRouteBetweenEmergencyMemberAndTarget() {
    /* XP2 assembly
    0x24371f0: push   rbx
    0x24371f1: mov    rbx,rdi
    0x24371f4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24371f9: mov    rdi,rbx
    0x24371fc: pop    rbx
    0x24371fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24371f0);
}

// XP2 pending 0x25dca90
TradeRouteBetweenEmergencyMemberAndTarget::TradeRouteBetweenEmergencyMemberAndTarget() {
    /* XP2 assembly
    0x25dca90: push   rbx
    0x25dca91: mov    rbx,rdi
    0x25dca94: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25dca99: mov    rax,QWORD PTR [rip+0x1542ed8]        # 3b1f978 <vtable for GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget+0xc8290>
    0x25dcaa0: add    rax,0x10
    0x25dcaa4: mov    QWORD PTR [rbx],rax
    0x25dcaa7: pop    rbx
    0x25dcaa8: ret
    */
    xp2::unimplemented(0x25dca90);
}

} // namespace xp2::GameEffects::Requirements
