#include "xp2/GameEffects/Requirements/PlayerHasCityOnEmergencyPlotContinent.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23bc7f0
const char * PlayerHasCityOnEmergencyPlotContinent::GetTypeName() {
    /* XP2 assembly
    0x23bc7f0: lea    rax,[rip+0xae39ed]        # 2ea01e4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xaab4>
    0x23bc7f7: ret
    */
    xp2::unimplemented(0x23bc7f0);
}

// XP2 pending 0x23bc800
void PlayerHasCityOnEmergencyPlotContinent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bc800: ret
    */
    xp2::unimplemented(0x23bc800);
}

// XP2 pending 0x23bc8c0
// XP2 pending 0x23bc920
PlayerHasCityOnEmergencyPlotContinent::~PlayerHasCityOnEmergencyPlotContinent() {
    /* XP2 assembly
    0x23bc8c0: push   r15
    0x23bc8c2: push   r14
    0x23bc8c4: push   rbx
    0x23bc8c5: mov    rbx,rdi
    0x23bc8c8: mov    rax,QWORD PTR [rip+0x174ea49]        # 3b0b318 <vtable for GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent+0xd79b8>
    0x23bc8cf: add    rax,0x10
    0x23bc8d3: mov    QWORD PTR [rbx],rax
    0x23bc8d6: lea    r14,[rbx+0x88]
    0x23bc8dd: mov    rdi,r14
    0x23bc8e0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bc8e5: mov    rdi,r14
    0x23bc8e8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bc8ed: mov    rdi,rbx
    0x23bc8f0: pop    rbx
    0x23bc8f1: pop    r14
    0x23bc8f3: pop    r15
    0x23bc8f5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bc8fa: mov    r15,rax
    0x23bc8fd: mov    rdi,r14
    0x23bc900: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bc905: mov    rdi,rbx
    0x23bc908: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bc90d: mov    rdi,r15
    0x23bc910: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23bc920: push   rbx
    0x23bc921: mov    rbx,rdi
    0x23bc924: call   1f2fd40 <GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent::~PlayerHasCityOnEmergencyPlotContinent()@plt>
    0x23bc929: mov    rdi,rbx
    0x23bc92c: pop    rbx
    0x23bc92d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23bc8c0);
}

} // namespace xp2::GameEffects::Requirements
