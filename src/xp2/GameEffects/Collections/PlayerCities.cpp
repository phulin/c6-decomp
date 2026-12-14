#include "xp2/GameEffects/Collections/PlayerCities.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x239eaf0
// XP2 pending 0x239eb60
PlayerCities::~PlayerCities() {
    /* XP2 assembly
    0x239eaf0: push   r15
    0x239eaf2: push   r14
    0x239eaf4: push   rbx
    0x239eaf5: mov    r15,rdi
    0x239eaf8: mov    rax,QWORD PTR [rip+0x1776bc1]        # 3b156c0 <vtable for GameEffects::Collections::PlayerCities+0xe4490>
    0x239eaff: add    rax,0x10
    0x239eb03: mov    QWORD PTR [r15],rax
    0x239eb06: lea    r14,[r15+0x58]
    0x239eb0a: mov    rdi,r14
    0x239eb0d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239eb12: lea    rbx,[r15+0x68]
    0x239eb16: mov    rdi,rbx
    0x239eb19: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239eb1e: mov    rdi,rbx
    0x239eb21: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239eb26: mov    rdi,r14
    0x239eb29: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239eb2e: mov    rdi,r15
    0x239eb31: pop    rbx
    0x239eb32: pop    r14
    0x239eb34: pop    r15
    0x239eb36: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239eb3b: mov    rbx,rax
    0x239eb3e: lea    rdi,[r15+0x68]
    0x239eb42: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239eb47: mov    rdi,r14
    0x239eb4a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239eb4f: mov    rdi,r15
    0x239eb52: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239eb57: mov    rdi,rbx
    0x239eb5a: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x239eb60: push   rbx
    0x239eb61: mov    rbx,rdi
    0x239eb64: call   1f2eaf0 <GameEffects::Collections::PlayerCities::~PlayerCities()@plt>
    0x239eb69: mov    rdi,rbx
    0x239eb6c: pop    rbx
    0x239eb6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x239eaf0);
}

// XP2 pending 0x239eb90
void PlayerCities::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x239eb90: ret
    */
    xp2::unimplemented(0x239eb90);
}

// XP2 pending 0x256ccb0
PlayerCities::PlayerCities() {
    /* XP2 assembly
    0x256ccb0: push   r15
    0x256ccb2: push   r14
    0x256ccb4: push   rbx
    0x256ccb5: mov    rbx,rdi
    0x256ccb8: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x256ccbd: mov    rax,QWORD PTR [rip+0x15a89fc]        # 3b156c0 <vtable for GameEffects::Collections::PlayerCities+0xe4490>
    0x256ccc4: add    rax,0x10
    0x256ccc8: mov    QWORD PTR [rbx],rax
    0x256cccb: lea    r14,[rbx+0x58]
    0x256cccf: mov    rdi,r14
    0x256ccd2: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256ccd7: lea    rdi,[rbx+0x68]
    0x256ccdb: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256cce0: pop    rbx
    0x256cce1: pop    r14
    0x256cce3: pop    r15
    0x256cce5: ret
    0x256cce6: mov    r15,rax
    0x256cce9: mov    rdi,r14
    0x256ccec: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x256ccf1: jmp    256ccf6
    0x256ccf3: mov    r15,rax
    0x256ccf6: mov    rdi,rbx
    0x256ccf9: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x256ccfe: mov    rdi,r15
    0x256cd01: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x256ccb0);
}

} // namespace xp2::GameEffects::Collections
