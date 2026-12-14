#include "xp2/GameEffects/Requirements/PlayerAtWarWithEmergencyPlayer.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b78c0
// XP2 pending 0x23b7920
PlayerAtWarWithEmergencyPlayer::~PlayerAtWarWithEmergencyPlayer() {
    /* XP2 assembly
    0x23b78c0: push   r15
    0x23b78c2: push   r14
    0x23b78c4: push   rbx
    0x23b78c5: mov    rbx,rdi
    0x23b78c8: mov    rax,QWORD PTR [rip+0x1767579]        # 3b1ee48 <vtable for GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer+0xec1e8>
    0x23b78cf: add    rax,0x10
    0x23b78d3: mov    QWORD PTR [rbx],rax
    0x23b78d6: lea    r14,[rbx+0x88]
    0x23b78dd: mov    rdi,r14
    0x23b78e0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b78e5: mov    rdi,r14
    0x23b78e8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b78ed: mov    rdi,rbx
    0x23b78f0: pop    rbx
    0x23b78f1: pop    r14
    0x23b78f3: pop    r15
    0x23b78f5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b78fa: mov    r15,rax
    0x23b78fd: mov    rdi,r14
    0x23b7900: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b7905: mov    rdi,rbx
    0x23b7908: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b790d: mov    rdi,r15
    0x23b7910: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23b7920: push   rbx
    0x23b7921: mov    rbx,rdi
    0x23b7924: call   1fa7be0 <GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer::~PlayerAtWarWithEmergencyPlayer()@plt>
    0x23b7929: mov    rdi,rbx
    0x23b792c: pop    rbx
    0x23b792d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23b78c0);
}

// XP2 pending 0x23b7940
const char * PlayerAtWarWithEmergencyPlayer::GetTypeName() {
    /* XP2 assembly
    0x23b7940: lea    rax,[rip+0xae856a]        # 2e9feb1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa781>
    0x23b7947: ret
    */
    xp2::unimplemented(0x23b7940);
}

// XP2 pending 0x23b7950
void PlayerAtWarWithEmergencyPlayer::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b7950: ret
    */
    xp2::unimplemented(0x23b7950);
}

} // namespace xp2::GameEffects::Requirements
