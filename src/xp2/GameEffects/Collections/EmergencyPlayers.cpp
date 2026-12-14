#include "xp2/GameEffects/Collections/EmergencyPlayers.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x239cbc0
// XP2 pending 0x239cc30
EmergencyPlayers::~EmergencyPlayers() {
    /* XP2 assembly
    0x239cbc0: push   r15
    0x239cbc2: push   r14
    0x239cbc4: push   rbx
    0x239cbc5: mov    r15,rdi
    0x239cbc8: mov    rax,QWORD PTR [rip+0x1771851]        # 3b0e420 <vtable for GameEffects::Collections::EmergencyPlayers+0xdd550>
    0x239cbcf: add    rax,0x10
    0x239cbd3: mov    QWORD PTR [r15],rax
    0x239cbd6: lea    r14,[r15+0x68]
    0x239cbda: mov    rdi,r14
    0x239cbdd: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239cbe2: lea    rbx,[r15+0x58]
    0x239cbe6: mov    rdi,rbx
    0x239cbe9: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239cbee: mov    rdi,r14
    0x239cbf1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239cbf6: mov    rdi,rbx
    0x239cbf9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239cbfe: mov    rdi,r15
    0x239cc01: pop    rbx
    0x239cc02: pop    r14
    0x239cc04: pop    r15
    0x239cc06: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239cc0b: mov    rbx,rax
    0x239cc0e: mov    rdi,r14
    0x239cc11: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239cc16: lea    rdi,[r15+0x58]
    0x239cc1a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239cc1f: mov    rdi,r15
    0x239cc22: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239cc27: mov    rdi,rbx
    0x239cc2a: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x239cc30: push   rbx
    0x239cc31: mov    rbx,rdi
    0x239cc34: call   1f36b40 <GameEffects::Collections::EmergencyPlayers::~EmergencyPlayers()@plt>
    0x239cc39: mov    rdi,rbx
    0x239cc3c: pop    rbx
    0x239cc3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x239cbc0);
}

// XP2 pending 0x239cc60
void EmergencyPlayers::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x239cc60: ret
    */
    xp2::unimplemented(0x239cc60);
}

// XP2 pending 0x2569570
EmergencyPlayers::EmergencyPlayers() {
    /* XP2 assembly
    0x2569570: push   r15
    0x2569572: push   r14
    0x2569574: push   rbx
    0x2569575: mov    rbx,rdi
    0x2569578: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x256957d: mov    rax,QWORD PTR [rip+0x15a4e9c]        # 3b0e420 <vtable for GameEffects::Collections::EmergencyPlayers+0xdd550>
    0x2569584: add    rax,0x10
    0x2569588: mov    QWORD PTR [rbx],rax
    0x256958b: lea    r14,[rbx+0x58]
    0x256958f: mov    rdi,r14
    0x2569592: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2569597: lea    rdi,[rbx+0x68]
    0x256959b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x25695a0: pop    rbx
    0x25695a1: pop    r14
    0x25695a3: pop    r15
    0x25695a5: ret
    0x25695a6: mov    r15,rax
    0x25695a9: mov    rdi,r14
    0x25695ac: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x25695b1: jmp    25695b6
    0x25695b3: mov    r15,rax
    0x25695b6: mov    rdi,rbx
    0x25695b9: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x25695be: mov    rdi,r15
    0x25695c1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2569570);
}

} // namespace xp2::GameEffects::Collections
