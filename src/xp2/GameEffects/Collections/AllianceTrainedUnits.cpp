#include "xp2/GameEffects/Collections/AllianceTrainedUnits.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x239abd0
// XP2 pending 0x239ac30
AllianceTrainedUnits::~AllianceTrainedUnits() {
    /* XP2 assembly
    0x239abd0: push   r15
    0x239abd2: push   r14
    0x239abd4: push   rbx
    0x239abd5: mov    rbx,rdi
    0x239abd8: mov    rax,QWORD PTR [rip+0x177ce79]        # 3b17a58 <vtable for GameEffects::Collections::AllianceTrainedUnits+0xe7008>
    0x239abdf: add    rax,0x10
    0x239abe3: mov    QWORD PTR [rbx],rax
    0x239abe6: lea    r14,[rbx+0x68]
    0x239abea: mov    rdi,r14
    0x239abed: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239abf2: mov    rdi,r14
    0x239abf5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239abfa: mov    rdi,rbx
    0x239abfd: pop    rbx
    0x239abfe: pop    r14
    0x239ac00: pop    r15
    0x239ac02: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239ac07: mov    r15,rax
    0x239ac0a: mov    rdi,r14
    0x239ac0d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239ac12: mov    rdi,rbx
    0x239ac15: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239ac1a: mov    rdi,r15
    0x239ac1d: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x239ac30: push   rbx
    0x239ac31: mov    rbx,rdi
    0x239ac34: call   1e8e250 <GameEffects::Collections::AllianceTrainedUnits::~AllianceTrainedUnits()@plt>
    0x239ac39: mov    rdi,rbx
    0x239ac3c: pop    rbx
    0x239ac3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x239abd0);
}

// XP2 pending 0x239ac60
void AllianceTrainedUnits::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x239ac60: ret
    */
    xp2::unimplemented(0x239ac60);
}

// XP2 pending 0x2564e20
AllianceTrainedUnits::AllianceTrainedUnits() {
    /* XP2 assembly
    0x2564e20: push   r14
    0x2564e22: push   rbx
    0x2564e23: push   rax
    0x2564e24: mov    rbx,rdi
    0x2564e27: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x2564e2c: mov    rax,QWORD PTR [rip+0x15b2c25]        # 3b17a58 <vtable for GameEffects::Collections::AllianceTrainedUnits+0xe7008>
    0x2564e33: add    rax,0x10
    0x2564e37: mov    QWORD PTR [rbx],rax
    0x2564e3a: mov    QWORD PTR [rbx+0x58],0x0
    0x2564e42: mov    DWORD PTR [rbx+0x60],0x0
    0x2564e49: lea    rdi,[rbx+0x68]
    0x2564e4d: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2564e52: add    rsp,0x8
    0x2564e56: pop    rbx
    0x2564e57: pop    r14
    0x2564e59: ret
    0x2564e5a: mov    r14,rax
    0x2564e5d: mov    rdi,rbx
    0x2564e60: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2564e65: mov    rdi,r14
    0x2564e68: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2564e20);
}

} // namespace xp2::GameEffects::Collections
