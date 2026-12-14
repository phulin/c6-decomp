#include "xp2/GameEffects/Requirements/PlotHasAnyResource.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23c7540
void PlotHasAnyResource::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c7540: ret
    */
    xp2::unimplemented(0x23c7540);
}

// XP2 pending 0x23c7970
// XP2 pending 0x23c7a20
PlotHasAnyResource::~PlotHasAnyResource() {
    /* XP2 assembly
    0x23c7970: push   r15
    0x23c7972: push   r14
    0x23c7974: push   r12
    0x23c7976: push   rbx
    0x23c7977: push   rax
    0x23c7978: mov    r12,rdi
    0x23c797b: mov    rax,QWORD PTR [rip+0x1748a56]        # 3b103d8 <vtable for GameEffects::Requirements::PlotHasAnyResource+0xda9f8>
    0x23c7982: add    rax,0x10
    0x23c7986: mov    QWORD PTR [r12],rax
    0x23c798a: lea    r14,[r12+0xa0]
    0x23c7992: mov    rdi,r14
    0x23c7995: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c799a: lea    r15,[r12+0xb0]
    0x23c79a2: mov    rdi,r15
    0x23c79a5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c79aa: lea    rbx,[r12+0xc0]
    0x23c79b2: mov    rdi,rbx
    0x23c79b5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c79ba: mov    rdi,rbx
    0x23c79bd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c79c2: mov    rdi,r15
    0x23c79c5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c79ca: mov    rdi,r14
    0x23c79cd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c79d2: mov    rdi,r12
    0x23c79d5: add    rsp,0x8
    0x23c79d9: pop    rbx
    0x23c79da: pop    r12
    0x23c79dc: pop    r14
    0x23c79de: pop    r15
    0x23c79e0: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c79e5: mov    rbx,rax
    0x23c79e8: lea    rdi,[r12+0xc0]
    0x23c79f0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c79f5: lea    rdi,[r12+0xb0]
    0x23c79fd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c7a02: mov    rdi,r14
    0x23c7a05: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c7a0a: mov    rdi,r12
    0x23c7a0d: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c7a12: mov    rdi,rbx
    0x23c7a15: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23c7a20: push   rbx
    0x23c7a21: mov    rbx,rdi
    0x23c7a24: call   1ea84a0 <GameEffects::Requirements::PlotHasAnyResource::~PlotHasAnyResource()@plt>
    0x23c7a29: mov    rdi,rbx
    0x23c7a2c: pop    rbx
    0x23c7a2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23c7970);
}

} // namespace xp2::GameEffects::Requirements
