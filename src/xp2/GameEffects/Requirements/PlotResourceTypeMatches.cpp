#include "xp2/GameEffects/Requirements/PlotResourceTypeMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x238f810
void PlotResourceTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238f810: ret
    */
    xp2::unimplemented(0x238f810);
}

// XP2 pending 0x238f820
// XP2 pending 0x238f890
PlotResourceTypeMatches::~PlotResourceTypeMatches() {
    /* XP2 assembly
    0x238f820: push   r15
    0x238f822: push   r14
    0x238f824: push   rbx
    0x238f825: mov    rbx,rdi
    0x238f828: mov    rax,QWORD PTR [rip+0x1785651]        # 3b14e80 <vtable for GameEffects::Requirements::PlotResourceTypeMatches+0xe5cb0>
    0x238f82f: add    rax,0x10
    0x238f833: mov    QWORD PTR [rbx],rax
    0x238f836: lea    r14,[rbx+0xb8]
    0x238f83d: mov    rdi,r14
    0x238f840: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238f845: mov    rdi,r14
    0x238f848: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238f84d: lea    rdi,[rbx+0xa0]
    0x238f854: call   1fb89d0 <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x238f859: mov    rdi,rbx
    0x238f85c: pop    rbx
    0x238f85d: pop    r14
    0x238f85f: pop    r15
    0x238f861: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238f866: mov    r15,rax
    0x238f869: mov    rdi,r14
    0x238f86c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238f871: lea    rdi,[rbx+0xa0]
    0x238f878: call   1fb89d0 <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x238f87d: mov    rdi,rbx
    0x238f880: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238f885: mov    rdi,r15
    0x238f888: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x238f890: push   rbx
    0x238f891: mov    rbx,rdi
    0x238f894: call   1f26300 <GameEffects::Requirements::PlotResourceTypeMatches::~PlotResourceTypeMatches()@plt>
    0x238f899: mov    rdi,rbx
    0x238f89c: pop    rbx
    0x238f89d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x238f820);
}

} // namespace xp2::GameEffects::Requirements
