#include "xp2/GameEffects/Collections/EmergencyCombats.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x239c240
// XP2 pending 0x239c2b0
EmergencyCombats::~EmergencyCombats() {
    /* XP2 assembly
    0x239c240: push   r15
    0x239c242: push   r14
    0x239c244: push   rbx
    0x239c245: mov    r15,rdi
    0x239c248: mov    rax,QWORD PTR [rip+0x1772209]        # 3b0e458 <vtable for GameEffects::Collections::EmergencyCombats+0xdd6a8>
    0x239c24f: add    rax,0x10
    0x239c253: mov    QWORD PTR [r15],rax
    0x239c256: lea    r14,[r15+0x60]
    0x239c25a: mov    rdi,r14
    0x239c25d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239c262: lea    rbx,[r15+0x70]
    0x239c266: mov    rdi,rbx
    0x239c269: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239c26e: mov    rdi,rbx
    0x239c271: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239c276: mov    rdi,r14
    0x239c279: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239c27e: mov    rdi,r15
    0x239c281: pop    rbx
    0x239c282: pop    r14
    0x239c284: pop    r15
    0x239c286: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239c28b: mov    rbx,rax
    0x239c28e: lea    rdi,[r15+0x70]
    0x239c292: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239c297: mov    rdi,r14
    0x239c29a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239c29f: mov    rdi,r15
    0x239c2a2: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239c2a7: mov    rdi,rbx
    0x239c2aa: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x239c2b0: push   rbx
    0x239c2b1: mov    rbx,rdi
    0x239c2b4: call   1eb5350 <GameEffects::Collections::EmergencyCombats::~EmergencyCombats()@plt>
    0x239c2b9: mov    rdi,rbx
    0x239c2bc: pop    rbx
    0x239c2bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x239c240);
}

// XP2 pending 0x239c2e0
void EmergencyCombats::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x239c2e0: ret
    */
    xp2::unimplemented(0x239c2e0);
}

// XP2 pending 0x25683d0
EmergencyCombats::EmergencyCombats() {
    /* XP2 assembly
    0x25683d0: push   r15
    0x25683d2: push   r14
    0x25683d4: push   rbx
    0x25683d5: mov    rbx,rdi
    0x25683d8: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x25683dd: mov    rax,QWORD PTR [rip+0x15a6074]        # 3b0e458 <vtable for GameEffects::Collections::EmergencyCombats+0xdd6a8>
    0x25683e4: add    rax,0x10
    0x25683e8: mov    QWORD PTR [rbx],rax
    0x25683eb: lea    r14,[rbx+0x60]
    0x25683ef: mov    rdi,r14
    0x25683f2: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x25683f7: lea    rdi,[rbx+0x70]
    0x25683fb: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2568400: pop    rbx
    0x2568401: pop    r14
    0x2568403: pop    r15
    0x2568405: ret
    0x2568406: mov    r15,rax
    0x2568409: mov    rdi,r14
    0x256840c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2568411: jmp    2568416
    0x2568413: mov    r15,rax
    0x2568416: mov    rdi,rbx
    0x2568419: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x256841e: mov    rdi,r15
    0x2568421: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x25683d0);
}

} // namespace xp2::GameEffects::Collections
