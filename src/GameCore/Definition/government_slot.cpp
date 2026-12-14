#include "GameCore/Definition/government_slot.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21faf30
void GovernmentSlot::SetGovernmentSlotType(const char* governmentSlotType) {
    m_GovernmentSlotType = governmentSlotType ? governmentSlotType : "";
    m_GovernmentSlotTypeHash = governmentSlotType ? c6::initialization::MakeHash(governmentSlotType) : 0;
}

// Linux XP2 RVA 0x21faf70
void GovernmentSlot::SetName(const char* name) {
    m_Name = name ? name : "";
}

// XP2 pending 0x2236350
void GovernmentSlot::Construct() {
    /* XP2 assembly
    0x2236350: push   r15
    0x2236352: push   r14
    0x2236354: push   rbx
    0x2236355: mov    rbx,rdi
    0x2236358: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223635d: mov    rax,QWORD PTR [rip+0x18d8a1c]        # 3b0ed80 <vtable for GameCore::Definition::GovernmentSlot+0xe9ad8>
    0x2236364: add    rax,0x10
    0x2236368: mov    QWORD PTR [rbx],rax
    0x223636b: lea    r14,[rbx+0x20]
    0x223636f: mov    rdi,r14
    0x2236372: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2236377: lea    rdi,[rbx+0x28]
    0x223637b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2236380: pop    rbx
    0x2236381: pop    r14
    0x2236383: pop    r15
    0x2236385: ret
    0x2236386: mov    r15,rax
    0x2236389: mov    rdi,r14
    0x223638c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2236391: jmp    2236396
    0x2236393: mov    r15,rax
    0x2236396: mov    rdi,rbx
    0x2236399: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223639e: mov    rdi,r15
    0x22363a1: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2236350);
}

// XP2 pending 0x227c600
// XP2 pending 0x227c630
void GovernmentSlot::Destruct() {
    /* XP2 assembly
    0x227c600: push   rbx
    0x227c601: mov    rbx,rdi
    0x227c604: mov    rax,QWORD PTR [rip+0x1892775]        # 3b0ed80 <vtable for GameCore::Definition::GovernmentSlot+0xe9ad8>
    0x227c60b: add    rax,0x10
    0x227c60f: mov    QWORD PTR [rbx],rax
    0x227c612: lea    rdi,[rbx+0x28]
    0x227c616: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c61b: lea    rdi,[rbx+0x20]
    0x227c61f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c624: mov    rdi,rbx
    0x227c627: pop    rbx
    0x227c628: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227c630: push   rbx
    0x227c631: mov    rbx,rdi
    0x227c634: call   1f02f40 <GameCore::Definition::GovernmentSlot::~GovernmentSlot()@plt>
    0x227c639: mov    rdi,rbx
    0x227c63c: pop    rbx
    0x227c63d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227c600);
}

// XP2 pending 0x231c430
void GovernmentSlot::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c430: push   r14
    0x231c432: push   rbx
    0x231c433: push   rax
    0x231c434: mov    r14,rsi
    0x231c437: mov    rbx,rdi
    0x231c43a: call   1f535f0 <GameCore::Definition::GovernmentSlot::GetTypeName() const@plt>
    0x231c43f: mov    rdi,rbx
    0x231c442: mov    rsi,r14
    0x231c445: mov    rdx,rax
    0x231c448: add    rsp,0x8
    0x231c44c: pop    rbx
    0x231c44d: pop    r14
    0x231c44f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231c430);
}

// Linux XP2 RVA 0x29c6000
const char* GovernmentSlot::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
