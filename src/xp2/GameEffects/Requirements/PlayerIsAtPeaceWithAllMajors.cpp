#include "xp2/GameEffects/Requirements/PlayerIsAtPeaceWithAllMajors.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23bec40
const char * PlayerIsAtPeaceWithAllMajors::GetTypeName() {
    /* XP2 assembly
    0x23bec40: lea    rax,[rip+0xae1727]        # 2ea036e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xac3e>
    0x23bec47: ret
    */
    xp2::unimplemented(0x23bec40);
}

// XP2 pending 0x23bec50
void PlayerIsAtPeaceWithAllMajors::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bec50: ret
    */
    xp2::unimplemented(0x23bec50);
}

// XP2 pending 0x23bee00
// XP2 pending 0x23beeb0
PlayerIsAtPeaceWithAllMajors::~PlayerIsAtPeaceWithAllMajors() {
    /* XP2 assembly
    0x23bee00: push   r15
    0x23bee02: push   r14
    0x23bee04: push   r12
    0x23bee06: push   rbx
    0x23bee07: push   rax
    0x23bee08: mov    r12,rdi
    0x23bee0b: mov    rax,QWORD PTR [rip+0x17470de]        # 3b05ef0 <vtable for GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors+0xd1ca0>
    0x23bee12: add    rax,0x10
    0x23bee16: mov    QWORD PTR [r12],rax
    0x23bee1a: lea    r14,[r12+0x88]
    0x23bee22: mov    rdi,r14
    0x23bee25: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bee2a: lea    r15,[r12+0x98]
    0x23bee32: mov    rdi,r15
    0x23bee35: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bee3a: lea    rbx,[r12+0xa8]
    0x23bee42: mov    rdi,rbx
    0x23bee45: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bee4a: mov    rdi,rbx
    0x23bee4d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bee52: mov    rdi,r15
    0x23bee55: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bee5a: mov    rdi,r14
    0x23bee5d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bee62: mov    rdi,r12
    0x23bee65: add    rsp,0x8
    0x23bee69: pop    rbx
    0x23bee6a: pop    r12
    0x23bee6c: pop    r14
    0x23bee6e: pop    r15
    0x23bee70: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bee75: mov    rbx,rax
    0x23bee78: lea    rdi,[r12+0xa8]
    0x23bee80: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bee85: lea    rdi,[r12+0x98]
    0x23bee8d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bee92: mov    rdi,r14
    0x23bee95: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bee9a: mov    rdi,r12
    0x23bee9d: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23beea2: mov    rdi,rbx
    0x23beea5: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23beeb0: push   rbx
    0x23beeb1: mov    rbx,rdi
    0x23beeb4: call   1ea78a0 <GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors::~PlayerIsAtPeaceWithAllMajors()@plt>
    0x23beeb9: mov    rdi,rbx
    0x23beebc: pop    rbx
    0x23beebd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23bee00);
}

} // namespace xp2::GameEffects::Requirements
