#include "xp2/GameEffects/Requirements/PlotAdjacentDistrictTypeMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23c4770
void PlotAdjacentDistrictTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c4770: ret
    */
    xp2::unimplemented(0x23c4770);
}

// XP2 pending 0x23c4910
// XP2 pending 0x23c4990
PlotAdjacentDistrictTypeMatches::~PlotAdjacentDistrictTypeMatches() {
    /* XP2 assembly
    0x23c4910: push   r15
    0x23c4912: push   r14
    0x23c4914: push   rbx
    0x23c4915: mov    r15,rdi
    0x23c4918: mov    rax,QWORD PTR [rip+0x1755e01]        # 3b1a720 <vtable for GameEffects::Requirements::PlotAdjacentDistrictTypeMatches+0xe5630>
    0x23c491f: add    rax,0x10
    0x23c4923: mov    QWORD PTR [r15],rax
    0x23c4926: lea    r14,[r15+0xa8]
    0x23c492d: mov    rdi,r14
    0x23c4930: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c4935: lea    rbx,[r15+0xb8]
    0x23c493c: mov    rdi,rbx
    0x23c493f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c4944: mov    rdi,rbx
    0x23c4947: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c494c: mov    rdi,r14
    0x23c494f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c4954: mov    rdi,r15
    0x23c4957: pop    rbx
    0x23c4958: pop    r14
    0x23c495a: pop    r15
    0x23c495c: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c4961: mov    rbx,rax
    0x23c4964: lea    rdi,[r15+0xb8]
    0x23c496b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c4970: mov    rdi,r14
    0x23c4973: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c4978: mov    rdi,r15
    0x23c497b: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c4980: mov    rdi,rbx
    0x23c4983: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23c4990: push   rbx
    0x23c4991: mov    rbx,rdi
    0x23c4994: call   1eb65a0 <GameEffects::Requirements::PlotAdjacentDistrictTypeMatches::~PlotAdjacentDistrictTypeMatches()@plt>
    0x23c4999: mov    rdi,rbx
    0x23c499c: pop    rbx
    0x23c499d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23c4910);
}

} // namespace xp2::GameEffects::Requirements
