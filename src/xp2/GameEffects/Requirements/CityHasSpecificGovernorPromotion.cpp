#include "xp2/GameEffects/Requirements/CityHasSpecificGovernorPromotion.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b1fb0
void CityHasSpecificGovernorPromotion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b1fb0: ret
    */
    xp2::unimplemented(0x23b1fb0);
}

// XP2 pending 0x23b2190
// XP2 pending 0x23b2210
CityHasSpecificGovernorPromotion::~CityHasSpecificGovernorPromotion() {
    /* XP2 assembly
    0x23b2190: push   r15
    0x23b2192: push   r14
    0x23b2194: push   rbx
    0x23b2195: mov    r15,rdi
    0x23b2198: mov    rax,QWORD PTR [rip+0x176a969]        # 3b1cb08 <vtable for GameEffects::Requirements::CityHasSpecificGovernorPromotion+0xeac78>
    0x23b219f: add    rax,0x10
    0x23b21a3: mov    QWORD PTR [r15],rax
    0x23b21a6: lea    r14,[r15+0x90]
    0x23b21ad: mov    rdi,r14
    0x23b21b0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b21b5: lea    rbx,[r15+0xa0]
    0x23b21bc: mov    rdi,rbx
    0x23b21bf: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b21c4: mov    rdi,rbx
    0x23b21c7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b21cc: mov    rdi,r14
    0x23b21cf: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b21d4: mov    rdi,r15
    0x23b21d7: pop    rbx
    0x23b21d8: pop    r14
    0x23b21da: pop    r15
    0x23b21dc: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b21e1: mov    rbx,rax
    0x23b21e4: lea    rdi,[r15+0xa0]
    0x23b21eb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b21f0: mov    rdi,r14
    0x23b21f3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b21f8: mov    rdi,r15
    0x23b21fb: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b2200: mov    rdi,rbx
    0x23b2203: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23b2210: push   rbx
    0x23b2211: mov    rbx,rdi
    0x23b2214: call   1e53b10 <GameEffects::Requirements::CityHasSpecificGovernorPromotion::~CityHasSpecificGovernorPromotion()@plt>
    0x23b2219: mov    rdi,rbx
    0x23b221c: pop    rbx
    0x23b221d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23b2190);
}

} // namespace xp2::GameEffects::Requirements
