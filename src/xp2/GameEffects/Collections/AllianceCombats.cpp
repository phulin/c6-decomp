#include "xp2/GameEffects/Collections/AllianceCombats.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x2399710
// XP2 pending 0x2399780
AllianceCombats::~AllianceCombats() {
    /* XP2 assembly
    0x2399710: push   r15
    0x2399712: push   r14
    0x2399714: push   rbx
    0x2399715: mov    r15,rdi
    0x2399718: mov    rax,QWORD PTR [rip+0x177c2b1]        # 3b159d0 <vtable for GameEffects::Collections::AllianceCombats+0xe51c0>
    0x239971f: add    rax,0x10
    0x2399723: mov    QWORD PTR [r15],rax
    0x2399726: lea    r14,[r15+0x68]
    0x239972a: mov    rdi,r14
    0x239972d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2399732: lea    rbx,[r15+0x78]
    0x2399736: mov    rdi,rbx
    0x2399739: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239973e: mov    rdi,rbx
    0x2399741: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2399746: mov    rdi,r14
    0x2399749: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239974e: mov    rdi,r15
    0x2399751: pop    rbx
    0x2399752: pop    r14
    0x2399754: pop    r15
    0x2399756: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239975b: mov    rbx,rax
    0x239975e: lea    rdi,[r15+0x78]
    0x2399762: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2399767: mov    rdi,r14
    0x239976a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239976f: mov    rdi,r15
    0x2399772: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2399777: mov    rdi,rbx
    0x239977a: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2399780: push   rbx
    0x2399781: mov    rbx,rdi
    0x2399784: call   1e5bed0 <GameEffects::Collections::AllianceCombats::~AllianceCombats()@plt>
    0x2399789: mov    rdi,rbx
    0x239978c: pop    rbx
    0x239978d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2399710);
}

// XP2 pending 0x23997b0
void AllianceCombats::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23997b0: ret
    */
    xp2::unimplemented(0x23997b0);
}

// XP2 pending 0x25626c0
AllianceCombats::AllianceCombats() {
    /* XP2 assembly
    0x25626c0: push   r15
    0x25626c2: push   r14
    0x25626c4: push   rbx
    0x25626c5: mov    rbx,rdi
    0x25626c8: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x25626cd: mov    rax,QWORD PTR [rip+0x15b32fc]        # 3b159d0 <vtable for GameEffects::Collections::AllianceCombats+0xe51c0>
    0x25626d4: add    rax,0x10
    0x25626d8: mov    QWORD PTR [rbx],rax
    0x25626db: lea    r14,[rbx+0x68]
    0x25626df: mov    rdi,r14
    0x25626e2: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x25626e7: lea    rdi,[rbx+0x78]
    0x25626eb: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x25626f0: pop    rbx
    0x25626f1: pop    r14
    0x25626f3: pop    r15
    0x25626f5: ret
    0x25626f6: mov    r15,rax
    0x25626f9: mov    rdi,r14
    0x25626fc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2562701: jmp    2562706
    0x2562703: mov    r15,rax
    0x2562706: mov    rdi,rbx
    0x2562709: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x256270e: mov    rdi,r15
    0x2562711: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x25626c0);
}

} // namespace xp2::GameEffects::Collections
