#include "xp2/GameEffects/Requirements/PlotAdjacentResourceClassTypeMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x238b990
void PlotAdjacentResourceClassTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238b990: ret
    */
    xp2::unimplemented(0x238b990);
}

// XP2 pending 0x238bb40
// XP2 pending 0x238bbb0
PlotAdjacentResourceClassTypeMatches::~PlotAdjacentResourceClassTypeMatches() {
    /* XP2 assembly
    0x238bb40: push   r15
    0x238bb42: push   r14
    0x238bb44: push   rbx
    0x238bb45: mov    rbx,rdi
    0x238bb48: mov    rax,QWORD PTR [rip+0x1789d31]        # 3b15880 <vtable for GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches+0xe73a0>
    0x238bb4f: add    rax,0x10
    0x238bb53: mov    QWORD PTR [rbx],rax
    0x238bb56: lea    r14,[rbx+0xa8]
    0x238bb5d: mov    rdi,r14
    0x238bb60: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238bb65: lea    rdi,[rbx+0xb8]
    0x238bb6c: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x238bb71: mov    rdi,r14
    0x238bb74: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238bb79: mov    rdi,rbx
    0x238bb7c: pop    rbx
    0x238bb7d: pop    r14
    0x238bb7f: pop    r15
    0x238bb81: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238bb86: mov    r15,rax
    0x238bb89: lea    rdi,[rbx+0xb8]
    0x238bb90: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x238bb95: mov    rdi,r14
    0x238bb98: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238bb9d: mov    rdi,rbx
    0x238bba0: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238bba5: mov    rdi,r15
    0x238bba8: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x238bbb0: push   rbx
    0x238bbb1: mov    rbx,rdi
    0x238bbb4: call   1f1f020 <GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches::~PlotAdjacentResourceClassTypeMatches()@plt>
    0x238bbb9: mov    rdi,rbx
    0x238bbbc: pop    rbx
    0x238bbbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x238bb40);
}

} // namespace xp2::GameEffects::Requirements
