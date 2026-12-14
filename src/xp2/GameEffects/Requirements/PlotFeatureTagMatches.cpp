#include "xp2/GameEffects/Requirements/PlotFeatureTagMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x238cc60
void PlotFeatureTagMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238cc60: ret
    */
    xp2::unimplemented(0x238cc60);
}

// XP2 pending 0x238ce70
// XP2 pending 0x238cf00
PlotFeatureTagMatches::~PlotFeatureTagMatches() {
    /* XP2 assembly
    0x238ce70: push   r15
    0x238ce72: push   r14
    0x238ce74: push   rbx
    0x238ce75: mov    rbx,rdi
    0x238ce78: mov    rax,QWORD PTR [rip+0x177b2c9]        # 3b08148 <vtable for GameEffects::Requirements::PlotFeatureTagMatches+0xd98e8>
    0x238ce7f: add    rax,0x10
    0x238ce83: mov    QWORD PTR [rbx],rax
    0x238ce86: lea    r14,[rbx+0xa0]
    0x238ce8d: mov    rdi,r14
    0x238ce90: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238ce95: lea    r15,[rbx+0xb0]
    0x238ce9c: mov    rdi,r15
    0x238ce9f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238cea4: lea    rdi,[rbx+0xc0]
    0x238ceab: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x238ceb0: mov    rdi,r15
    0x238ceb3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238ceb8: mov    rdi,r14
    0x238cebb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238cec0: mov    rdi,rbx
    0x238cec3: pop    rbx
    0x238cec4: pop    r14
    0x238cec6: pop    r15
    0x238cec8: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238cecd: mov    r15,rax
    0x238ced0: lea    rdi,[rbx+0xc0]
    0x238ced7: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x238cedc: lea    rdi,[rbx+0xb0]
    0x238cee3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238cee8: mov    rdi,r14
    0x238ceeb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238cef0: mov    rdi,rbx
    0x238cef3: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238cef8: mov    rdi,r15
    0x238cefb: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x238cf00: push   rbx
    0x238cf01: mov    rbx,rdi
    0x238cf04: call   1e516b0 <GameEffects::Requirements::PlotFeatureTagMatches::~PlotFeatureTagMatches()@plt>
    0x238cf09: mov    rdi,rbx
    0x238cf0c: pop    rbx
    0x238cf0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x238ce70);
}

} // namespace xp2::GameEffects::Requirements
