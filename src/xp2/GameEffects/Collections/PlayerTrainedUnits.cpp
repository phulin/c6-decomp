#include "xp2/GameEffects/Collections/PlayerTrainedUnits.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x239fa40
// XP2 pending 0x239faa0
PlayerTrainedUnits::~PlayerTrainedUnits() {
    /* XP2 assembly
    0x239fa40: push   r15
    0x239fa42: push   r14
    0x239fa44: push   rbx
    0x239fa45: mov    rbx,rdi
    0x239fa48: mov    rax,QWORD PTR [rip+0x177c051]        # 3b1baa0 <vtable for GameEffects::Collections::PlayerTrainedUnits+0xea630>
    0x239fa4f: add    rax,0x10
    0x239fa53: mov    QWORD PTR [rbx],rax
    0x239fa56: lea    r14,[rbx+0x58]
    0x239fa5a: mov    rdi,r14
    0x239fa5d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239fa62: mov    rdi,r14
    0x239fa65: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239fa6a: mov    rdi,rbx
    0x239fa6d: pop    rbx
    0x239fa6e: pop    r14
    0x239fa70: pop    r15
    0x239fa72: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239fa77: mov    r15,rax
    0x239fa7a: mov    rdi,r14
    0x239fa7d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239fa82: mov    rdi,rbx
    0x239fa85: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239fa8a: mov    rdi,r15
    0x239fa8d: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x239faa0: push   rbx
    0x239faa1: mov    rbx,rdi
    0x239faa4: call   1f56bd0 <GameEffects::Collections::PlayerTrainedUnits::~PlayerTrainedUnits()@plt>
    0x239faa9: mov    rdi,rbx
    0x239faac: pop    rbx
    0x239faad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x239fa40);
}

// XP2 pending 0x239fad0
void PlayerTrainedUnits::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x239fad0: ret
    */
    xp2::unimplemented(0x239fad0);
}

// XP2 pending 0x256f270
PlayerTrainedUnits::PlayerTrainedUnits() {
    /* XP2 assembly
    0x256f270: push   r14
    0x256f272: push   rbx
    0x256f273: push   rax
    0x256f274: mov    rbx,rdi
    0x256f277: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x256f27c: mov    rax,QWORD PTR [rip+0x15ac81d]        # 3b1baa0 <vtable for GameEffects::Collections::PlayerTrainedUnits+0xea630>
    0x256f283: add    rax,0x10
    0x256f287: mov    QWORD PTR [rbx],rax
    0x256f28a: lea    rdi,[rbx+0x58]
    0x256f28e: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256f293: add    rsp,0x8
    0x256f297: pop    rbx
    0x256f298: pop    r14
    0x256f29a: ret
    0x256f29b: mov    r14,rax
    0x256f29e: mov    rdi,rbx
    0x256f2a1: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x256f2a6: mov    rdi,r14
    0x256f2a9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x256f270);
}

} // namespace xp2::GameEffects::Collections
