#include "xp2/GameEffects/Requirements/PlayerPeacefulOnContinent.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23c24e0
const char * PlayerPeacefulOnContinent::GetTypeName() {
    /* XP2 assembly
    0x23c24e0: lea    rax,[rip+0xade0bc]        # 2ea05a3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xae73>
    0x23c24e7: ret
    */
    xp2::unimplemented(0x23c24e0);
}

// XP2 pending 0x23c24f0
void PlayerPeacefulOnContinent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c24f0: ret
    */
    xp2::unimplemented(0x23c24f0);
}

// XP2 pending 0x23c25b0
// XP2 pending 0x23c2610
PlayerPeacefulOnContinent::~PlayerPeacefulOnContinent() {
    /* XP2 assembly
    0x23c25b0: push   r15
    0x23c25b2: push   r14
    0x23c25b4: push   rbx
    0x23c25b5: mov    rbx,rdi
    0x23c25b8: mov    rax,QWORD PTR [rip+0x175f5b1]        # 3b21b70 <vtable for GameEffects::Requirements::PlayerPeacefulOnContinent+0xecf60>
    0x23c25bf: add    rax,0x10
    0x23c25c3: mov    QWORD PTR [rbx],rax
    0x23c25c6: lea    r14,[rbx+0x88]
    0x23c25cd: mov    rdi,r14
    0x23c25d0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c25d5: mov    rdi,r14
    0x23c25d8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c25dd: mov    rdi,rbx
    0x23c25e0: pop    rbx
    0x23c25e1: pop    r14
    0x23c25e3: pop    r15
    0x23c25e5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c25ea: mov    r15,rax
    0x23c25ed: mov    rdi,r14
    0x23c25f0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c25f5: mov    rdi,rbx
    0x23c25f8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c25fd: mov    rdi,r15
    0x23c2600: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23c2610: push   rbx
    0x23c2611: mov    rbx,rdi
    0x23c2614: call   1eca310 <GameEffects::Requirements::PlayerPeacefulOnContinent::~PlayerPeacefulOnContinent()@plt>
    0x23c2619: mov    rdi,rbx
    0x23c261c: pop    rbx
    0x23c261d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23c25b0);
}

} // namespace xp2::GameEffects::Requirements
