#include "xp2/GameEffects/Requirements/PlayerHasDesiredLuxury.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23811b0
const char * PlayerHasDesiredLuxury::GetTypeName() {
    /* XP2 assembly
    0x23811b0: lea    rax,[rip+0xb1b532]        # 2e9c6e9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6fb9>
    0x23811b7: ret
    */
    xp2::unimplemented(0x23811b0);
}

// XP2 pending 0x23811c0
void PlayerHasDesiredLuxury::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23811c0: ret
    */
    xp2::unimplemented(0x23811c0);
}

// XP2 pending 0x2381640
// XP2 pending 0x23817b0
PlayerHasDesiredLuxury::~PlayerHasDesiredLuxury() {
    /* XP2 assembly
    0x2381640: push   rbp
    0x2381641: push   r15
    0x2381643: push   r14
    0x2381645: push   r13
    0x2381647: push   r12
    0x2381649: push   rbx
    0x238164a: sub    rsp,0x18
    0x238164e: mov    rbx,rdi
    0x2381651: mov    rax,QWORD PTR [rip+0x178a4b8]        # 3b0bb10 <vtable for GameEffects::Requirements::PlayerHasDesiredLuxury+0xdf300>
    0x2381658: add    rax,0x10
    0x238165c: mov    QWORD PTR [rbx],rax
    0x238165f: lea    rdi,[rbx+0x88]
    0x2381666: mov    QWORD PTR [rsp],rdi
    0x238166a: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238166f: lea    rdi,[rbx+0x98]
    0x2381676: mov    QWORD PTR [rsp+0x10],rdi
    0x238167b: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2381680: lea    rdi,[rbx+0xa8]
    0x2381687: mov    QWORD PTR [rsp+0x8],rdi
    0x238168c: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2381691: lea    r13,[rbx+0xb8]
    0x2381698: mov    rdi,r13
    0x238169b: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23816a0: lea    rbp,[rbx+0xc8]
    0x23816a7: mov    rdi,rbp
    0x23816aa: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23816af: lea    r14,[rbx+0xd8]
    0x23816b6: mov    rdi,r14
    0x23816b9: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23816be: lea    r15,[rbx+0xe8]
    0x23816c5: mov    rdi,r15
    0x23816c8: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23816cd: lea    r12,[rbx+0xf8]
    0x23816d4: mov    rdi,r12
    0x23816d7: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23816dc: mov    rdi,r12
    0x23816df: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23816e4: mov    rdi,r15
    0x23816e7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23816ec: mov    rdi,r14
    0x23816ef: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23816f4: mov    rdi,rbp
    0x23816f7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23816fc: mov    rdi,r13
    0x23816ff: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2381704: mov    rdi,QWORD PTR [rsp+0x8]
    0x2381709: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238170e: mov    rdi,QWORD PTR [rsp+0x10]
    0x2381713: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2381718: mov    rdi,QWORD PTR [rsp]
    0x238171c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2381721: mov    rdi,rbx
    0x2381724: add    rsp,0x18
    0x2381728: pop    rbx
    0x2381729: pop    r12
    0x238172b: pop    r13
    0x238172d: pop    r14
    0x238172f: pop    r15
    0x2381731: pop    rbp
    0x2381732: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2381737: mov    rbp,rax
    0x238173a: lea    rdi,[rbx+0xf8]
    0x2381741: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2381746: lea    rdi,[rbx+0xe8]
    0x238174d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2381752: lea    rdi,[rbx+0xd8]
    0x2381759: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238175e: lea    rdi,[rbx+0xc8]
    0x2381765: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238176a: lea    rdi,[rbx+0xb8]
    0x2381771: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2381776: lea    rdi,[rbx+0xa8]
    0x238177d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2381782: lea    rdi,[rbx+0x98]
    0x2381789: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238178e: mov    rdi,QWORD PTR [rsp]
    0x2381792: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2381797: mov    rdi,rbx
    0x238179a: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238179f: mov    rdi,rbp
    0x23817a2: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23817b0: push   rbx
    0x23817b1: mov    rbx,rdi
    0x23817b4: call   1f0ce80 <GameEffects::Requirements::PlayerHasDesiredLuxury::~PlayerHasDesiredLuxury()@plt>
    0x23817b9: mov    rdi,rbx
    0x23817bc: pop    rbx
    0x23817bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2381640);
}

} // namespace xp2::GameEffects::Requirements
