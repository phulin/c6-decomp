#include "xp2/GameEffects/Collections/AllUnits.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x233f340
// XP2 pending 0x233f3b0
AllUnits::~AllUnits() {
    /* XP2 assembly
    0x233f340: push   r15
    0x233f342: push   r14
    0x233f344: push   rbx
    0x233f345: mov    r15,rdi
    0x233f348: mov    rax,QWORD PTR [rip+0x17d0679]        # 3b0f9c8 <vtable for GameEffects::Collections::AllUnits+0xe69b0>
    0x233f34f: add    rax,0x10
    0x233f353: mov    QWORD PTR [r15],rax
    0x233f356: lea    r14,[r15+0x58]
    0x233f35a: mov    rdi,r14
    0x233f35d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x233f362: lea    rbx,[r15+0x68]
    0x233f366: mov    rdi,rbx
    0x233f369: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x233f36e: mov    rdi,rbx
    0x233f371: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233f376: mov    rdi,r14
    0x233f379: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233f37e: mov    rdi,r15
    0x233f381: pop    rbx
    0x233f382: pop    r14
    0x233f384: pop    r15
    0x233f386: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x233f38b: mov    rbx,rax
    0x233f38e: lea    rdi,[r15+0x68]
    0x233f392: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233f397: mov    rdi,r14
    0x233f39a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233f39f: mov    rdi,r15
    0x233f3a2: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x233f3a7: mov    rdi,rbx
    0x233f3aa: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x233f3b0: push   rbx
    0x233f3b1: mov    rbx,rdi
    0x233f3b4: call   1ef8640 <GameEffects::Collections::AllUnits::~AllUnits()@plt>
    0x233f3b9: mov    rdi,rbx
    0x233f3bc: pop    rbx
    0x233f3bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x233f340);
}

// XP2 pending 0x233f3e0
void AllUnits::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x233f3e0: ret
    */
    xp2::unimplemented(0x233f3e0);
}

// XP2 pending 0x245b970
AllUnits::AllUnits() {
    /* XP2 assembly
    0x245b970: push   r15
    0x245b972: push   r14
    0x245b974: push   rbx
    0x245b975: mov    rbx,rdi
    0x245b978: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x245b97d: mov    rax,QWORD PTR [rip+0x16b4044]        # 3b0f9c8 <vtable for GameEffects::Collections::AllUnits+0xe69b0>
    0x245b984: add    rax,0x10
    0x245b988: mov    QWORD PTR [rbx],rax
    0x245b98b: lea    r14,[rbx+0x58]
    0x245b98f: mov    rdi,r14
    0x245b992: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x245b997: lea    rdi,[rbx+0x68]
    0x245b99b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x245b9a0: pop    rbx
    0x245b9a1: pop    r14
    0x245b9a3: pop    r15
    0x245b9a5: ret
    0x245b9a6: mov    r15,rax
    0x245b9a9: mov    rdi,r14
    0x245b9ac: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x245b9b1: jmp    245b9b6
    0x245b9b3: mov    r15,rax
    0x245b9b6: mov    rdi,rbx
    0x245b9b9: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x245b9be: mov    rdi,r15
    0x245b9c1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x245b970);
}

} // namespace xp2::GameEffects::Collections
