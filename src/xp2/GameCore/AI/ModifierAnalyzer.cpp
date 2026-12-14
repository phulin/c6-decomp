#include "xp2/GameCore/AI/ModifierAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x2052df0
ModifierAnalyzer::ModifierAnalyzer(const GameCore::AI::ModifierAnalyzer &) {
    /* XP2 assembly
    0x2052df0: push   r14
    0x2052df2: push   rbx
    0x2052df3: push   rax
    0x2052df4: mov    rbx,rsi
    0x2052df7: mov    r14,rdi
    0x2052dfa: mov    eax,DWORD PTR [rbx+0x10]
    0x2052dfd: mov    DWORD PTR [r14+0x10],eax
    0x2052e01: movups xmm0,XMMWORD PTR [rbx]
    0x2052e04: movups XMMWORD PTR [r14],xmm0
    0x2052e08: lea    rdi,[r14+0x18]
    0x2052e0c: lea    rsi,[rbx+0x18]
    0x2052e10: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x2052e15: mov    rax,QWORD PTR [rbx+0x30]
    0x2052e19: mov    QWORD PTR [r14+0x30],rax
    0x2052e1d: add    rsp,0x8
    0x2052e21: pop    rbx
    0x2052e22: pop    r14
    0x2052e24: ret
    */
    xp2::unimplemented(0x2052df0);
}

// XP2 pending 0x20e7c70
ModifierAnalyzer::ModifierAnalyzer() {
    /* XP2 assembly
    0x20e7c70: xorps  xmm0,xmm0
    0x20e7c73: movups XMMWORD PTR [rdi],xmm0
    0x20e7c76: mov    DWORD PTR [rdi+0x10],0x0
    0x20e7c7d: movups XMMWORD PTR [rdi+0x28],xmm0
    0x20e7c81: movups XMMWORD PTR [rdi+0x18],xmm0
    0x20e7c85: ret
    */
    xp2::unimplemented(0x20e7c70);
}

// XP2 pending 0x20e7c90
ModifierAnalyzer::~ModifierAnalyzer() {
    /* XP2 assembly
    0x20e7c90: push   rbx
    0x20e7c91: mov    rbx,rdi
    0x20e7c94: mov    rdi,QWORD PTR [rbx+0x30]
    0x20e7c98: test   rdi,rdi
    0x20e7c9b: je     20e7ca3
    0x20e7c9d: mov    rax,QWORD PTR [rdi]
    0x20e7ca0: call   QWORD PTR [rax+0x8]
    0x20e7ca3: mov    QWORD PTR [rbx+0x30],0x0
    0x20e7cab: add    rbx,0x18
    0x20e7caf: mov    rdi,rbx
    0x20e7cb2: pop    rbx
    0x20e7cb3: jmp    1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    */
    xp2::unimplemented(0x20e7c90);
}

} // namespace xp2::GameCore::AI
