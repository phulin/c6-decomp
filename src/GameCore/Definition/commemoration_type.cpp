#include "GameCore/Definition/commemoration_type.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0590
void CommemorationType::SetCategoryDescription(const char* categoryDescription) {
    if (categoryDescription) m_CategoryDescription = categoryDescription;
    else m_CategoryDescription.reset();
}

// Linux XP2 RVA 0x21f05f0
void CommemorationType::SetCommemorationType(const char* commemorationType) {
    m_CommemorationType = commemorationType ? commemorationType : "";
    m_CommemorationTypeHash = commemorationType ? c6::initialization::MakeHash(commemorationType) : 0;
}

// Linux XP2 RVA 0x21f0630
void CommemorationType::SetDarkAgeBonusDescription(const char* darkAgeBonusDescription) {
    if (darkAgeBonusDescription) m_DarkAgeBonusDescription = darkAgeBonusDescription;
    else m_DarkAgeBonusDescription.reset();
}

// Linux XP2 RVA 0x21f0690
void CommemorationType::SetGoldenAgeBonusDescription(const char* goldenAgeBonusDescription) {
    if (goldenAgeBonusDescription) m_GoldenAgeBonusDescription = goldenAgeBonusDescription;
    else m_GoldenAgeBonusDescription.reset();
}

// Linux XP2 RVA 0x21f06f0
void CommemorationType::SetMaximumGameEra(const char* maximumGameEra) {
    if (maximumGameEra) m_MaximumGameEra = maximumGameEra;
    else m_MaximumGameEra.reset();
}

// Linux XP2 RVA 0x21f0750
void CommemorationType::SetMinimumGameEra(const char* minimumGameEra) {
    if (minimumGameEra) m_MinimumGameEra = minimumGameEra;
    else m_MinimumGameEra.reset();
}

// Linux XP2 RVA 0x21f07b0
void CommemorationType::SetNormalAgeBonusDescription(const char* normalAgeBonusDescription) {
    if (normalAgeBonusDescription) m_NormalAgeBonusDescription = normalAgeBonusDescription;
    else m_NormalAgeBonusDescription.reset();
}

// XP2 pending 0x222a990
void CommemorationType::Construct() {
    /* XP2 assembly
    0x222a990: push   rbp
    0x222a991: push   r15
    0x222a993: push   r14
    0x222a995: push   r13
    0x222a997: push   r12
    0x222a999: push   rbx
    0x222a99a: sub    rsp,0x18
    0x222a99e: mov    rbx,rdi
    0x222a9a1: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222a9a6: mov    rax,QWORD PTR [rip+0x18e1123]        # 3b0bad0 <vtable for GameCore::Definition::CommemorationType+0xe7868>
    0x222a9ad: add    rax,0x10
    0x222a9b1: mov    QWORD PTR [rbx],rax
    0x222a9b4: lea    r14,[rbx+0x20]
    0x222a9b8: mov    rdi,r14
    0x222a9bb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222a9c0: lea    rbp,[rbx+0x28]
    0x222a9c4: mov    rdi,rbp
    0x222a9c7: mov    QWORD PTR [rsp+0x10],r14
    0x222a9cc: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222a9d1: lea    r12,[rbx+0x38]
    0x222a9d5: mov    rdi,r12
    0x222a9d8: mov    QWORD PTR [rsp+0x8],rbp
    0x222a9dd: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222a9e2: lea    r15,[rbx+0x48]
    0x222a9e6: mov    rdi,r15
    0x222a9e9: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222a9ee: lea    r13,[rbx+0x58]
    0x222a9f2: mov    rdi,r13
    0x222a9f5: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222a9fa: lea    r14,[rbx+0x68]
    0x222a9fe: mov    rdi,r14
    0x222aa01: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222aa06: lea    rdi,[rbx+0x78]
    0x222aa0a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222aa0f: lea    rdi,[rbx+0x88]
    0x222aa16: call   1f94fa0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CommemorationModifiers>::DefinitionReferenceCollection()@plt>
    0x222aa1b: add    rbx,0xa0
    0x222aa22: mov    rdi,rbx
    0x222aa25: add    rsp,0x18
    0x222aa29: pop    rbx
    0x222aa2a: pop    r12
    0x222aa2c: pop    r13
    0x222aa2e: pop    r14
    0x222aa30: pop    r15
    0x222aa32: pop    rbp
    0x222aa33: jmp    1fb63f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ComplimentModifiers>::DefinitionReferenceCollection()@plt>
    0x222aa38: mov    rbp,rax
    0x222aa3b: mov    rdi,r14
    0x222aa3e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222aa43: jmp    222aa48
    0x222aa45: mov    rbp,rax
    0x222aa48: mov    rdi,r13
    0x222aa4b: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222aa50: jmp    222aa55
    0x222aa52: mov    rbp,rax
    0x222aa55: mov    rdi,r15
    0x222aa58: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222aa5d: jmp    222aa62
    0x222aa5f: mov    rbp,rax
    0x222aa62: mov    rdi,r12
    0x222aa65: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222aa6a: jmp    222aa6f
    0x222aa6c: mov    rbp,rax
    0x222aa6f: mov    rdi,QWORD PTR [rsp+0x8]
    0x222aa74: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222aa79: mov    rdi,QWORD PTR [rsp+0x10]
    0x222aa7e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222aa83: mov    rdi,rbx
    0x222aa86: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222aa8b: mov    rdi,rbp
    0x222aa8e: call   1f76d40 <_Unwind_Resume@plt>
    0x222aa93: mov    rbp,rax
    0x222aa96: jmp    222aa79
    0x222aa98: mov    rbp,rax
    0x222aa9b: jmp    222aa83
    */
    ::xp2::unimplemented(0x222a990);
}

// XP2 pending 0x227a220
// XP2 pending 0x227a2a0
void CommemorationType::Destruct() {
    /* XP2 assembly
    0x227a220: push   rbx
    0x227a221: mov    rbx,rdi
    0x227a224: mov    rax,QWORD PTR [rip+0x18918a5]        # 3b0bad0 <vtable for GameCore::Definition::CommemorationType+0xe7868>
    0x227a22b: add    rax,0x10
    0x227a22f: mov    QWORD PTR [rbx],rax
    0x227a232: lea    rdi,[rbx+0xa0]
    0x227a239: call   1e715e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ComplimentModifiers>::~DefinitionReferenceCollection()@plt>
    0x227a23e: lea    rdi,[rbx+0x88]
    0x227a245: call   1faa910 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CommemorationModifiers>::~DefinitionReferenceCollection()@plt>
    0x227a24a: lea    rdi,[rbx+0x78]
    0x227a24e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a253: lea    rdi,[rbx+0x68]
    0x227a257: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a25c: lea    rdi,[rbx+0x58]
    0x227a260: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a265: lea    rdi,[rbx+0x48]
    0x227a269: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a26e: lea    rdi,[rbx+0x38]
    0x227a272: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a277: lea    rdi,[rbx+0x28]
    0x227a27b: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a280: lea    rdi,[rbx+0x20]
    0x227a284: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a289: mov    rdi,rbx
    0x227a28c: pop    rbx
    0x227a28d: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227a2a0: push   rbx
    0x227a2a1: mov    rbx,rdi
    0x227a2a4: call   1ef5da0 <GameCore::Definition::CommemorationType::~CommemorationType()@plt>
    0x227a2a9: mov    rdi,rbx
    0x227a2ac: pop    rbx
    0x227a2ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227a220);
}

// XP2 pending 0x231b4d0
void CommemorationType::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b4d0: push   r14
    0x231b4d2: push   rbx
    0x231b4d3: push   rax
    0x231b4d4: mov    r14,rsi
    0x231b4d7: mov    rbx,rdi
    0x231b4da: call   1f11cf0 <GameCore::Definition::CommemorationType::GetTypeName() const@plt>
    0x231b4df: mov    rdi,rbx
    0x231b4e2: mov    rsi,r14
    0x231b4e5: mov    rdx,rax
    0x231b4e8: add    rsp,0x8
    0x231b4ec: pop    rbx
    0x231b4ed: pop    r14
    0x231b4ef: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231b4d0);
}

// Linux XP2 RVA 0x231b500
const char* CommemorationType::GetTypeName() const {
    return m_CommemorationType.c_str();
}

} // namespace GameCore::Definition
