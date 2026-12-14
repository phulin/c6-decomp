#include "xp2/GameEffects/Requirements/PlotResourceClassTypeMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x238f250
void PlotResourceClassTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238f250: ret
    */
    xp2::unimplemented(0x238f250);
}

// XP2 pending 0x238f520
// XP2 pending 0x238f590
PlotResourceClassTypeMatches::~PlotResourceClassTypeMatches() {
    /* XP2 assembly
    0x238f520: push   r15
    0x238f522: push   r14
    0x238f524: push   rbx
    0x238f525: mov    rbx,rdi
    0x238f528: mov    rax,QWORD PTR [rip+0x178cee9]        # 3b1c418 <vtable for GameEffects::Requirements::PlotResourceClassTypeMatches+0xed328>
    0x238f52f: add    rax,0x10
    0x238f533: mov    QWORD PTR [rbx],rax
    0x238f536: lea    r14,[rbx+0xb8]
    0x238f53d: mov    rdi,r14
    0x238f540: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238f545: mov    rdi,r14
    0x238f548: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238f54d: lea    rdi,[rbx+0xa0]
    0x238f554: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x238f559: mov    rdi,rbx
    0x238f55c: pop    rbx
    0x238f55d: pop    r14
    0x238f55f: pop    r15
    0x238f561: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238f566: mov    r15,rax
    0x238f569: mov    rdi,r14
    0x238f56c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238f571: lea    rdi,[rbx+0xa0]
    0x238f578: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x238f57d: mov    rdi,rbx
    0x238f580: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238f585: mov    rdi,r15
    0x238f588: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x238f590: push   rbx
    0x238f591: mov    rbx,rdi
    0x238f594: call   1f6b980 <GameEffects::Requirements::PlotResourceClassTypeMatches::~PlotResourceClassTypeMatches()@plt>
    0x238f599: mov    rdi,rbx
    0x238f59c: pop    rbx
    0x238f59d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x238f520);
}

} // namespace xp2::GameEffects::Requirements
