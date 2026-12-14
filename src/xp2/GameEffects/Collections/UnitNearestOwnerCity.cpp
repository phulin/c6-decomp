#include "xp2/GameEffects/Collections/UnitNearestOwnerCity.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x23a0650
void UnitNearestOwnerCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a0650: ret
    */
    xp2::unimplemented(0x23a0650);
}

// XP2 pending 0x23a0660
// XP2 pending 0x23a06d0
UnitNearestOwnerCity::~UnitNearestOwnerCity() {
    /* XP2 assembly
    0x23a0660: push   r15
    0x23a0662: push   r14
    0x23a0664: push   rbx
    0x23a0665: mov    r15,rdi
    0x23a0668: mov    rax,QWORD PTR [rip+0x1769d99]        # 3b0a408 <vtable for GameEffects::Collections::UnitNearestOwnerCity+0xd8d58>
    0x23a066f: add    rax,0x10
    0x23a0673: mov    QWORD PTR [r15],rax
    0x23a0676: lea    r14,[r15+0x58]
    0x23a067a: mov    rdi,r14
    0x23a067d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23a0682: lea    rbx,[r15+0x68]
    0x23a0686: mov    rdi,rbx
    0x23a0689: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23a068e: mov    rdi,rbx
    0x23a0691: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23a0696: mov    rdi,r14
    0x23a0699: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23a069e: mov    rdi,r15
    0x23a06a1: pop    rbx
    0x23a06a2: pop    r14
    0x23a06a4: pop    r15
    0x23a06a6: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x23a06ab: mov    rbx,rax
    0x23a06ae: lea    rdi,[r15+0x68]
    0x23a06b2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23a06b7: mov    rdi,r14
    0x23a06ba: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23a06bf: mov    rdi,r15
    0x23a06c2: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x23a06c7: mov    rdi,rbx
    0x23a06ca: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23a06d0: push   rbx
    0x23a06d1: mov    rbx,rdi
    0x23a06d4: call   1f7f4a0 <GameEffects::Collections::UnitNearestOwnerCity::~UnitNearestOwnerCity()@plt>
    0x23a06d9: mov    rdi,rbx
    0x23a06dc: pop    rbx
    0x23a06dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23a0660);
}

// XP2 pending 0x2571660
UnitNearestOwnerCity::UnitNearestOwnerCity() {
    /* XP2 assembly
    0x2571660: push   r15
    0x2571662: push   r14
    0x2571664: push   rbx
    0x2571665: mov    rbx,rdi
    0x2571668: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x257166d: mov    rax,QWORD PTR [rip+0x1598d94]        # 3b0a408 <vtable for GameEffects::Collections::UnitNearestOwnerCity+0xd8d58>
    0x2571674: add    rax,0x10
    0x2571678: mov    QWORD PTR [rbx],rax
    0x257167b: lea    r14,[rbx+0x58]
    0x257167f: mov    rdi,r14
    0x2571682: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2571687: lea    rdi,[rbx+0x68]
    0x257168b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2571690: pop    rbx
    0x2571691: pop    r14
    0x2571693: pop    r15
    0x2571695: ret
    0x2571696: mov    r15,rax
    0x2571699: mov    rdi,r14
    0x257169c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x25716a1: jmp    25716a6
    0x25716a3: mov    r15,rax
    0x25716a6: mov    rdi,rbx
    0x25716a9: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x25716ae: mov    rdi,r15
    0x25716b1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2571660);
}

} // namespace xp2::GameEffects::Collections
