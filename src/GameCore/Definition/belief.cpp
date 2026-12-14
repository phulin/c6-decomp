#include "GameCore/Definition/belief.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eafe0
void Belief::SetBeliefClassType(const char* beliefClassType) {
    m_BeliefClassType = beliefClassType ? beliefClassType : "";
    m_BeliefClassTypeHash = beliefClassType ? c6::initialization::MakeHash(beliefClassType) : 0;
}

// Linux XP2 RVA 0x21eb020
void Belief::SetBeliefType(const char* beliefType) {
    m_BeliefType = beliefType ? beliefType : "";
    m_BeliefTypeHash = beliefType ? c6::initialization::MakeHash(beliefType) : 0;
}

// Linux XP2 RVA 0x21eb060
void Belief::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x21eb080
void Belief::SetName(const char* name) {
    m_Name = name ? name : "";
}

// XP2 pending 0x2222f20
void Belief::Construct() {
    /* XP2 assembly
    0x2222f20: push   r15
    0x2222f22: push   r14
    0x2222f24: push   r13
    0x2222f26: push   r12
    0x2222f28: push   rbx
    0x2222f29: mov    rbx,rdi
    0x2222f2c: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2222f31: mov    rax,QWORD PTR [rip+0x18fa0f8]        # 3b1d030 <vtable for GameCore::Definition::Belief+0xf9688>
    0x2222f38: add    rax,0x10
    0x2222f3c: mov    QWORD PTR [rbx],rax
    0x2222f3f: lea    r14,[rbx+0x20]
    0x2222f43: mov    rdi,r14
    0x2222f46: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2222f4b: lea    r15,[rbx+0x28]
    0x2222f4f: mov    rdi,r15
    0x2222f52: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2222f57: lea    r13,[rbx+0x30]
    0x2222f5b: mov    rdi,r13
    0x2222f5e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2222f63: lea    rdi,[rbx+0x38]
    0x2222f67: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2222f6c: pop    rbx
    0x2222f6d: pop    r12
    0x2222f6f: pop    r13
    0x2222f71: pop    r14
    0x2222f73: pop    r15
    0x2222f75: ret
    0x2222f76: mov    r12,rax
    0x2222f79: mov    rdi,r13
    0x2222f7c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2222f81: jmp    2222f86
    0x2222f83: mov    r12,rax
    0x2222f86: mov    rdi,r15
    0x2222f89: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2222f8e: jmp    2222f93
    0x2222f90: mov    r12,rax
    0x2222f93: mov    rdi,r14
    0x2222f96: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2222f9b: jmp    2222fa0
    0x2222f9d: mov    r12,rax
    0x2222fa0: mov    rdi,rbx
    0x2222fa3: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2222fa8: mov    rdi,r12
    0x2222fab: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2222f20);
}

// XP2 pending 0x2278bc0
// XP2 pending 0x2278c00
void Belief::Destruct() {
    /* XP2 assembly
    0x2278bc0: push   rbx
    0x2278bc1: mov    rbx,rdi
    0x2278bc4: mov    rax,QWORD PTR [rip+0x18a4465]        # 3b1d030 <vtable for GameCore::Definition::Belief+0xf9688>
    0x2278bcb: add    rax,0x10
    0x2278bcf: mov    QWORD PTR [rbx],rax
    0x2278bd2: lea    rdi,[rbx+0x38]
    0x2278bd6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278bdb: lea    rdi,[rbx+0x30]
    0x2278bdf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278be4: lea    rdi,[rbx+0x28]
    0x2278be8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278bed: lea    rdi,[rbx+0x20]
    0x2278bf1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278bf6: mov    rdi,rbx
    0x2278bf9: pop    rbx
    0x2278bfa: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2278c00: push   rbx
    0x2278c01: mov    rbx,rdi
    0x2278c04: call   1e4f520 <GameCore::Definition::Belief::~Belief()@plt>
    0x2278c09: mov    rdi,rbx
    0x2278c0c: pop    rbx
    0x2278c0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2278bc0);
}

// XP2 pending 0x231ae70
void Belief::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ae70: push   r14
    0x231ae72: push   rbx
    0x231ae73: push   rax
    0x231ae74: mov    r14,rsi
    0x231ae77: mov    rbx,rdi
    0x231ae7a: call   1e730a0 <GameCore::Definition::Belief::GetTypeName() const@plt>
    0x231ae7f: mov    rdi,rbx
    0x231ae82: mov    rsi,r14
    0x231ae85: mov    rdx,rax
    0x231ae88: add    rsp,0x8
    0x231ae8c: pop    rbx
    0x231ae8d: pop    r14
    0x231ae8f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231ae70);
}

} // namespace GameCore::Definition
