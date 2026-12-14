#include "xp2/GameEffects/Requirements/PlayerPillageLead.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23c27d0
const char * PlayerPillageLead::GetTypeName() {
    /* XP2 assembly
    0x23c27d0: lea    rax,[rip+0xadddf5]        # 2ea05cc <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xae9c>
    0x23c27d7: ret
    */
    xp2::unimplemented(0x23c27d0);
}

// XP2 pending 0x23c27e0
void PlayerPillageLead::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c27e0: ret
    */
    xp2::unimplemented(0x23c27e0);
}

// XP2 pending 0x23c2980
// XP2 pending 0x23c29e0
PlayerPillageLead::~PlayerPillageLead() {
    /* XP2 assembly
    0x23c2980: push   r15
    0x23c2982: push   r14
    0x23c2984: push   rbx
    0x23c2985: mov    rbx,rdi
    0x23c2988: mov    rax,QWORD PTR [rip+0x1748189]        # 3b0ab18 <vtable for GameEffects::Requirements::PlayerPillageLead+0xd5e38>
    0x23c298f: add    rax,0x10
    0x23c2993: mov    QWORD PTR [rbx],rax
    0x23c2996: lea    r14,[rbx+0x90]
    0x23c299d: mov    rdi,r14
    0x23c29a0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c29a5: mov    rdi,r14
    0x23c29a8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c29ad: mov    rdi,rbx
    0x23c29b0: pop    rbx
    0x23c29b1: pop    r14
    0x23c29b3: pop    r15
    0x23c29b5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c29ba: mov    r15,rax
    0x23c29bd: mov    rdi,r14
    0x23c29c0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c29c5: mov    rdi,rbx
    0x23c29c8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c29cd: mov    rdi,r15
    0x23c29d0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23c29e0: push   rbx
    0x23c29e1: mov    rbx,rdi
    0x23c29e4: call   1efa6c0 <GameEffects::Requirements::PlayerPillageLead::~PlayerPillageLead()@plt>
    0x23c29e9: mov    rdi,rbx
    0x23c29ec: pop    rbx
    0x23c29ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23c2980);
}

} // namespace xp2::GameEffects::Requirements
