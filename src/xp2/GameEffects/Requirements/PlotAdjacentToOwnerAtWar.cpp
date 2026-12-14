#include "xp2/GameEffects/Requirements/PlotAdjacentToOwnerAtWar.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23c4f90
void PlotAdjacentToOwnerAtWar::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c4f90: ret
    */
    xp2::unimplemented(0x23c4f90);
}

// XP2 pending 0x23c52d0
// XP2 pending 0x23c5380
PlotAdjacentToOwnerAtWar::~PlotAdjacentToOwnerAtWar() {
    /* XP2 assembly
    0x23c52d0: push   r15
    0x23c52d2: push   r14
    0x23c52d4: push   r12
    0x23c52d6: push   rbx
    0x23c52d7: push   rax
    0x23c52d8: mov    r12,rdi
    0x23c52db: mov    rax,QWORD PTR [rip+0x1757626]        # 3b1c908 <vtable for GameEffects::Requirements::PlotAdjacentToOwnerAtWar+0xe7548>
    0x23c52e2: add    rax,0x10
    0x23c52e6: mov    QWORD PTR [r12],rax
    0x23c52ea: lea    r14,[r12+0x90]
    0x23c52f2: mov    rdi,r14
    0x23c52f5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c52fa: lea    r15,[r12+0xa0]
    0x23c5302: mov    rdi,r15
    0x23c5305: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c530a: lea    rbx,[r12+0xb0]
    0x23c5312: mov    rdi,rbx
    0x23c5315: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c531a: mov    rdi,rbx
    0x23c531d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c5322: mov    rdi,r15
    0x23c5325: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c532a: mov    rdi,r14
    0x23c532d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c5332: mov    rdi,r12
    0x23c5335: add    rsp,0x8
    0x23c5339: pop    rbx
    0x23c533a: pop    r12
    0x23c533c: pop    r14
    0x23c533e: pop    r15
    0x23c5340: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c5345: mov    rbx,rax
    0x23c5348: lea    rdi,[r12+0xb0]
    0x23c5350: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c5355: lea    rdi,[r12+0xa0]
    0x23c535d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c5362: mov    rdi,r14
    0x23c5365: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c536a: mov    rdi,r12
    0x23c536d: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c5372: mov    rdi,rbx
    0x23c5375: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23c5380: push   rbx
    0x23c5381: mov    rbx,rdi
    0x23c5384: call   1f592e0 <GameEffects::Requirements::PlotAdjacentToOwnerAtWar::~PlotAdjacentToOwnerAtWar()@plt>
    0x23c5389: mov    rdi,rbx
    0x23c538c: pop    rbx
    0x23c538d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23c52d0);
}

} // namespace xp2::GameEffects::Requirements
