#include "xp2/GameEffects/Requirements/RequirementSetIsMet.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23911e0
void RequirementSetIsMet::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23911e0: ret
    */
    xp2::unimplemented(0x23911e0);
}

// XP2 pending 0x23913a0
// XP2 pending 0x2391430
RequirementSetIsMet::~RequirementSetIsMet() {
    /* XP2 assembly
    0x23913a0: push   r15
    0x23913a2: push   r14
    0x23913a4: push   rbx
    0x23913a5: mov    rbx,rdi
    0x23913a8: mov    rax,QWORD PTR [rip+0x1783c69]        # 3b15018 <vtable for GameEffects::Requirements::RequirementSetIsMet+0xe59f8>
    0x23913af: add    rax,0x10
    0x23913b3: mov    QWORD PTR [rbx],rax
    0x23913b6: lea    r14,[rbx+0x88]
    0x23913bd: mov    rdi,QWORD PTR [rbx+0x88]
    0x23913c4: test   rdi,rdi
    0x23913c7: je     23913de
    0x23913c9: mov    rax,QWORD PTR [rdi]
    0x23913cc: call   QWORD PTR [rax+0x78]
    0x23913cf: mov    rcx,QWORD PTR [rax]
    0x23913d2: lea    rsi,[rbx+0x98]
    0x23913d9: mov    rdi,rax
    0x23913dc: call   QWORD PTR [rcx]
    0x23913de: lea    rdi,[rbx+0x98]
    0x23913e5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23913ea: mov    rdi,r14
    0x23913ed: call   1eca9b0 <std::__1::shared_ptr<GameEffects::IRequirementSet>::~shared_ptr()@plt>
    0x23913f2: mov    rdi,rbx
    0x23913f5: pop    rbx
    0x23913f6: pop    r14
    0x23913f8: pop    r15
    0x23913fa: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23913ff: mov    r15,rax
    0x2391402: lea    rdi,[rbx+0x98]
    0x2391409: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239140e: mov    rdi,r14
    0x2391411: call   1eca9b0 <std::__1::shared_ptr<GameEffects::IRequirementSet>::~shared_ptr()@plt>
    0x2391416: mov    rdi,rbx
    0x2391419: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x239141e: mov    rdi,r15
    0x2391421: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2391430: push   rbx
    0x2391431: mov    rbx,rdi
    0x2391434: call   1f3dd80 <GameEffects::Requirements::RequirementSetIsMet::~RequirementSetIsMet()@plt>
    0x2391439: mov    rdi,rbx
    0x239143c: pop    rbx
    0x239143d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23913a0);
}

} // namespace xp2::GameEffects::Requirements
