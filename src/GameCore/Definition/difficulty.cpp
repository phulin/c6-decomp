#include "GameCore/Definition/difficulty.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21f2280
void Difficulty::SetDifficultyType(const char * difficultyType) {
    /* XP2 assembly
    0x21f2280: push   r14
    0x21f2282: push   rbx
    0x21f2283: push   rax
    0x21f2284: mov    rbx,rsi
    0x21f2287: mov    r14,rdi
    0x21f228a: lea    rdi,[r14+0x20]
    0x21f228e: test   rbx,rbx
    0x21f2291: je     21f22a5
    0x21f2293: mov    rsi,rbx
    0x21f2296: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f229b: mov    rdi,rbx
    0x21f229e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f22a3: jmp    21f22ac
    0x21f22a5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f22aa: xor    eax,eax
    0x21f22ac: mov    DWORD PTR [r14+0x18],eax
    0x21f22b0: add    rsp,0x8
    0x21f22b4: pop    rbx
    0x21f22b5: pop    r14
    0x21f22b7: ret
    */
    ::xp2::unimplemented(0x21f2280);
}

// XP2 pending 0x21f22c0
void Difficulty::SetName(const char * name) {
    /* XP2 assembly
    0x21f22c0: add    rdi,0x28
    0x21f22c4: test   rsi,rsi
    0x21f22c7: je     21f22ce
    0x21f22c9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f22ce: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21f22c0);
}

// XP2 pending 0x222b7e0
void Difficulty::Construct() {
    /* XP2 assembly
    0x222b7e0: push   r15
    0x222b7e2: push   r14
    0x222b7e4: push   rbx
    0x222b7e5: mov    rbx,rdi
    0x222b7e8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222b7ed: mov    rax,QWORD PTR [rip+0x18f34dc]        # 3b1ecd0 <vtable for GameCore::Definition::Difficulty+0xfa828>
    0x222b7f4: add    rax,0x10
    0x222b7f8: mov    QWORD PTR [rbx],rax
    0x222b7fb: lea    r14,[rbx+0x20]
    0x222b7ff: mov    rdi,r14
    0x222b802: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222b807: lea    rdi,[rbx+0x28]
    0x222b80b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222b810: pop    rbx
    0x222b811: pop    r14
    0x222b813: pop    r15
    0x222b815: ret
    0x222b816: mov    r15,rax
    0x222b819: mov    rdi,r14
    0x222b81c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222b821: jmp    222b826
    0x222b823: mov    r15,rax
    0x222b826: mov    rdi,rbx
    0x222b829: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222b82e: mov    rdi,r15
    0x222b831: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x222b7e0);
}

// XP2 pending 0x222b840
void Difficulty::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x222b840: mov    DWORD PTR [rdi+0x10],esi
    0x222b843: ret
    */
    ::xp2::unimplemented(0x222b840);
}

// XP2 pending 0x227a5e0
// XP2 pending 0x227a610
void Difficulty::Destruct() {
    /* XP2 assembly
    0x227a5e0: push   rbx
    0x227a5e1: mov    rbx,rdi
    0x227a5e4: mov    rax,QWORD PTR [rip+0x18a46e5]        # 3b1ecd0 <vtable for GameCore::Definition::Difficulty+0xfa828>
    0x227a5eb: add    rax,0x10
    0x227a5ef: mov    QWORD PTR [rbx],rax
    0x227a5f2: lea    rdi,[rbx+0x28]
    0x227a5f6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a5fb: lea    rdi,[rbx+0x20]
    0x227a5ff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a604: mov    rdi,rbx
    0x227a607: pop    rbx
    0x227a608: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227a610: push   rbx
    0x227a611: mov    rbx,rdi
    0x227a614: call   1ec93b0 <GameCore::Definition::Difficulty::~Difficulty()@plt>
    0x227a619: mov    rdi,rbx
    0x227a61c: pop    rbx
    0x227a61d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227a5e0);
}

// XP2 pending 0x2282f50
int32_t Difficulty::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2282f50: mov    eax,DWORD PTR [rdi+0x10]
    0x2282f53: ret
    */
    ::xp2::unimplemented(0x2282f50);
}

// XP2 pending 0x22bd380
void Difficulty::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22bd380: mov    DWORD PTR [rdi+0x14],esi
    0x22bd383: ret
    */
    ::xp2::unimplemented(0x22bd380);
}

// XP2 pending 0x231b780
void Difficulty::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b780: push   r14
    0x231b782: push   rbx
    0x231b783: push   rax
    0x231b784: mov    r14,rsi
    0x231b787: mov    rbx,rdi
    0x231b78a: call   1e39930 <GameCore::Definition::Difficulty::GetTypeName() const@plt>
    0x231b78f: mov    rdi,rbx
    0x231b792: mov    rsi,r14
    0x231b795: mov    rdx,rax
    0x231b798: add    rsp,0x8
    0x231b79c: pop    rbx
    0x231b79d: pop    r14
    0x231b79f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231b780);
}

// XP2 pending 0x26db250
const char * Difficulty::GetDifficultyType() const {
    /* XP2 assembly
    0x26db250: add    rdi,0x20
    0x26db254: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x26db250);
}

// XP2 pending 0x295c0a0
const char * Difficulty::GetName() const {
    /* XP2 assembly
    0x295c0a0: add    rdi,0x28
    0x295c0a4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x295c0a0);
}

} // namespace GameCore::Definition
