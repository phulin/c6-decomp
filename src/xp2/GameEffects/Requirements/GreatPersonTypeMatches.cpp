#include "xp2/GameEffects/Requirements/GreatPersonTypeMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b57a0
void GreatPersonTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b57a0: ret
    */
    xp2::unimplemented(0x23b57a0);
}

// XP2 pending 0x23b58e0
// XP2 pending 0x23b5940
GreatPersonTypeMatches::~GreatPersonTypeMatches() {
    /* XP2 assembly
    0x23b58e0: push   r15
    0x23b58e2: push   r14
    0x23b58e4: push   rbx
    0x23b58e5: mov    rbx,rdi
    0x23b58e8: mov    rax,QWORD PTR [rip+0x1753951]        # 3b09240 <vtable for GameEffects::Requirements::GreatPersonTypeMatches+0xd69f0>
    0x23b58ef: add    rax,0x10
    0x23b58f3: mov    QWORD PTR [rbx],rax
    0x23b58f6: lea    r14,[rbx+0x90]
    0x23b58fd: mov    rdi,r14
    0x23b5900: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b5905: mov    rdi,r14
    0x23b5908: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b590d: mov    rdi,rbx
    0x23b5910: pop    rbx
    0x23b5911: pop    r14
    0x23b5913: pop    r15
    0x23b5915: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b591a: mov    r15,rax
    0x23b591d: mov    rdi,r14
    0x23b5920: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b5925: mov    rdi,rbx
    0x23b5928: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b592d: mov    rdi,r15
    0x23b5930: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23b5940: push   rbx
    0x23b5941: mov    rbx,rdi
    0x23b5944: call   1f2fbf0 <GameEffects::Requirements::GreatPersonTypeMatches::~GreatPersonTypeMatches()@plt>
    0x23b5949: mov    rdi,rbx
    0x23b594c: pop    rbx
    0x23b594d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23b58e0);
}

} // namespace xp2::GameEffects::Requirements
