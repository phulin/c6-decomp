#include "xp2/GameEffects/Collections/AllCities.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x2398b60
// XP2 pending 0x2398bd0
AllCities::~AllCities() {
    /* XP2 assembly
    0x2398b60: push   r15
    0x2398b62: push   r14
    0x2398b64: push   rbx
    0x2398b65: mov    r15,rdi
    0x2398b68: mov    rax,QWORD PTR [rip+0x1777f79]        # 3b10ae8 <vtable for GameEffects::Collections::AllCities+0xe0488>
    0x2398b6f: add    rax,0x10
    0x2398b73: mov    QWORD PTR [r15],rax
    0x2398b76: lea    r14,[r15+0x58]
    0x2398b7a: mov    rdi,r14
    0x2398b7d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2398b82: lea    rbx,[r15+0x68]
    0x2398b86: mov    rdi,rbx
    0x2398b89: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2398b8e: mov    rdi,rbx
    0x2398b91: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2398b96: mov    rdi,r14
    0x2398b99: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2398b9e: mov    rdi,r15
    0x2398ba1: pop    rbx
    0x2398ba2: pop    r14
    0x2398ba4: pop    r15
    0x2398ba6: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2398bab: mov    rbx,rax
    0x2398bae: lea    rdi,[r15+0x68]
    0x2398bb2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2398bb7: mov    rdi,r14
    0x2398bba: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2398bbf: mov    rdi,r15
    0x2398bc2: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2398bc7: mov    rdi,rbx
    0x2398bca: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2398bd0: push   rbx
    0x2398bd1: mov    rbx,rdi
    0x2398bd4: call   1e9ab90 <GameEffects::Collections::AllCities::~AllCities()@plt>
    0x2398bd9: mov    rdi,rbx
    0x2398bdc: pop    rbx
    0x2398bdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2398b60);
}

// XP2 pending 0x2398c00
void AllCities::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2398c00: ret
    */
    xp2::unimplemented(0x2398c00);
}

// XP2 pending 0x2560a10
AllCities::AllCities() {
    /* XP2 assembly
    0x2560a10: push   r15
    0x2560a12: push   r14
    0x2560a14: push   rbx
    0x2560a15: mov    rbx,rdi
    0x2560a18: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x2560a1d: mov    rax,QWORD PTR [rip+0x15b00c4]        # 3b10ae8 <vtable for GameEffects::Collections::AllCities+0xe0488>
    0x2560a24: add    rax,0x10
    0x2560a28: mov    QWORD PTR [rbx],rax
    0x2560a2b: lea    r14,[rbx+0x58]
    0x2560a2f: mov    rdi,r14
    0x2560a32: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2560a37: lea    rdi,[rbx+0x68]
    0x2560a3b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2560a40: pop    rbx
    0x2560a41: pop    r14
    0x2560a43: pop    r15
    0x2560a45: ret
    0x2560a46: mov    r15,rax
    0x2560a49: mov    rdi,r14
    0x2560a4c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2560a51: jmp    2560a56
    0x2560a53: mov    r15,rax
    0x2560a56: mov    rdi,rbx
    0x2560a59: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2560a5e: mov    rdi,r15
    0x2560a61: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2560a10);
}

} // namespace xp2::GameEffects::Collections
