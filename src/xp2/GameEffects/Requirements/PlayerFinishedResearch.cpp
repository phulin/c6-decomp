#include "xp2/GameEffects/Requirements/PlayerFinishedResearch.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x237eaa0
const char * PlayerFinishedResearch::GetTypeName() {
    /* XP2 assembly
    0x237eaa0: lea    rax,[rip+0xb1da08]        # 2e9c4af <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6d7f>
    0x237eaa7: ret
    */
    xp2::unimplemented(0x237eaa0);
}

// XP2 pending 0x237eab0
void PlayerFinishedResearch::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237eab0: ret
    */
    xp2::unimplemented(0x237eab0);
}

// XP2 pending 0x237ec80
// XP2 pending 0x237ed00
PlayerFinishedResearch::~PlayerFinishedResearch() {
    /* XP2 assembly
    0x237ec80: push   r15
    0x237ec82: push   r14
    0x237ec84: push   rbx
    0x237ec85: mov    r15,rdi
    0x237ec88: mov    rax,QWORD PTR [rip+0x17903c9]        # 3b0f058 <vtable for GameEffects::Requirements::PlayerFinishedResearch+0xe2ec8>
    0x237ec8f: add    rax,0x10
    0x237ec93: mov    QWORD PTR [r15],rax
    0x237ec96: lea    r14,[r15+0x90]
    0x237ec9d: mov    rdi,r14
    0x237eca0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237eca5: lea    rbx,[r15+0xa0]
    0x237ecac: mov    rdi,rbx
    0x237ecaf: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237ecb4: mov    rdi,rbx
    0x237ecb7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237ecbc: mov    rdi,r14
    0x237ecbf: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237ecc4: mov    rdi,r15
    0x237ecc7: pop    rbx
    0x237ecc8: pop    r14
    0x237ecca: pop    r15
    0x237eccc: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237ecd1: mov    rbx,rax
    0x237ecd4: lea    rdi,[r15+0xa0]
    0x237ecdb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237ece0: mov    rdi,r14
    0x237ece3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237ece8: mov    rdi,r15
    0x237eceb: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237ecf0: mov    rdi,rbx
    0x237ecf3: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x237ed00: push   rbx
    0x237ed01: mov    rbx,rdi
    0x237ed04: call   1f5f5f0 <GameEffects::Requirements::PlayerFinishedResearch::~PlayerFinishedResearch()@plt>
    0x237ed09: mov    rdi,rbx
    0x237ed0c: pop    rbx
    0x237ed0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x237ec80);
}

} // namespace xp2::GameEffects::Requirements
