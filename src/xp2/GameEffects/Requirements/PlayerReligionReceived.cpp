#include "xp2/GameEffects/Requirements/PlayerReligionReceived.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2388b50
const char * PlayerReligionReceived::GetTypeName() {
    /* XP2 assembly
    0x2388b50: lea    rax,[rip+0xb14199]        # 2e9ccf0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x75c0>
    0x2388b57: ret
    */
    xp2::unimplemented(0x2388b50);
}

// XP2 pending 0x2388b60
void PlayerReligionReceived::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2388b60: ret
    */
    xp2::unimplemented(0x2388b60);
}

// XP2 pending 0x2388c20
// XP2 pending 0x2388c80
PlayerReligionReceived::~PlayerReligionReceived() {
    /* XP2 assembly
    0x2388c20: push   r15
    0x2388c22: push   r14
    0x2388c24: push   rbx
    0x2388c25: mov    rbx,rdi
    0x2388c28: mov    rax,QWORD PTR [rip+0x1785919]        # 3b0e548 <vtable for GameEffects::Requirements::PlayerReligionReceived+0xe08e8>
    0x2388c2f: add    rax,0x10
    0x2388c33: mov    QWORD PTR [rbx],rax
    0x2388c36: lea    r14,[rbx+0x88]
    0x2388c3d: mov    rdi,r14
    0x2388c40: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2388c45: mov    rdi,r14
    0x2388c48: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2388c4d: mov    rdi,rbx
    0x2388c50: pop    rbx
    0x2388c51: pop    r14
    0x2388c53: pop    r15
    0x2388c55: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2388c5a: mov    r15,rax
    0x2388c5d: mov    rdi,r14
    0x2388c60: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2388c65: mov    rdi,rbx
    0x2388c68: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2388c6d: mov    rdi,r15
    0x2388c70: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2388c80: push   rbx
    0x2388c81: mov    rbx,rdi
    0x2388c84: call   1f0b650 <GameEffects::Requirements::PlayerReligionReceived::~PlayerReligionReceived()@plt>
    0x2388c89: mov    rdi,rbx
    0x2388c8c: pop    rbx
    0x2388c8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2388c20);
}

} // namespace xp2::GameEffects::Requirements
