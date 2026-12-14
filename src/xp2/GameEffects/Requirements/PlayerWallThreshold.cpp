#include "xp2/GameEffects/Requirements/PlayerWallThreshold.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23c3830
void PlayerWallThreshold::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c3830: ret
    */
    xp2::unimplemented(0x23c3830);
}

// XP2 pending 0x23c4240
// XP2 pending 0x23c4330
PlayerWallThreshold::~PlayerWallThreshold() {
    /* XP2 assembly
    0x23c4240: push   rbp
    0x23c4241: push   r15
    0x23c4243: push   r14
    0x23c4245: push   r13
    0x23c4247: push   r12
    0x23c4249: push   rbx
    0x23c424a: push   rax
    0x23c424b: mov    rbx,rdi
    0x23c424e: mov    rax,QWORD PTR [rip+0x175ab73]        # 3b1edc8 <vtable for GameEffects::Requirements::PlayerWallThreshold+0xe9da8>
    0x23c4255: add    rax,0x10
    0x23c4259: mov    QWORD PTR [rbx],rax
    0x23c425c: lea    r14,[rbx+0x90]
    0x23c4263: mov    rdi,r14
    0x23c4266: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c426b: lea    r15,[rbx+0xa0]
    0x23c4272: mov    rdi,r15
    0x23c4275: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c427a: lea    r12,[rbx+0xb0]
    0x23c4281: mov    rdi,r12
    0x23c4284: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c4289: lea    r13,[rbx+0xc0]
    0x23c4290: mov    rdi,r13
    0x23c4293: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c4298: lea    rbp,[rbx+0xd0]
    0x23c429f: mov    rdi,rbp
    0x23c42a2: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c42a7: mov    rdi,rbp
    0x23c42aa: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c42af: mov    rdi,r13
    0x23c42b2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c42b7: mov    rdi,r12
    0x23c42ba: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c42bf: mov    rdi,r15
    0x23c42c2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c42c7: mov    rdi,r14
    0x23c42ca: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c42cf: mov    rdi,rbx
    0x23c42d2: add    rsp,0x8
    0x23c42d6: pop    rbx
    0x23c42d7: pop    r12
    0x23c42d9: pop    r13
    0x23c42db: pop    r14
    0x23c42dd: pop    r15
    0x23c42df: pop    rbp
    0x23c42e0: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c42e5: mov    rbp,rax
    0x23c42e8: lea    rdi,[rbx+0xd0]
    0x23c42ef: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c42f4: lea    rdi,[rbx+0xc0]
    0x23c42fb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c4300: lea    rdi,[rbx+0xb0]
    0x23c4307: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c430c: lea    rdi,[rbx+0xa0]
    0x23c4313: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c4318: mov    rdi,r14
    0x23c431b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c4320: mov    rdi,rbx
    0x23c4323: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c4328: mov    rdi,rbp
    0x23c432b: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23c4330: push   rbx
    0x23c4331: mov    rbx,rdi
    0x23c4334: call   1eba6c0 <GameEffects::Requirements::PlayerWallThreshold::~PlayerWallThreshold()@plt>
    0x23c4339: mov    rdi,rbx
    0x23c433c: pop    rbx
    0x23c433d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23c4240);
}

} // namespace xp2::GameEffects::Requirements
