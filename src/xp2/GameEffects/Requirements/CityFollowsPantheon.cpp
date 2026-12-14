#include "xp2/GameEffects/Requirements/CityFollowsPantheon.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2374b40
const char * CityFollowsPantheon::GetTypeName() {
    /* XP2 assembly
    0x2374b40: lea    rax,[rip+0xa9f36c]        # 2e13eb3 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2403>
    0x2374b47: ret
    */
    xp2::unimplemented(0x2374b40);
}

// XP2 pending 0x2374b50
void CityFollowsPantheon::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2374b50: ret
    */
    xp2::unimplemented(0x2374b50);
}

// XP2 pending 0x2374c10
// XP2 pending 0x2374c70
CityFollowsPantheon::~CityFollowsPantheon() {
    /* XP2 assembly
    0x2374c10: push   r15
    0x2374c12: push   r14
    0x2374c14: push   rbx
    0x2374c15: mov    rbx,rdi
    0x2374c18: mov    rax,QWORD PTR [rip+0x17a8101]        # 3b1cd20 <vtable for GameEffects::Requirements::CityFollowsPantheon+0xf28d0>
    0x2374c1f: add    rax,0x10
    0x2374c23: mov    QWORD PTR [rbx],rax
    0x2374c26: lea    r14,[rbx+0x88]
    0x2374c2d: mov    rdi,r14
    0x2374c30: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2374c35: mov    rdi,r14
    0x2374c38: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2374c3d: mov    rdi,rbx
    0x2374c40: pop    rbx
    0x2374c41: pop    r14
    0x2374c43: pop    r15
    0x2374c45: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2374c4a: mov    r15,rax
    0x2374c4d: mov    rdi,r14
    0x2374c50: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2374c55: mov    rdi,rbx
    0x2374c58: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2374c5d: mov    rdi,r15
    0x2374c60: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2374c70: push   rbx
    0x2374c71: mov    rbx,rdi
    0x2374c74: call   1f1f630 <GameEffects::Requirements::CityFollowsPantheon::~CityFollowsPantheon()@plt>
    0x2374c79: mov    rdi,rbx
    0x2374c7c: pop    rbx
    0x2374c7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2374c10);
}

} // namespace xp2::GameEffects::Requirements
