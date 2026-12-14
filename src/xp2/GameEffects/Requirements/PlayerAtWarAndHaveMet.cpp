#include "xp2/GameEffects/Requirements/PlayerAtWarAndHaveMet.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b7390
const char * PlayerAtWarAndHaveMet::GetTypeName() {
    /* XP2 assembly
    0x23b7390: lea    rax,[rip+0xae8af4]        # 2e9fe8b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa75b>
    0x23b7397: ret
    */
    xp2::unimplemented(0x23b7390);
}

// XP2 pending 0x23b73a0
void PlayerAtWarAndHaveMet::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b73a0: ret
    */
    xp2::unimplemented(0x23b73a0);
}

// XP2 pending 0x23b7590
// XP2 pending 0x23b7640
PlayerAtWarAndHaveMet::~PlayerAtWarAndHaveMet() {
    /* XP2 assembly
    0x23b7590: push   r15
    0x23b7592: push   r14
    0x23b7594: push   r12
    0x23b7596: push   rbx
    0x23b7597: push   rax
    0x23b7598: mov    r12,rdi
    0x23b759b: mov    rax,QWORD PTR [rip+0x1752ca6]        # 3b0a248 <vtable for GameEffects::Requirements::PlayerAtWarAndHaveMet+0xd76b8>
    0x23b75a2: add    rax,0x10
    0x23b75a6: mov    QWORD PTR [r12],rax
    0x23b75aa: lea    r14,[r12+0x90]
    0x23b75b2: mov    rdi,r14
    0x23b75b5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b75ba: lea    r15,[r12+0xa0]
    0x23b75c2: mov    rdi,r15
    0x23b75c5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b75ca: lea    rbx,[r12+0xb0]
    0x23b75d2: mov    rdi,rbx
    0x23b75d5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b75da: mov    rdi,rbx
    0x23b75dd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b75e2: mov    rdi,r15
    0x23b75e5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b75ea: mov    rdi,r14
    0x23b75ed: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b75f2: mov    rdi,r12
    0x23b75f5: add    rsp,0x8
    0x23b75f9: pop    rbx
    0x23b75fa: pop    r12
    0x23b75fc: pop    r14
    0x23b75fe: pop    r15
    0x23b7600: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b7605: mov    rbx,rax
    0x23b7608: lea    rdi,[r12+0xb0]
    0x23b7610: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b7615: lea    rdi,[r12+0xa0]
    0x23b761d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b7622: mov    rdi,r14
    0x23b7625: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b762a: mov    rdi,r12
    0x23b762d: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b7632: mov    rdi,rbx
    0x23b7635: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23b7640: push   rbx
    0x23b7641: mov    rbx,rdi
    0x23b7644: call   1ea3370 <GameEffects::Requirements::PlayerAtWarAndHaveMet::~PlayerAtWarAndHaveMet()@plt>
    0x23b7649: mov    rdi,rbx
    0x23b764c: pop    rbx
    0x23b764d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23b7590);
}

} // namespace xp2::GameEffects::Requirements
