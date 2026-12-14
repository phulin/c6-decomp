#include "xp2/GameEffects/Requirements/PlayerDeclaredWar.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b9420
const char * PlayerDeclaredWar::GetTypeName() {
    /* XP2 assembly
    0x23b9420: lea    rax,[rip+0xae6bde]        # 2ea0005 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa8d5>
    0x23b9427: ret
    */
    xp2::unimplemented(0x23b9420);
}

// XP2 pending 0x23b9430
void PlayerDeclaredWar::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b9430: ret
    */
    xp2::unimplemented(0x23b9430);
}

// XP2 pending 0x23b9730
// XP2 pending 0x23b97b0
PlayerDeclaredWar::~PlayerDeclaredWar() {
    /* XP2 assembly
    0x23b9730: push   r15
    0x23b9732: push   r14
    0x23b9734: push   rbx
    0x23b9735: mov    r15,rdi
    0x23b9738: mov    rax,QWORD PTR [rip+0x174c5f9]        # 3b05d38 <vtable for GameEffects::Requirements::PlayerDeclaredWar+0xd2b28>
    0x23b973f: add    rax,0x10
    0x23b9743: mov    QWORD PTR [r15],rax
    0x23b9746: lea    r14,[r15+0x88]
    0x23b974d: mov    rdi,r14
    0x23b9750: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b9755: lea    rbx,[r15+0x98]
    0x23b975c: mov    rdi,rbx
    0x23b975f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b9764: mov    rdi,rbx
    0x23b9767: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b976c: mov    rdi,r14
    0x23b976f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b9774: mov    rdi,r15
    0x23b9777: pop    rbx
    0x23b9778: pop    r14
    0x23b977a: pop    r15
    0x23b977c: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b9781: mov    rbx,rax
    0x23b9784: lea    rdi,[r15+0x98]
    0x23b978b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b9790: mov    rdi,r14
    0x23b9793: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b9798: mov    rdi,r15
    0x23b979b: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b97a0: mov    rdi,rbx
    0x23b97a3: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23b97b0: push   rbx
    0x23b97b1: mov    rbx,rdi
    0x23b97b4: call   1e45960 <GameEffects::Requirements::PlayerDeclaredWar::~PlayerDeclaredWar()@plt>
    0x23b97b9: mov    rdi,rbx
    0x23b97bc: pop    rbx
    0x23b97bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23b9730);
}

} // namespace xp2::GameEffects::Requirements
