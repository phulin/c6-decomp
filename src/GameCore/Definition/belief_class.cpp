#include "GameCore/Definition/belief_class.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2179680
uint32_t BeliefClass::GetCollectionIndex() const {
    /* XP2 assembly
    0x2179680: mov    eax,DWORD PTR [rdi+0x14]
    0x2179683: ret
    */
    ::xp2::unimplemented(0x2179680);
}

// XP2 pending 0x21eb1b0
void BeliefClass::SetBeliefClassType(const char * beliefClassType) {
    /* XP2 assembly
    0x21eb1b0: push   r14
    0x21eb1b2: push   rbx
    0x21eb1b3: push   rax
    0x21eb1b4: mov    rbx,rsi
    0x21eb1b7: mov    r14,rdi
    0x21eb1ba: lea    rdi,[r14+0x28]
    0x21eb1be: test   rbx,rbx
    0x21eb1c1: je     21eb1d5
    0x21eb1c3: mov    rsi,rbx
    0x21eb1c6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21eb1cb: mov    rdi,rbx
    0x21eb1ce: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21eb1d3: jmp    21eb1dc
    0x21eb1d5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21eb1da: xor    eax,eax
    0x21eb1dc: mov    DWORD PTR [r14+0x18],eax
    0x21eb1e0: add    rsp,0x8
    0x21eb1e4: pop    rbx
    0x21eb1e5: pop    r14
    0x21eb1e7: ret
    */
    ::xp2::unimplemented(0x21eb1b0);
}

// XP2 pending 0x21eb1f0
void BeliefClass::SetName(const char * name) {
    /* XP2 assembly
    0x21eb1f0: add    rdi,0x30
    0x21eb1f4: test   rsi,rsi
    0x21eb1f7: je     21eb1fe
    0x21eb1f9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21eb1fe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21eb1f0);
}

// XP2 pending 0x22230c0
void BeliefClass::Construct() {
    /* XP2 assembly
    0x22230c0: push   r15
    0x22230c2: push   r14
    0x22230c4: push   rbx
    0x22230c5: mov    rbx,rdi
    0x22230c8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22230cd: mov    rax,QWORD PTR [rip+0x18f578c]        # 3b18860 <vtable for GameCore::Definition::BeliefClass+0xf4e78>
    0x22230d4: add    rax,0x10
    0x22230d8: mov    QWORD PTR [rbx],rax
    0x22230db: lea    r14,[rbx+0x28]
    0x22230df: mov    rdi,r14
    0x22230e2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22230e7: lea    rdi,[rbx+0x30]
    0x22230eb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22230f0: pop    rbx
    0x22230f1: pop    r14
    0x22230f3: pop    r15
    0x22230f5: ret
    0x22230f6: mov    r15,rax
    0x22230f9: mov    rdi,r14
    0x22230fc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2223101: jmp    2223106
    0x2223103: mov    r15,rax
    0x2223106: mov    rdi,rbx
    0x2223109: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222310e: mov    rdi,r15
    0x2223111: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x22230c0);
}

// XP2 pending 0x2223120
void BeliefClass::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2223120: mov    DWORD PTR [rdi+0x10],esi
    0x2223123: ret
    */
    ::xp2::unimplemented(0x2223120);
}

// XP2 pending 0x2223130
void BeliefClass::SetAdoptionOrder(int32_t adoptionOrder) {
    /* XP2 assembly
    0x2223130: mov    DWORD PTR [rdi+0x1c],esi
    0x2223133: ret
    */
    ::xp2::unimplemented(0x2223130);
}

// XP2 pending 0x2223140
void BeliefClass::SetMaxInReligion(int32_t maxInReligion) {
    /* XP2 assembly
    0x2223140: mov    DWORD PTR [rdi+0x20],esi
    0x2223143: ret
    */
    ::xp2::unimplemented(0x2223140);
}

// XP2 pending 0x2278c20
// XP2 pending 0x2278c50
void BeliefClass::Destruct() {
    /* XP2 assembly
    0x2278c20: push   rbx
    0x2278c21: mov    rbx,rdi
    0x2278c24: mov    rax,QWORD PTR [rip+0x189fc35]        # 3b18860 <vtable for GameCore::Definition::BeliefClass+0xf4e78>
    0x2278c2b: add    rax,0x10
    0x2278c2f: mov    QWORD PTR [rbx],rax
    0x2278c32: lea    rdi,[rbx+0x30]
    0x2278c36: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278c3b: lea    rdi,[rbx+0x28]
    0x2278c3f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278c44: mov    rdi,rbx
    0x2278c47: pop    rbx
    0x2278c48: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2278c50: push   rbx
    0x2278c51: mov    rbx,rdi
    0x2278c54: call   1f0d890 <GameCore::Definition::BeliefClass::~BeliefClass()@plt>
    0x2278c59: mov    rdi,rbx
    0x2278c5c: pop    rbx
    0x2278c5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2278c20);
}

// XP2 pending 0x22840f0
int32_t BeliefClass::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22840f0: mov    eax,DWORD PTR [rdi+0x10]
    0x22840f3: ret
    */
    ::xp2::unimplemented(0x22840f0);
}

// XP2 pending 0x22af090
void BeliefClass::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22af090: mov    DWORD PTR [rdi+0x14],esi
    0x22af093: ret
    */
    ::xp2::unimplemented(0x22af090);
}

// XP2 pending 0x22af5c0
uint32_t BeliefClass::GetTypeHash() const {
    /* XP2 assembly
    0x22af5c0: mov    eax,DWORD PTR [rdi+0x18]
    0x22af5c3: ret
    */
    ::xp2::unimplemented(0x22af5c0);
}

// XP2 pending 0x231aed0
void BeliefClass::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231aed0: push   r14
    0x231aed2: push   rbx
    0x231aed3: push   rax
    0x231aed4: mov    r14,rsi
    0x231aed7: mov    rbx,rdi
    0x231aeda: call   1e5b050 <GameCore::Definition::BeliefClass::GetTypeName() const@plt>
    0x231aedf: mov    rdi,rbx
    0x231aee2: mov    rsi,r14
    0x231aee5: mov    rdx,rax
    0x231aee8: add    rsp,0x8
    0x231aeec: pop    rbx
    0x231aeed: pop    r14
    0x231aeef: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231aed0);
}

// XP2 pending 0x231af00
const char * BeliefClass::GetTypeName() const {
    /* XP2 assembly
    0x231af00: add    rdi,0x28
    0x231af04: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231af00);
}

// XP2 pending 0x2a17d70
int32_t BeliefClass::GetMaxInReligion() const {
    /* XP2 assembly
    0x2a17d70: mov    eax,DWORD PTR [rdi+0x20]
    0x2a17d73: ret
    */
    ::xp2::unimplemented(0x2a17d70);
}

} // namespace GameCore::Definition
