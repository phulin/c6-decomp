#include "xp2/GameCore/Definition/Government_SlotCount.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fb180
void Government_SlotCount::SetGovernmentSlotType(const char * governmentSlotType) {
    /* XP2 assembly
    0x21fb180: add    rdi,0x20
    0x21fb184: test   rsi,rsi
    0x21fb187: je     21fb18e
    0x21fb189: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fb18e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21fb180);
}

// XP2 pending 0x21fb1a0
void Government_SlotCount::SetGovernmentType(const char * governmentType) {
    /* XP2 assembly
    0x21fb1a0: push   r14
    0x21fb1a2: push   rbx
    0x21fb1a3: push   rax
    0x21fb1a4: mov    rbx,rsi
    0x21fb1a7: mov    r14,rdi
    0x21fb1aa: lea    rdi,[r14+0x28]
    0x21fb1ae: test   rbx,rbx
    0x21fb1b1: je     21fb1c5
    0x21fb1b3: mov    rsi,rbx
    0x21fb1b6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fb1bb: mov    rdi,rbx
    0x21fb1be: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fb1c3: jmp    21fb1cc
    0x21fb1c5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fb1ca: xor    eax,eax
    0x21fb1cc: mov    DWORD PTR [r14+0x18],eax
    0x21fb1d0: add    rsp,0x8
    0x21fb1d4: pop    rbx
    0x21fb1d5: pop    r14
    0x21fb1d7: ret
    */
    xp2::unimplemented(0x21fb1a0);
}

// XP2 pending 0x2236570
Government_SlotCount::Government_SlotCount() {
    /* XP2 assembly
    0x2236570: push   r15
    0x2236572: push   r14
    0x2236574: push   rbx
    0x2236575: mov    rbx,rdi
    0x2236578: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223657d: mov    rax,QWORD PTR [rip+0x18d0e54]        # 3b073d8 <vtable for GameCore::Definition::Government_SlotCount+0xe20b0>
    0x2236584: add    rax,0x10
    0x2236588: mov    QWORD PTR [rbx],rax
    0x223658b: lea    r14,[rbx+0x20]
    0x223658f: mov    rdi,r14
    0x2236592: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2236597: lea    rdi,[rbx+0x28]
    0x223659b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22365a0: pop    rbx
    0x22365a1: pop    r14
    0x22365a3: pop    r15
    0x22365a5: ret
    0x22365a6: mov    r15,rax
    0x22365a9: mov    rdi,r14
    0x22365ac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22365b1: jmp    22365b6
    0x22365b3: mov    r15,rax
    0x22365b6: mov    rdi,rbx
    0x22365b9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22365be: mov    rdi,r15
    0x22365c1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2236570);
}

// XP2 pending 0x22365d0
void Government_SlotCount::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22365d0: mov    DWORD PTR [rdi+0x10],esi
    0x22365d3: ret
    */
    xp2::unimplemented(0x22365d0);
}

// XP2 pending 0x22365e0
void Government_SlotCount::SetNumSlots(int32_t numSlots) {
    /* XP2 assembly
    0x22365e0: mov    DWORD PTR [rdi+0x1c],esi
    0x22365e3: ret
    */
    xp2::unimplemented(0x22365e0);
}

// XP2 pending 0x227c6a0
// XP2 pending 0x227c6d0
Government_SlotCount::~Government_SlotCount() {
    /* XP2 assembly
    0x227c6a0: push   rbx
    0x227c6a1: mov    rbx,rdi
    0x227c6a4: mov    rax,QWORD PTR [rip+0x188ad2d]        # 3b073d8 <vtable for GameCore::Definition::Government_SlotCount+0xe20b0>
    0x227c6ab: add    rax,0x10
    0x227c6af: mov    QWORD PTR [rbx],rax
    0x227c6b2: lea    rdi,[rbx+0x28]
    0x227c6b6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c6bb: lea    rdi,[rbx+0x20]
    0x227c6bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c6c4: mov    rdi,rbx
    0x227c6c7: pop    rbx
    0x227c6c8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227c6d0: push   rbx
    0x227c6d1: mov    rbx,rdi
    0x227c6d4: call   1ee48a0 <GameCore::Definition::Government_SlotCount::~Government_SlotCount()@plt>
    0x227c6d9: mov    rdi,rbx
    0x227c6dc: pop    rbx
    0x227c6dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227c6a0);
}

// XP2 pending 0x2294a60
int32_t Government_SlotCount::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2294a60: mov    eax,DWORD PTR [rdi+0x10]
    0x2294a63: ret
    */
    xp2::unimplemented(0x2294a60);
}

// XP2 pending 0x2294e60
void Government_SlotCount::SetGovernmentReference(const GameCore::Definition::Government * governmentReference) {
    /* XP2 assembly
    0x2294e60: mov    QWORD PTR [rdi+0x30],rsi
    0x2294e64: ret
    */
    xp2::unimplemented(0x2294e60);
}

// XP2 pending 0x2294ef0
void Government_SlotCount::SetSlotReference(const GameCore::Definition::GovernmentSlot * slotReference) {
    /* XP2 assembly
    0x2294ef0: mov    QWORD PTR [rdi+0x38],rsi
    0x2294ef4: ret
    */
    xp2::unimplemented(0x2294ef0);
}

// XP2 pending 0x22d1cc0
void Government_SlotCount::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22d1cc0: mov    DWORD PTR [rdi+0x14],esi
    0x22d1cc3: ret
    */
    xp2::unimplemented(0x22d1cc0);
}

// XP2 pending 0x231c340
void Government_SlotCount::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231c340: ret
    */
    xp2::unimplemented(0x231c340);
}

} // namespace xp2::GameCore::Definition
