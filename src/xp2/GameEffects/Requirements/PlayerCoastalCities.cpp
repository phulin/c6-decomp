#include "xp2/GameEffects/Requirements/PlayerCoastalCities.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b8490
const char * PlayerCoastalCities::GetTypeName() {
    /* XP2 assembly
    0x23b8490: lea    rax,[rip+0xae7acc]        # 2e9ff63 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa833>
    0x23b8497: ret
    */
    xp2::unimplemented(0x23b8490);
}

// XP2 pending 0x23b84a0
void PlayerCoastalCities::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b84a0: ret
    */
    xp2::unimplemented(0x23b84a0);
}

// XP2 pending 0x23b87f0
// XP2 pending 0x23b88c0
PlayerCoastalCities::~PlayerCoastalCities() {
    /* XP2 assembly
    0x23b87f0: push   r15
    0x23b87f2: push   r14
    0x23b87f4: push   r13
    0x23b87f6: push   r12
    0x23b87f8: push   rbx
    0x23b87f9: mov    r13,rdi
    0x23b87fc: mov    rax,QWORD PTR [rip+0x175af7d]        # 3b13780 <vtable for GameEffects::Requirements::PlayerCoastalCities+0xe07e0>
    0x23b8803: add    rax,0x10
    0x23b8807: mov    QWORD PTR [r13+0x0],rax
    0x23b880b: lea    r14,[r13+0x88]
    0x23b8812: mov    rdi,r14
    0x23b8815: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b881a: lea    r15,[r13+0x98]
    0x23b8821: mov    rdi,r15
    0x23b8824: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b8829: lea    r12,[r13+0xa8]
    0x23b8830: mov    rdi,r12
    0x23b8833: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b8838: lea    rbx,[r13+0xb8]
    0x23b883f: mov    rdi,rbx
    0x23b8842: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b8847: mov    rdi,rbx
    0x23b884a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b884f: mov    rdi,r12
    0x23b8852: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b8857: mov    rdi,r15
    0x23b885a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b885f: mov    rdi,r14
    0x23b8862: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b8867: mov    rdi,r13
    0x23b886a: pop    rbx
    0x23b886b: pop    r12
    0x23b886d: pop    r13
    0x23b886f: pop    r14
    0x23b8871: pop    r15
    0x23b8873: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b8878: mov    rbx,rax
    0x23b887b: lea    rdi,[r13+0xb8]
    0x23b8882: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b8887: lea    rdi,[r13+0xa8]
    0x23b888e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b8893: lea    rdi,[r13+0x98]
    0x23b889a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b889f: mov    rdi,r14
    0x23b88a2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b88a7: mov    rdi,r13
    0x23b88aa: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b88af: mov    rdi,rbx
    0x23b88b2: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23b88c0: push   rbx
    0x23b88c1: mov    rbx,rdi
    0x23b88c4: call   1f74d40 <GameEffects::Requirements::PlayerCoastalCities::~PlayerCoastalCities()@plt>
    0x23b88c9: mov    rdi,rbx
    0x23b88cc: pop    rbx
    0x23b88cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23b87f0);
}

} // namespace xp2::GameEffects::Requirements
