#include "GameCore/Definition/belief.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2179670
const GameCore::Definition::BeliefClass * Belief::GetBeliefClassTypeReference() const {
    /* XP2 assembly
    0x2179670: mov    rax,QWORD PTR [rdi+0x40]
    0x2179674: ret
    */
    ::xp2::unimplemented(0x2179670);
}

// XP2 pending 0x21eafe0
void Belief::SetBeliefClassType(const char * beliefClassType) {
    /* XP2 assembly
    0x21eafe0: push   r14
    0x21eafe2: push   rbx
    0x21eafe3: push   rax
    0x21eafe4: mov    rbx,rsi
    0x21eafe7: mov    r14,rdi
    0x21eafea: lea    rdi,[r14+0x20]
    0x21eafee: test   rbx,rbx
    0x21eaff1: je     21eb005
    0x21eaff3: mov    rsi,rbx
    0x21eaff6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21eaffb: mov    rdi,rbx
    0x21eaffe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21eb003: jmp    21eb00c
    0x21eb005: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21eb00a: xor    eax,eax
    0x21eb00c: mov    DWORD PTR [r14+0x18],eax
    0x21eb010: add    rsp,0x8
    0x21eb014: pop    rbx
    0x21eb015: pop    r14
    0x21eb017: ret
    */
    ::xp2::unimplemented(0x21eafe0);
}

// XP2 pending 0x21eb020
void Belief::SetBeliefType(const char * beliefType) {
    /* XP2 assembly
    0x21eb020: push   r14
    0x21eb022: push   rbx
    0x21eb023: push   rax
    0x21eb024: mov    rbx,rsi
    0x21eb027: mov    r14,rdi
    0x21eb02a: lea    rdi,[r14+0x28]
    0x21eb02e: test   rbx,rbx
    0x21eb031: je     21eb045
    0x21eb033: mov    rsi,rbx
    0x21eb036: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21eb03b: mov    rdi,rbx
    0x21eb03e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21eb043: jmp    21eb04c
    0x21eb045: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21eb04a: xor    eax,eax
    0x21eb04c: mov    DWORD PTR [r14+0x1c],eax
    0x21eb050: add    rsp,0x8
    0x21eb054: pop    rbx
    0x21eb055: pop    r14
    0x21eb057: ret
    */
    ::xp2::unimplemented(0x21eb020);
}

// XP2 pending 0x21eb060
void Belief::SetDescription(const char * description) {
    /* XP2 assembly
    0x21eb060: add    rdi,0x30
    0x21eb064: test   rsi,rsi
    0x21eb067: je     21eb06e
    0x21eb069: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21eb06e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21eb060);
}

// XP2 pending 0x21eb080
void Belief::SetName(const char * name) {
    /* XP2 assembly
    0x21eb080: add    rdi,0x38
    0x21eb084: test   rsi,rsi
    0x21eb087: je     21eb08e
    0x21eb089: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21eb08e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21eb080);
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

// XP2 pending 0x2222fb0
void Belief::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2222fb0: mov    DWORD PTR [rdi+0x10],esi
    0x2222fb3: ret
    */
    ::xp2::unimplemented(0x2222fb0);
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

// XP2 pending 0x2284080
int32_t Belief::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2284080: mov    eax,DWORD PTR [rdi+0x10]
    0x2284083: ret
    */
    ::xp2::unimplemented(0x2284080);
}

// XP2 pending 0x2284100
void Belief::SetBeliefClassTypeReference(const GameCore::Definition::BeliefClass * beliefClassTypeReference) {
    /* XP2 assembly
    0x2284100: mov    QWORD PTR [rdi+0x40],rsi
    0x2284104: ret
    */
    ::xp2::unimplemented(0x2284100);
}

// XP2 pending 0x22ae880
void Belief::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22ae880: mov    DWORD PTR [rdi+0x14],esi
    0x22ae883: ret
    */
    ::xp2::unimplemented(0x22ae880);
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
