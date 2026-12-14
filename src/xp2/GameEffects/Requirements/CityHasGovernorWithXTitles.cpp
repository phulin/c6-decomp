#include "xp2/GameEffects/Requirements/CityHasGovernorWithXTitles.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b1650
void CityHasGovernorWithXTitles::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b1650: ret
    */
    xp2::unimplemented(0x23b1650);
}

// XP2 pending 0x23b18e0
// XP2 pending 0x23b1990
CityHasGovernorWithXTitles::~CityHasGovernorWithXTitles() {
    /* XP2 assembly
    0x23b18e0: push   r15
    0x23b18e2: push   r14
    0x23b18e4: push   r12
    0x23b18e6: push   rbx
    0x23b18e7: push   rax
    0x23b18e8: mov    r12,rdi
    0x23b18eb: mov    rax,QWORD PTR [rip+0x176275e]        # 3b14050 <vtable for GameEffects::Requirements::CityHasGovernorWithXTitles+0xe2360>
    0x23b18f2: add    rax,0x10
    0x23b18f6: mov    QWORD PTR [r12],rax
    0x23b18fa: lea    r14,[r12+0x90]
    0x23b1902: mov    rdi,r14
    0x23b1905: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b190a: lea    r15,[r12+0xa0]
    0x23b1912: mov    rdi,r15
    0x23b1915: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b191a: lea    rbx,[r12+0xb0]
    0x23b1922: mov    rdi,rbx
    0x23b1925: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b192a: mov    rdi,rbx
    0x23b192d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b1932: mov    rdi,r15
    0x23b1935: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b193a: mov    rdi,r14
    0x23b193d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b1942: mov    rdi,r12
    0x23b1945: add    rsp,0x8
    0x23b1949: pop    rbx
    0x23b194a: pop    r12
    0x23b194c: pop    r14
    0x23b194e: pop    r15
    0x23b1950: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b1955: mov    rbx,rax
    0x23b1958: lea    rdi,[r12+0xb0]
    0x23b1960: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b1965: lea    rdi,[r12+0xa0]
    0x23b196d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b1972: mov    rdi,r14
    0x23b1975: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b197a: mov    rdi,r12
    0x23b197d: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b1982: mov    rdi,rbx
    0x23b1985: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23b1990: push   rbx
    0x23b1991: mov    rbx,rdi
    0x23b1994: call   1e83880 <GameEffects::Requirements::CityHasGovernorWithXTitles::~CityHasGovernorWithXTitles()@plt>
    0x23b1999: mov    rdi,rbx
    0x23b199c: pop    rbx
    0x23b199d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23b18e0);
}

} // namespace xp2::GameEffects::Requirements
