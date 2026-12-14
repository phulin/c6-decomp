#include "xp2/GameEffects/Collections/PlayerAlliances.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x239e0d0
// XP2 pending 0x239e140
PlayerAlliances::~PlayerAlliances() {
    /* XP2 assembly
    0x239e0d0: push   r15
    0x239e0d2: push   r14
    0x239e0d4: push   rbx
    0x239e0d5: mov    r15,rdi
    0x239e0d8: mov    rax,QWORD PTR [rip+0x177f381]        # 3b1d460 <vtable for GameEffects::Collections::PlayerAlliances+0xec3e0>
    0x239e0df: add    rax,0x10
    0x239e0e3: mov    QWORD PTR [r15],rax
    0x239e0e6: lea    r14,[r15+0x58]
    0x239e0ea: mov    rdi,r14
    0x239e0ed: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239e0f2: lea    rbx,[r15+0x68]
    0x239e0f6: mov    rdi,rbx
    0x239e0f9: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239e0fe: mov    rdi,rbx
    0x239e101: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239e106: mov    rdi,r14
    0x239e109: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239e10e: mov    rdi,r15
    0x239e111: pop    rbx
    0x239e112: pop    r14
    0x239e114: pop    r15
    0x239e116: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239e11b: mov    rbx,rax
    0x239e11e: lea    rdi,[r15+0x68]
    0x239e122: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239e127: mov    rdi,r14
    0x239e12a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239e12f: mov    rdi,r15
    0x239e132: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239e137: mov    rdi,rbx
    0x239e13a: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x239e140: push   rbx
    0x239e141: mov    rbx,rdi
    0x239e144: call   1ebbf50 <GameEffects::Collections::PlayerAlliances::~PlayerAlliances()@plt>
    0x239e149: mov    rdi,rbx
    0x239e14c: pop    rbx
    0x239e14d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x239e0d0);
}

// XP2 pending 0x239e170
void PlayerAlliances::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x239e170: ret
    */
    xp2::unimplemented(0x239e170);
}

// XP2 pending 0x256b060
PlayerAlliances::PlayerAlliances() {
    /* XP2 assembly
    0x256b060: push   r15
    0x256b062: push   r14
    0x256b064: push   rbx
    0x256b065: mov    rbx,rdi
    0x256b068: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x256b06d: mov    rax,QWORD PTR [rip+0x15b23ec]        # 3b1d460 <vtable for GameEffects::Collections::PlayerAlliances+0xec3e0>
    0x256b074: add    rax,0x10
    0x256b078: mov    QWORD PTR [rbx],rax
    0x256b07b: lea    r14,[rbx+0x58]
    0x256b07f: mov    rdi,r14
    0x256b082: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256b087: lea    rdi,[rbx+0x68]
    0x256b08b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256b090: pop    rbx
    0x256b091: pop    r14
    0x256b093: pop    r15
    0x256b095: ret
    0x256b096: mov    r15,rax
    0x256b099: mov    rdi,r14
    0x256b09c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x256b0a1: jmp    256b0a6
    0x256b0a3: mov    r15,rax
    0x256b0a6: mov    rdi,rbx
    0x256b0a9: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x256b0ae: mov    rdi,r15
    0x256b0b1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x256b060);
}

} // namespace xp2::GameEffects::Collections
