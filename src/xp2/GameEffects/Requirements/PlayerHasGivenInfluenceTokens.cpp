#include "xp2/GameEffects/Requirements/PlayerHasGivenInfluenceTokens.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23bd270
const char * PlayerHasGivenInfluenceTokens::GetTypeName() {
    /* XP2 assembly
    0x23bd270: lea    rax,[rip+0xa56ff8]        # 2e1426f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x27bf>
    0x23bd277: ret
    */
    xp2::unimplemented(0x23bd270);
}

// XP2 pending 0x23bd280
void PlayerHasGivenInfluenceTokens::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bd280: ret
    */
    xp2::unimplemented(0x23bd280);
}

// XP2 pending 0x23bd3c0
// XP2 pending 0x23bd420
PlayerHasGivenInfluenceTokens::~PlayerHasGivenInfluenceTokens() {
    /* XP2 assembly
    0x23bd3c0: push   r15
    0x23bd3c2: push   r14
    0x23bd3c4: push   rbx
    0x23bd3c5: mov    rbx,rdi
    0x23bd3c8: mov    rax,QWORD PTR [rip+0x174d0e9]        # 3b0a4b8 <vtable for GameEffects::Requirements::PlayerHasGivenInfluenceTokens+0xd6818>
    0x23bd3cf: add    rax,0x10
    0x23bd3d3: mov    QWORD PTR [rbx],rax
    0x23bd3d6: lea    r14,[rbx+0x88]
    0x23bd3dd: mov    rdi,r14
    0x23bd3e0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bd3e5: mov    rdi,r14
    0x23bd3e8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bd3ed: mov    rdi,rbx
    0x23bd3f0: pop    rbx
    0x23bd3f1: pop    r14
    0x23bd3f3: pop    r15
    0x23bd3f5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bd3fa: mov    r15,rax
    0x23bd3fd: mov    rdi,r14
    0x23bd400: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bd405: mov    rdi,rbx
    0x23bd408: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bd40d: mov    rdi,r15
    0x23bd410: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23bd420: push   rbx
    0x23bd421: mov    rbx,rdi
    0x23bd424: call   1e2b290 <GameEffects::Requirements::PlayerHasGivenInfluenceTokens::~PlayerHasGivenInfluenceTokens()@plt>
    0x23bd429: mov    rdi,rbx
    0x23bd42c: pop    rbx
    0x23bd42d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23bd3c0);
}

} // namespace xp2::GameEffects::Requirements
