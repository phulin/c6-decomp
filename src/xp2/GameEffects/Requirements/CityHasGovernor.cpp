#include "xp2/GameEffects/Requirements/CityHasGovernor.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b1140
void CityHasGovernor::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b1140: ret
    */
    xp2::unimplemented(0x23b1140);
}

// XP2 pending 0x23b1360
// XP2 pending 0x23b1410
CityHasGovernor::~CityHasGovernor() {
    /* XP2 assembly
    0x23b1360: push   r15
    0x23b1362: push   r14
    0x23b1364: push   r12
    0x23b1366: push   rbx
    0x23b1367: push   rax
    0x23b1368: mov    r12,rdi
    0x23b136b: mov    rax,QWORD PTR [rip+0x1768a16]        # 3b19d88 <vtable for GameEffects::Requirements::CityHasGovernor+0xe8168>
    0x23b1372: add    rax,0x10
    0x23b1376: mov    QWORD PTR [r12],rax
    0x23b137a: lea    r14,[r12+0x90]
    0x23b1382: mov    rdi,r14
    0x23b1385: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b138a: lea    r15,[r12+0xa0]
    0x23b1392: mov    rdi,r15
    0x23b1395: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b139a: lea    rbx,[r12+0xb0]
    0x23b13a2: mov    rdi,rbx
    0x23b13a5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b13aa: mov    rdi,rbx
    0x23b13ad: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b13b2: mov    rdi,r15
    0x23b13b5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b13ba: mov    rdi,r14
    0x23b13bd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b13c2: mov    rdi,r12
    0x23b13c5: add    rsp,0x8
    0x23b13c9: pop    rbx
    0x23b13ca: pop    r12
    0x23b13cc: pop    r14
    0x23b13ce: pop    r15
    0x23b13d0: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b13d5: mov    rbx,rax
    0x23b13d8: lea    rdi,[r12+0xb0]
    0x23b13e0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b13e5: lea    rdi,[r12+0xa0]
    0x23b13ed: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b13f2: mov    rdi,r14
    0x23b13f5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b13fa: mov    rdi,r12
    0x23b13fd: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b1402: mov    rdi,rbx
    0x23b1405: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23b1410: push   rbx
    0x23b1411: mov    rbx,rdi
    0x23b1414: call   1f33b80 <GameEffects::Requirements::CityHasGovernor::~CityHasGovernor()@plt>
    0x23b1419: mov    rdi,rbx
    0x23b141c: pop    rbx
    0x23b141d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23b1360);
}

} // namespace xp2::GameEffects::Requirements
