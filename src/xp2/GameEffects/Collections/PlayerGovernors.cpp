#include "xp2/GameEffects/Collections/PlayerGovernors.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x239f770
// XP2 pending 0x239f7d0
PlayerGovernors::~PlayerGovernors() {
    /* XP2 assembly
    0x239f770: push   r15
    0x239f772: push   r14
    0x239f774: push   rbx
    0x239f775: mov    rbx,rdi
    0x239f778: mov    rax,QWORD PTR [rip+0x1768689]        # 3b07e08 <vtable for GameEffects::Collections::PlayerGovernors+0xd6a28>
    0x239f77f: add    rax,0x10
    0x239f783: mov    QWORD PTR [rbx],rax
    0x239f786: lea    r14,[rbx+0x58]
    0x239f78a: mov    rdi,r14
    0x239f78d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239f792: mov    rdi,r14
    0x239f795: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239f79a: mov    rdi,rbx
    0x239f79d: pop    rbx
    0x239f79e: pop    r14
    0x239f7a0: pop    r15
    0x239f7a2: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239f7a7: mov    r15,rax
    0x239f7aa: mov    rdi,r14
    0x239f7ad: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239f7b2: mov    rdi,rbx
    0x239f7b5: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239f7ba: mov    rdi,r15
    0x239f7bd: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x239f7d0: push   rbx
    0x239f7d1: mov    rbx,rdi
    0x239f7d4: call   1e70c10 <GameEffects::Collections::PlayerGovernors::~PlayerGovernors()@plt>
    0x239f7d9: mov    rdi,rbx
    0x239f7dc: pop    rbx
    0x239f7dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x239f770);
}

// XP2 pending 0x239f800
void PlayerGovernors::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x239f800: ret
    */
    xp2::unimplemented(0x239f800);
}

// XP2 pending 0x256e7b0
PlayerGovernors::PlayerGovernors() {
    /* XP2 assembly
    0x256e7b0: push   r14
    0x256e7b2: push   rbx
    0x256e7b3: push   rax
    0x256e7b4: mov    rbx,rdi
    0x256e7b7: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x256e7bc: mov    rax,QWORD PTR [rip+0x1599645]        # 3b07e08 <vtable for GameEffects::Collections::PlayerGovernors+0xd6a28>
    0x256e7c3: add    rax,0x10
    0x256e7c7: mov    QWORD PTR [rbx],rax
    0x256e7ca: lea    rdi,[rbx+0x58]
    0x256e7ce: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256e7d3: add    rsp,0x8
    0x256e7d7: pop    rbx
    0x256e7d8: pop    r14
    0x256e7da: ret
    0x256e7db: mov    r14,rax
    0x256e7de: mov    rdi,rbx
    0x256e7e1: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x256e7e6: mov    rdi,r14
    0x256e7e9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x256e7b0);
}

} // namespace xp2::GameEffects::Collections
