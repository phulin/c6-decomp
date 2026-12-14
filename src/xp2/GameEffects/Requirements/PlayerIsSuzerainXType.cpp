#include "xp2/GameEffects/Requirements/PlayerIsSuzerainXType.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23c0b00
const char * PlayerIsSuzerainXType::GetTypeName() {
    /* XP2 assembly
    0x23c0b00: lea    rax,[rip+0xadf9c8]        # 2ea04cf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xad9f>
    0x23c0b07: ret
    */
    xp2::unimplemented(0x23c0b00);
}

// XP2 pending 0x23c0b10
void PlayerIsSuzerainXType::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c0b10: ret
    */
    xp2::unimplemented(0x23c0b10);
}

// XP2 pending 0x23c0c90
// XP2 pending 0x23c0d00
PlayerIsSuzerainXType::~PlayerIsSuzerainXType() {
    /* XP2 assembly
    0x23c0c90: push   r15
    0x23c0c92: push   r14
    0x23c0c94: push   rbx
    0x23c0c95: mov    rbx,rdi
    0x23c0c98: mov    rax,QWORD PTR [rip+0x174a7a1]        # 3b0b440 <vtable for GameEffects::Requirements::PlayerIsSuzerainXType+0xd6c40>
    0x23c0c9f: add    rax,0x10
    0x23c0ca3: mov    QWORD PTR [rbx],rax
    0x23c0ca6: lea    r14,[rbx+0x88]
    0x23c0cad: mov    rdi,r14
    0x23c0cb0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c0cb5: lea    rdi,[rbx+0x98]
    0x23c0cbc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c0cc1: mov    rdi,r14
    0x23c0cc4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c0cc9: mov    rdi,rbx
    0x23c0ccc: pop    rbx
    0x23c0ccd: pop    r14
    0x23c0ccf: pop    r15
    0x23c0cd1: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c0cd6: mov    r15,rax
    0x23c0cd9: lea    rdi,[rbx+0x98]
    0x23c0ce0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c0ce5: mov    rdi,r14
    0x23c0ce8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c0ced: mov    rdi,rbx
    0x23c0cf0: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c0cf5: mov    rdi,r15
    0x23c0cf8: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23c0d00: push   rbx
    0x23c0d01: mov    rbx,rdi
    0x23c0d04: call   1f36930 <GameEffects::Requirements::PlayerIsSuzerainXType::~PlayerIsSuzerainXType()@plt>
    0x23c0d09: mov    rdi,rbx
    0x23c0d0c: pop    rbx
    0x23c0d0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23c0c90);
}

} // namespace xp2::GameEffects::Requirements
