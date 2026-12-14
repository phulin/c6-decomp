#include "xp2/GameEffects/Requirements/PlotNearbyFriendlyUnitTagMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23c7c00
void PlotNearbyFriendlyUnitTagMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c7c00: ret
    */
    xp2::unimplemented(0x23c7c00);
}

// XP2 pending 0x23c7e90
// XP2 pending 0x23c7f00
PlotNearbyFriendlyUnitTagMatches::~PlotNearbyFriendlyUnitTagMatches() {
    /* XP2 assembly
    0x23c7e90: push   r15
    0x23c7e92: push   r14
    0x23c7e94: push   rbx
    0x23c7e95: mov    rbx,rdi
    0x23c7e98: mov    rax,QWORD PTR [rip+0x174bc81]        # 3b13b20 <vtable for GameEffects::Requirements::PlotNearbyFriendlyUnitTagMatches+0xde060>
    0x23c7e9f: add    rax,0x10
    0x23c7ea3: mov    QWORD PTR [rbx],rax
    0x23c7ea6: lea    r14,[rbx+0xb0]
    0x23c7ead: mov    rdi,r14
    0x23c7eb0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c7eb5: mov    rdi,r14
    0x23c7eb8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c7ebd: lea    rdi,[rbx+0x90]
    0x23c7ec4: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23c7ec9: mov    rdi,rbx
    0x23c7ecc: pop    rbx
    0x23c7ecd: pop    r14
    0x23c7ecf: pop    r15
    0x23c7ed1: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c7ed6: mov    r15,rax
    0x23c7ed9: mov    rdi,r14
    0x23c7edc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c7ee1: lea    rdi,[rbx+0x90]
    0x23c7ee8: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23c7eed: mov    rdi,rbx
    0x23c7ef0: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c7ef5: mov    rdi,r15
    0x23c7ef8: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23c7f00: push   rbx
    0x23c7f01: mov    rbx,rdi
    0x23c7f04: call   1e3d570 <GameEffects::Requirements::PlotNearbyFriendlyUnitTagMatches::~PlotNearbyFriendlyUnitTagMatches()@plt>
    0x23c7f09: mov    rdi,rbx
    0x23c7f0c: pop    rbx
    0x23c7f0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23c7e90);
}

} // namespace xp2::GameEffects::Requirements
