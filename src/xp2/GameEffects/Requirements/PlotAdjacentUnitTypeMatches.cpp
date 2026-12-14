#include "xp2/GameEffects/Requirements/PlotAdjacentUnitTypeMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x238c810
void PlotAdjacentUnitTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238c810: ret
    */
    xp2::unimplemented(0x238c810);
}

// XP2 pending 0x238c950
// XP2 pending 0x238c9b0
PlotAdjacentUnitTypeMatches::~PlotAdjacentUnitTypeMatches() {
    /* XP2 assembly
    0x238c950: push   r15
    0x238c952: push   r14
    0x238c954: push   rbx
    0x238c955: mov    rbx,rdi
    0x238c958: mov    rax,QWORD PTR [rip+0x178bfa1]        # 3b18900 <vtable for GameEffects::Requirements::PlotAdjacentUnitTypeMatches+0xea170>
    0x238c95f: add    rax,0x10
    0x238c963: mov    QWORD PTR [rbx],rax
    0x238c966: lea    r14,[rbx+0x90]
    0x238c96d: mov    rdi,r14
    0x238c970: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238c975: mov    rdi,r14
    0x238c978: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238c97d: mov    rdi,rbx
    0x238c980: pop    rbx
    0x238c981: pop    r14
    0x238c983: pop    r15
    0x238c985: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238c98a: mov    r15,rax
    0x238c98d: mov    rdi,r14
    0x238c990: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238c995: mov    rdi,rbx
    0x238c998: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238c99d: mov    rdi,r15
    0x238c9a0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x238c9b0: push   rbx
    0x238c9b1: mov    rbx,rdi
    0x238c9b4: call   1ecaaf0 <GameEffects::Requirements::PlotAdjacentUnitTypeMatches::~PlotAdjacentUnitTypeMatches()@plt>
    0x238c9b9: mov    rdi,rbx
    0x238c9bc: pop    rbx
    0x238c9bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x238c950);
}

} // namespace xp2::GameEffects::Requirements
