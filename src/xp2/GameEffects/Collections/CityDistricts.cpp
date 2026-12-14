#include "xp2/GameEffects/Collections/CityDistricts.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x239b280
// XP2 pending 0x239b2f0
CityDistricts::~CityDistricts() {
    /* XP2 assembly
    0x239b280: push   r15
    0x239b282: push   r14
    0x239b284: push   rbx
    0x239b285: mov    r15,rdi
    0x239b288: mov    rax,QWORD PTR [rip+0x17732c1]        # 3b0e550 <vtable for GameEffects::Collections::CityDistricts+0xdd9e0>
    0x239b28f: add    rax,0x10
    0x239b293: mov    QWORD PTR [r15],rax
    0x239b296: lea    r14,[r15+0x58]
    0x239b29a: mov    rdi,r14
    0x239b29d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239b2a2: lea    rbx,[r15+0x68]
    0x239b2a6: mov    rdi,rbx
    0x239b2a9: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239b2ae: mov    rdi,rbx
    0x239b2b1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239b2b6: mov    rdi,r14
    0x239b2b9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239b2be: mov    rdi,r15
    0x239b2c1: pop    rbx
    0x239b2c2: pop    r14
    0x239b2c4: pop    r15
    0x239b2c6: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239b2cb: mov    rbx,rax
    0x239b2ce: lea    rdi,[r15+0x68]
    0x239b2d2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239b2d7: mov    rdi,r14
    0x239b2da: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239b2df: mov    rdi,r15
    0x239b2e2: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239b2e7: mov    rdi,rbx
    0x239b2ea: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x239b2f0: push   rbx
    0x239b2f1: mov    rbx,rdi
    0x239b2f4: call   1eae940 <GameEffects::Collections::CityDistricts::~CityDistricts()@plt>
    0x239b2f9: mov    rdi,rbx
    0x239b2fc: pop    rbx
    0x239b2fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x239b280);
}

// XP2 pending 0x239b320
void CityDistricts::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x239b320: ret
    */
    xp2::unimplemented(0x239b320);
}

// XP2 pending 0x2566090
CityDistricts::CityDistricts() {
    /* XP2 assembly
    0x2566090: push   r15
    0x2566092: push   r14
    0x2566094: push   rbx
    0x2566095: mov    rbx,rdi
    0x2566098: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x256609d: mov    rax,QWORD PTR [rip+0x15a84ac]        # 3b0e550 <vtable for GameEffects::Collections::CityDistricts+0xdd9e0>
    0x25660a4: add    rax,0x10
    0x25660a8: mov    QWORD PTR [rbx],rax
    0x25660ab: lea    r14,[rbx+0x58]
    0x25660af: mov    rdi,r14
    0x25660b2: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x25660b7: lea    rdi,[rbx+0x68]
    0x25660bb: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x25660c0: pop    rbx
    0x25660c1: pop    r14
    0x25660c3: pop    r15
    0x25660c5: ret
    0x25660c6: mov    r15,rax
    0x25660c9: mov    rdi,r14
    0x25660cc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x25660d1: jmp    25660d6
    0x25660d3: mov    r15,rax
    0x25660d6: mov    rdi,rbx
    0x25660d9: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x25660de: mov    rdi,r15
    0x25660e1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2566090);
}

} // namespace xp2::GameEffects::Collections
