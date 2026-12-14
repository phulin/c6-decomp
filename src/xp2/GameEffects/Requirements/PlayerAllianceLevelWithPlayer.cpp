#include "xp2/GameEffects/Requirements/PlayerAllianceLevelWithPlayer.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b6e60
// XP2 pending 0x23b6ec0
PlayerAllianceLevelWithPlayer::~PlayerAllianceLevelWithPlayer() {
    /* XP2 assembly
    0x23b6e60: push   r15
    0x23b6e62: push   r14
    0x23b6e64: push   rbx
    0x23b6e65: mov    rbx,rdi
    0x23b6e68: mov    rax,QWORD PTR [rip+0x176a551]        # 3b213c0 <vtable for GameEffects::Requirements::PlayerAllianceLevelWithPlayer+0xee9d0>
    0x23b6e6f: add    rax,0x10
    0x23b6e73: mov    QWORD PTR [rbx],rax
    0x23b6e76: lea    r14,[rbx+0x90]
    0x23b6e7d: mov    rdi,r14
    0x23b6e80: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b6e85: mov    rdi,r14
    0x23b6e88: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b6e8d: mov    rdi,rbx
    0x23b6e90: pop    rbx
    0x23b6e91: pop    r14
    0x23b6e93: pop    r15
    0x23b6e95: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b6e9a: mov    r15,rax
    0x23b6e9d: mov    rdi,r14
    0x23b6ea0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b6ea5: mov    rdi,rbx
    0x23b6ea8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b6ead: mov    rdi,r15
    0x23b6eb0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23b6ec0: push   rbx
    0x23b6ec1: mov    rbx,rdi
    0x23b6ec4: call   1e2fab0 <GameEffects::Requirements::PlayerAllianceLevelWithPlayer::~PlayerAllianceLevelWithPlayer()@plt>
    0x23b6ec9: mov    rdi,rbx
    0x23b6ecc: pop    rbx
    0x23b6ecd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23b6e60);
}

// XP2 pending 0x23b6ee0
const char * PlayerAllianceLevelWithPlayer::GetTypeName() {
    /* XP2 assembly
    0x23b6ee0: lea    rax,[rip+0xae8f2a]        # 2e9fe11 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa6e1>
    0x23b6ee7: ret
    */
    xp2::unimplemented(0x23b6ee0);
}

// XP2 pending 0x23b6ef0
void PlayerAllianceLevelWithPlayer::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b6ef0: ret
    */
    xp2::unimplemented(0x23b6ef0);
}

} // namespace xp2::GameEffects::Requirements
