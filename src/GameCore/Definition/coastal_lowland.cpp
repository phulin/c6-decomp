#include "GameCore/Definition/coastal_lowland.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0270
void CoastalLowland::SetCoastalLowlandType(const char* coastalLowlandType) {
    m_CoastalLowlandType = coastalLowlandType ? coastalLowlandType : "";
    m_CoastalLowlandTypeHash = coastalLowlandType ? c6::initialization::MakeHash(coastalLowlandType) : 0;
}

// Linux XP2 RVA 0x21f02b0
void CoastalLowland::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x21f02d0
void CoastalLowland::SetFloodedEvent(const char* floodedEvent) {
    m_FloodedEvent = floodedEvent ? floodedEvent : "";
    m_FloodedEventHash = floodedEvent ? c6::initialization::MakeHash(floodedEvent) : 0;
}

// Linux XP2 RVA 0x21f0310
void CoastalLowland::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21f0330
void CoastalLowland::SetSubmergedEvent(const char* submergedEvent) {
    m_SubmergedEvent = submergedEvent ? submergedEvent : "";
    m_SubmergedEventHash = submergedEvent ? c6::initialization::MakeHash(submergedEvent) : 0;
}

// XP2 pending 0x222a860
void CoastalLowland::Construct() {
    /* XP2 assembly
    0x222a860: push   rbp
    0x222a861: push   r15
    0x222a863: push   r14
    0x222a865: push   r13
    0x222a867: push   r12
    0x222a869: push   rbx
    0x222a86a: push   rax
    0x222a86b: mov    rbx,rdi
    0x222a86e: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222a873: mov    rax,QWORD PTR [rip+0x18ecae6]        # 3b17360 <vtable for GameCore::Definition::CoastalLowland+0xf3178>
    0x222a87a: add    rax,0x10
    0x222a87e: mov    QWORD PTR [rbx],rax
    0x222a881: lea    r14,[rbx+0x28]
    0x222a885: mov    rdi,r14
    0x222a888: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222a88d: lea    r15,[rbx+0x30]
    0x222a891: mov    rdi,r15
    0x222a894: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222a899: lea    r13,[rbx+0x38]
    0x222a89d: mov    rdi,r13
    0x222a8a0: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222a8a5: lea    rbp,[rbx+0x40]
    0x222a8a9: mov    rdi,rbp
    0x222a8ac: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222a8b1: lea    rdi,[rbx+0x48]
    0x222a8b5: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222a8ba: add    rsp,0x8
    0x222a8be: pop    rbx
    0x222a8bf: pop    r12
    0x222a8c1: pop    r13
    0x222a8c3: pop    r14
    0x222a8c5: pop    r15
    0x222a8c7: pop    rbp
    0x222a8c8: ret
    0x222a8c9: mov    r12,rax
    0x222a8cc: mov    rdi,rbp
    0x222a8cf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222a8d4: jmp    222a8d9
    0x222a8d6: mov    r12,rax
    0x222a8d9: mov    rdi,r13
    0x222a8dc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222a8e1: jmp    222a8e6
    0x222a8e3: mov    r12,rax
    0x222a8e6: mov    rdi,r15
    0x222a8e9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222a8ee: jmp    222a8f3
    0x222a8f0: mov    r12,rax
    0x222a8f3: mov    rdi,r14
    0x222a8f6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222a8fb: jmp    222a900
    0x222a8fd: mov    r12,rax
    0x222a900: mov    rdi,rbx
    0x222a903: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222a908: mov    rdi,r12
    0x222a90b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x222a860);
}

// XP2 pending 0x227a140
// XP2 pending 0x227a190
void CoastalLowland::Destruct() {
    /* XP2 assembly
    0x227a140: push   rbx
    0x227a141: mov    rbx,rdi
    0x227a144: mov    rax,QWORD PTR [rip+0x189d215]        # 3b17360 <vtable for GameCore::Definition::CoastalLowland+0xf3178>
    0x227a14b: add    rax,0x10
    0x227a14f: mov    QWORD PTR [rbx],rax
    0x227a152: lea    rdi,[rbx+0x48]
    0x227a156: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a15b: lea    rdi,[rbx+0x40]
    0x227a15f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a164: lea    rdi,[rbx+0x38]
    0x227a168: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a16d: lea    rdi,[rbx+0x30]
    0x227a171: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a176: lea    rdi,[rbx+0x28]
    0x227a17a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a17f: mov    rdi,rbx
    0x227a182: pop    rbx
    0x227a183: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227a190: push   rbx
    0x227a191: mov    rbx,rdi
    0x227a194: call   1ef6d30 <GameCore::Definition::CoastalLowland::~CoastalLowland()@plt>
    0x227a199: mov    rdi,rbx
    0x227a19c: pop    rbx
    0x227a19d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227a140);
}

// XP2 pending 0x231b460
void CoastalLowland::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b460: push   r14
    0x231b462: push   rbx
    0x231b463: push   rax
    0x231b464: mov    r14,rsi
    0x231b467: mov    rbx,rdi
    0x231b46a: call   1e0e6b0 <GameCore::Definition::CoastalLowland::GetTypeName() const@plt>
    0x231b46f: mov    rdi,rbx
    0x231b472: mov    rsi,r14
    0x231b475: mov    rdx,rax
    0x231b478: add    rsp,0x8
    0x231b47c: pop    rbx
    0x231b47d: pop    r14
    0x231b47f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231b460);
}

// Linux XP2 RVA 0x231b490
const char* CoastalLowland::GetTypeName() const {
    return m_CoastalLowlandType.c_str();
}

} // namespace GameCore::Definition
