#include "xp2/GameEffects/Requirements/PlayerIsSuzerainBonusEnabled.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23f3c50
const char * PlayerIsSuzerainBonusEnabled::GetTypeName() {
    /* XP2 assembly
    0x23f3c50: lea    rax,[rip+0xab197c]        # 2ea55d3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfea3>
    0x23f3c57: ret
    */
    xp2::unimplemented(0x23f3c50);
}

// XP2 pending 0x23f3c60
void PlayerIsSuzerainBonusEnabled::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23f3c60: ret
    */
    xp2::unimplemented(0x23f3c60);
}

// XP2 pending 0x23f3d20
// XP2 pending 0x23f3d80
PlayerIsSuzerainBonusEnabled::~PlayerIsSuzerainBonusEnabled() {
    /* XP2 assembly
    0x23f3d20: push   r15
    0x23f3d22: push   r14
    0x23f3d24: push   rbx
    0x23f3d25: mov    rbx,rdi
    0x23f3d28: mov    rax,QWORD PTR [rip+0x171d5d1]        # 3b11300 <vtable for GameEffects::Requirements::PlayerIsSuzerainBonusEnabled+0xd9090>
    0x23f3d2f: add    rax,0x10
    0x23f3d33: mov    QWORD PTR [rbx],rax
    0x23f3d36: lea    r14,[rbx+0x88]
    0x23f3d3d: mov    rdi,r14
    0x23f3d40: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23f3d45: mov    rdi,r14
    0x23f3d48: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f3d4d: mov    rdi,rbx
    0x23f3d50: pop    rbx
    0x23f3d51: pop    r14
    0x23f3d53: pop    r15
    0x23f3d55: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f3d5a: mov    r15,rax
    0x23f3d5d: mov    rdi,r14
    0x23f3d60: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f3d65: mov    rdi,rbx
    0x23f3d68: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f3d6d: mov    rdi,r15
    0x23f3d70: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23f3d80: push   rbx
    0x23f3d81: mov    rbx,rdi
    0x23f3d84: call   1f9fb60 <GameEffects::Requirements::PlayerIsSuzerainBonusEnabled::~PlayerIsSuzerainBonusEnabled()@plt>
    0x23f3d89: mov    rdi,rbx
    0x23f3d8c: pop    rbx
    0x23f3d8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23f3d20);
}

} // namespace xp2::GameEffects::Requirements
