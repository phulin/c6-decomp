#include "xp2/GameEffects/Requirements/PlotResourceTagMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x238f690
void PlotResourceTagMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238f690: ret
    */
    xp2::unimplemented(0x238f690);
}

// XP2 pending 0x2435500
// XP2 pending 0x2435530
PlotResourceTagMatches::~PlotResourceTagMatches() {
    /* XP2 assembly
    0x2435500: push   rbx
    0x2435501: mov    rbx,rdi
    0x2435504: mov    rax,QWORD PTR [rip+0x16e7cad]        # 3b1d1b8 <vtable for GameEffects::Requirements::PlotResourceTagMatches+0xced20>
    0x243550b: add    rax,0x10
    0x243550f: mov    QWORD PTR [rbx],rax
    0x2435512: lea    rdi,[rbx+0xa0]
    0x2435519: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x243551e: mov    rdi,rbx
    0x2435521: pop    rbx
    0x2435522: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    */
    /* XP2 assembly
    0x2435530: push   rbx
    0x2435531: mov    rbx,rdi
    0x2435534: call   1e63d30 <GameEffects::Requirements::PlotResourceTagMatches::~PlotResourceTagMatches()@plt>
    0x2435539: mov    rdi,rbx
    0x243553c: pop    rbx
    0x243553d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435500);
}

// XP2 pending 0x254a590
PlotResourceTagMatches::PlotResourceTagMatches() {
    /* XP2 assembly
    0x254a590: push   rbx
    0x254a591: mov    rbx,rdi
    0x254a594: call   1e05bb0 <GameEffects::Requirements::PlotRequirement::PlotRequirement()@plt>
    0x254a599: mov    rax,QWORD PTR [rip+0x15d2c18]        # 3b1d1b8 <vtable for GameEffects::Requirements::PlotResourceTagMatches+0xced20>
    0x254a5a0: add    rax,0x10
    0x254a5a4: mov    QWORD PTR [rbx],rax
    0x254a5a7: xorps  xmm0,xmm0
    0x254a5aa: movups XMMWORD PTR [rbx+0xa0],xmm0
    0x254a5b1: mov    QWORD PTR [rbx+0xb0],0x0
    0x254a5bc: pop    rbx
    0x254a5bd: ret
    */
    xp2::unimplemented(0x254a590);
}

} // namespace xp2::GameEffects::Requirements
