#include "xp2/GameEffects/Collections/EmergencyDistricts.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x239c5b0
// XP2 pending 0x239c620
EmergencyDistricts::~EmergencyDistricts() {
    /* XP2 assembly
    0x239c5b0: push   r15
    0x239c5b2: push   r14
    0x239c5b4: push   rbx
    0x239c5b5: mov    r15,rdi
    0x239c5b8: mov    rax,QWORD PTR [rip+0x176d251]        # 3b09810 <vtable for GameEffects::Collections::EmergencyDistricts+0xd89d0>
    0x239c5bf: add    rax,0x10
    0x239c5c3: mov    QWORD PTR [r15],rax
    0x239c5c6: lea    r14,[r15+0x58]
    0x239c5ca: mov    rdi,r14
    0x239c5cd: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239c5d2: lea    rbx,[r15+0x68]
    0x239c5d6: mov    rdi,rbx
    0x239c5d9: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239c5de: mov    rdi,rbx
    0x239c5e1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239c5e6: mov    rdi,r14
    0x239c5e9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239c5ee: mov    rdi,r15
    0x239c5f1: pop    rbx
    0x239c5f2: pop    r14
    0x239c5f4: pop    r15
    0x239c5f6: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239c5fb: mov    rbx,rax
    0x239c5fe: lea    rdi,[r15+0x68]
    0x239c602: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239c607: mov    rdi,r14
    0x239c60a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239c60f: mov    rdi,r15
    0x239c612: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239c617: mov    rdi,rbx
    0x239c61a: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x239c620: push   rbx
    0x239c621: mov    rbx,rdi
    0x239c624: call   1e3d050 <GameEffects::Collections::EmergencyDistricts::~EmergencyDistricts()@plt>
    0x239c629: mov    rdi,rbx
    0x239c62c: pop    rbx
    0x239c62d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x239c5b0);
}

// XP2 pending 0x239c650
void EmergencyDistricts::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x239c650: ret
    */
    xp2::unimplemented(0x239c650);
}

// XP2 pending 0x2568ca0
EmergencyDistricts::EmergencyDistricts() {
    /* XP2 assembly
    0x2568ca0: push   r15
    0x2568ca2: push   r14
    0x2568ca4: push   rbx
    0x2568ca5: mov    rbx,rdi
    0x2568ca8: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x2568cad: mov    rax,QWORD PTR [rip+0x15a0b5c]        # 3b09810 <vtable for GameEffects::Collections::EmergencyDistricts+0xd89d0>
    0x2568cb4: add    rax,0x10
    0x2568cb8: mov    QWORD PTR [rbx],rax
    0x2568cbb: lea    r14,[rbx+0x58]
    0x2568cbf: mov    rdi,r14
    0x2568cc2: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2568cc7: lea    rdi,[rbx+0x68]
    0x2568ccb: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2568cd0: pop    rbx
    0x2568cd1: pop    r14
    0x2568cd3: pop    r15
    0x2568cd5: ret
    0x2568cd6: mov    r15,rax
    0x2568cd9: mov    rdi,r14
    0x2568cdc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2568ce1: jmp    2568ce6
    0x2568ce3: mov    r15,rax
    0x2568ce6: mov    rdi,rbx
    0x2568ce9: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2568cee: mov    rdi,r15
    0x2568cf1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2568ca0);
}

} // namespace xp2::GameEffects::Collections
