#include "xp2/GameEffects/Collections/PlayerCityStateUnits.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x239ee40
// XP2 pending 0x239ef30
PlayerCityStateUnits::~PlayerCityStateUnits() {
    /* XP2 assembly
    0x239ee40: push   rbp
    0x239ee41: push   r15
    0x239ee43: push   r14
    0x239ee45: push   r13
    0x239ee47: push   r12
    0x239ee49: push   rbx
    0x239ee4a: push   rax
    0x239ee4b: mov    rbx,rdi
    0x239ee4e: mov    rax,QWORD PTR [rip+0x1767eeb]        # 3b06d40 <vtable for GameEffects::Collections::PlayerCityStateUnits+0xd5a80>
    0x239ee55: add    rax,0x10
    0x239ee59: mov    QWORD PTR [rbx],rax
    0x239ee5c: lea    r14,[rbx+0x58]
    0x239ee60: mov    rdi,r14
    0x239ee63: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239ee68: lea    r15,[rbx+0x68]
    0x239ee6c: mov    rdi,r15
    0x239ee6f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239ee74: lea    r12,[rbx+0x78]
    0x239ee78: mov    rdi,r12
    0x239ee7b: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239ee80: lea    r13,[rbx+0x88]
    0x239ee87: mov    rdi,r13
    0x239ee8a: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239ee8f: lea    rbp,[rbx+0x98]
    0x239ee96: mov    rdi,rbp
    0x239ee99: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239ee9e: mov    rdi,rbp
    0x239eea1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239eea6: mov    rdi,r13
    0x239eea9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239eeae: mov    rdi,r12
    0x239eeb1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239eeb6: mov    rdi,r15
    0x239eeb9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239eebe: mov    rdi,r14
    0x239eec1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239eec6: mov    rdi,rbx
    0x239eec9: add    rsp,0x8
    0x239eecd: pop    rbx
    0x239eece: pop    r12
    0x239eed0: pop    r13
    0x239eed2: pop    r14
    0x239eed4: pop    r15
    0x239eed6: pop    rbp
    0x239eed7: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239eedc: mov    rbp,rax
    0x239eedf: lea    rdi,[rbx+0x98]
    0x239eee6: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239eeeb: lea    rdi,[rbx+0x88]
    0x239eef2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239eef7: lea    rdi,[rbx+0x78]
    0x239eefb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239ef00: lea    rdi,[rbx+0x68]
    0x239ef04: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239ef09: mov    rdi,r14
    0x239ef0c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239ef11: mov    rdi,rbx
    0x239ef14: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239ef19: mov    rdi,rbp
    0x239ef1c: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x239ef30: push   rbx
    0x239ef31: mov    rbx,rdi
    0x239ef34: call   1e3f1e0 <GameEffects::Collections::PlayerCityStateUnits::~PlayerCityStateUnits()@plt>
    0x239ef39: mov    rdi,rbx
    0x239ef3c: pop    rbx
    0x239ef3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x239ee40);
}

// XP2 pending 0x239ef60
void PlayerCityStateUnits::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x239ef60: ret
    */
    xp2::unimplemented(0x239ef60);
}

// XP2 pending 0x256d5a0
PlayerCityStateUnits::PlayerCityStateUnits() {
    /* XP2 assembly
    0x256d5a0: push   rbp
    0x256d5a1: push   r15
    0x256d5a3: push   r14
    0x256d5a5: push   r13
    0x256d5a7: push   r12
    0x256d5a9: push   rbx
    0x256d5aa: push   rax
    0x256d5ab: mov    rbx,rdi
    0x256d5ae: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x256d5b3: mov    rax,QWORD PTR [rip+0x1599786]        # 3b06d40 <vtable for GameEffects::Collections::PlayerCityStateUnits+0xd5a80>
    0x256d5ba: add    rax,0x10
    0x256d5be: mov    QWORD PTR [rbx],rax
    0x256d5c1: lea    r14,[rbx+0x58]
    0x256d5c5: mov    rdi,r14
    0x256d5c8: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256d5cd: lea    r15,[rbx+0x68]
    0x256d5d1: mov    rdi,r15
    0x256d5d4: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256d5d9: lea    r13,[rbx+0x78]
    0x256d5dd: mov    rdi,r13
    0x256d5e0: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256d5e5: lea    rbp,[rbx+0x88]
    0x256d5ec: mov    rdi,rbp
    0x256d5ef: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256d5f4: lea    rdi,[rbx+0x98]
    0x256d5fb: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256d600: add    rsp,0x8
    0x256d604: pop    rbx
    0x256d605: pop    r12
    0x256d607: pop    r13
    0x256d609: pop    r14
    0x256d60b: pop    r15
    0x256d60d: pop    rbp
    0x256d60e: ret
    0x256d60f: mov    r12,rax
    0x256d612: mov    rdi,rbp
    0x256d615: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x256d61a: jmp    256d61f
    0x256d61c: mov    r12,rax
    0x256d61f: mov    rdi,r13
    0x256d622: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x256d627: jmp    256d62c
    0x256d629: mov    r12,rax
    0x256d62c: mov    rdi,r15
    0x256d62f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x256d634: jmp    256d639
    0x256d636: mov    r12,rax
    0x256d639: mov    rdi,r14
    0x256d63c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x256d641: jmp    256d646
    0x256d643: mov    r12,rax
    0x256d646: mov    rdi,rbx
    0x256d649: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x256d64e: mov    rdi,r12
    0x256d651: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x256d5a0);
}

} // namespace xp2::GameEffects::Collections
