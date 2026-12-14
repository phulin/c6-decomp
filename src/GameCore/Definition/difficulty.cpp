#include "GameCore/Definition/difficulty.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f2280
void Difficulty::SetDifficultyType(const char* difficultyType) {
    m_DifficultyType = difficultyType ? difficultyType : "";
    m_DifficultyTypeHash = difficultyType ? c6::initialization::MakeHash(difficultyType) : 0;
}

// Linux XP2 RVA 0x21f22c0
void Difficulty::SetName(const char* name) {
    m_Name = name ? name : "";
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

// Linux XP2 RVA 0x26db250
const char* Difficulty::GetDifficultyType() const {
    return m_DifficultyType.c_str();
}

// Linux XP2 RVA 0x295c0a0
const char* Difficulty::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
