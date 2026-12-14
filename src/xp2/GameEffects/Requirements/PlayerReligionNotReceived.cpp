#include "xp2/GameEffects/Requirements/PlayerReligionNotReceived.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23887e0
const char * PlayerReligionNotReceived::GetTypeName() {
    /* XP2 assembly
    0x23887e0: lea    rax,[rip+0xb144d2]        # 2e9ccb9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7589>
    0x23887e7: ret
    */
    xp2::unimplemented(0x23887e0);
}

// XP2 pending 0x23887f0
void PlayerReligionNotReceived::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23887f0: ret
    */
    xp2::unimplemented(0x23887f0);
}

// XP2 pending 0x2388930
// XP2 pending 0x2388990
PlayerReligionNotReceived::~PlayerReligionNotReceived() {
    /* XP2 assembly
    0x2388930: push   r15
    0x2388932: push   r14
    0x2388934: push   rbx
    0x2388935: mov    rbx,rdi
    0x2388938: mov    rax,QWORD PTR [rip+0x17971f9]        # 3b1fb38 <vtable for GameEffects::Requirements::PlayerReligionNotReceived+0xf1fa8>
    0x238893f: add    rax,0x10
    0x2388943: mov    QWORD PTR [rbx],rax
    0x2388946: lea    r14,[rbx+0x90]
    0x238894d: mov    rdi,r14
    0x2388950: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2388955: mov    rdi,r14
    0x2388958: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238895d: mov    rdi,rbx
    0x2388960: pop    rbx
    0x2388961: pop    r14
    0x2388963: pop    r15
    0x2388965: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238896a: mov    r15,rax
    0x238896d: mov    rdi,r14
    0x2388970: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2388975: mov    rdi,rbx
    0x2388978: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238897d: mov    rdi,r15
    0x2388980: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2388990: push   rbx
    0x2388991: mov    rbx,rdi
    0x2388994: call   1e70f00 <GameEffects::Requirements::PlayerReligionNotReceived::~PlayerReligionNotReceived()@plt>
    0x2388999: mov    rdi,rbx
    0x238899c: pop    rbx
    0x238899d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2388930);
}

} // namespace xp2::GameEffects::Requirements
