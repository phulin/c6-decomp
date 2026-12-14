#include "GameCore/Definition/government_slot_count.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fb180
void Government_SlotCount::SetGovernmentSlotType(const char* governmentSlotType) {
    m_GovernmentSlotType = governmentSlotType ? governmentSlotType : "";
}

// Linux XP2 RVA 0x21fb1a0
void Government_SlotCount::SetGovernmentType(const char* governmentType) {
    m_GovernmentType = governmentType ? governmentType : "";
    m_GovernmentTypeHash = governmentType ? c6::initialization::MakeHash(governmentType) : 0;
}

// XP2 pending 0x2236570
void Government_SlotCount::Construct() {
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
    ::xp2::unimplemented(0x2236570);
}

// XP2 pending 0x227c6a0
// XP2 pending 0x227c6d0
void Government_SlotCount::Destruct() {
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
    ::xp2::unimplemented(0x227c6a0);
}

// XP2 pending 0x231c340
void Government_SlotCount::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231c340: ret
    */
    ::xp2::unimplemented(0x231c340);
}

} // namespace GameCore::Definition
