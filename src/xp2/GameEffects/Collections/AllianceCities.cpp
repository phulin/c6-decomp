#include "xp2/GameEffects/Collections/AllianceCities.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x2399200
// XP2 pending 0x2399270
AllianceCities::~AllianceCities() {
    /* XP2 assembly
    0x2399200: push   r15
    0x2399202: push   r14
    0x2399204: push   rbx
    0x2399205: mov    r15,rdi
    0x2399208: mov    rax,QWORD PTR [rip+0x1775759]        # 3b0e968 <vtable for GameEffects::Collections::AllianceCities+0xde1e8>
    0x239920f: add    rax,0x10
    0x2399213: mov    QWORD PTR [r15],rax
    0x2399216: lea    r14,[r15+0x58]
    0x239921a: mov    rdi,r14
    0x239921d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2399222: lea    rbx,[r15+0x68]
    0x2399226: mov    rdi,rbx
    0x2399229: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239922e: mov    rdi,rbx
    0x2399231: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2399236: mov    rdi,r14
    0x2399239: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239923e: mov    rdi,r15
    0x2399241: pop    rbx
    0x2399242: pop    r14
    0x2399244: pop    r15
    0x2399246: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239924b: mov    rbx,rax
    0x239924e: lea    rdi,[r15+0x68]
    0x2399252: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2399257: mov    rdi,r14
    0x239925a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239925f: mov    rdi,r15
    0x2399262: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2399267: mov    rdi,rbx
    0x239926a: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2399270: push   rbx
    0x2399271: mov    rbx,rdi
    0x2399274: call   1eb0c50 <GameEffects::Collections::AllianceCities::~AllianceCities()@plt>
    0x2399279: mov    rdi,rbx
    0x239927c: pop    rbx
    0x239927d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2399200);
}

// XP2 pending 0x23992a0
void AllianceCities::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23992a0: ret
    */
    xp2::unimplemented(0x23992a0);
}

// XP2 pending 0x2561dc0
AllianceCities::AllianceCities() {
    /* XP2 assembly
    0x2561dc0: push   r15
    0x2561dc2: push   r14
    0x2561dc4: push   rbx
    0x2561dc5: mov    rbx,rdi
    0x2561dc8: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x2561dcd: mov    rax,QWORD PTR [rip+0x15acb94]        # 3b0e968 <vtable for GameEffects::Collections::AllianceCities+0xde1e8>
    0x2561dd4: add    rax,0x10
    0x2561dd8: mov    QWORD PTR [rbx],rax
    0x2561ddb: lea    r14,[rbx+0x58]
    0x2561ddf: mov    rdi,r14
    0x2561de2: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2561de7: lea    rdi,[rbx+0x68]
    0x2561deb: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2561df0: pop    rbx
    0x2561df1: pop    r14
    0x2561df3: pop    r15
    0x2561df5: ret
    0x2561df6: mov    r15,rax
    0x2561df9: mov    rdi,r14
    0x2561dfc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2561e01: jmp    2561e06
    0x2561e03: mov    r15,rax
    0x2561e06: mov    rdi,rbx
    0x2561e09: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2561e0e: mov    rdi,r15
    0x2561e11: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2561dc0);
}

} // namespace xp2::GameEffects::Collections
