#include "xp2/GameEffects/Requirements/PlotAdjacentFriendlyTerritory.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23c4a60
// XP2 pending 0x23c4ac0
PlotAdjacentFriendlyTerritory::~PlotAdjacentFriendlyTerritory() {
    /* XP2 assembly
    0x23c4a60: push   r15
    0x23c4a62: push   r14
    0x23c4a64: push   rbx
    0x23c4a65: mov    rbx,rdi
    0x23c4a68: mov    rax,QWORD PTR [rip+0x174ddf9]        # 3b12868 <vtable for GameEffects::Requirements::PlotAdjacentFriendlyTerritory+0xdd688>
    0x23c4a6f: add    rax,0x10
    0x23c4a73: mov    QWORD PTR [rbx],rax
    0x23c4a76: lea    r14,[rbx+0xa8]
    0x23c4a7d: mov    rdi,r14
    0x23c4a80: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c4a85: mov    rdi,r14
    0x23c4a88: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c4a8d: mov    rdi,rbx
    0x23c4a90: pop    rbx
    0x23c4a91: pop    r14
    0x23c4a93: pop    r15
    0x23c4a95: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c4a9a: mov    r15,rax
    0x23c4a9d: mov    rdi,r14
    0x23c4aa0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c4aa5: mov    rdi,rbx
    0x23c4aa8: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c4aad: mov    rdi,r15
    0x23c4ab0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23c4ac0: push   rbx
    0x23c4ac1: mov    rbx,rdi
    0x23c4ac4: call   1f0af10 <GameEffects::Requirements::PlotAdjacentFriendlyTerritory::~PlotAdjacentFriendlyTerritory()@plt>
    0x23c4ac9: mov    rdi,rbx
    0x23c4acc: pop    rbx
    0x23c4acd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23c4a60);
}

// XP2 pending 0x23c4af0
void PlotAdjacentFriendlyTerritory::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c4af0: ret
    */
    xp2::unimplemented(0x23c4af0);
}

} // namespace xp2::GameEffects::Requirements
