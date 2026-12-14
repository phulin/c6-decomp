#include "GameCore/Definition/scoring_category.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217160
void ScoringCategory::SetCategoryType(const char* categoryType) {
    m_CategoryType = categoryType ? categoryType : "";
    m_CategoryTypeHash = categoryType ? c6::initialization::MakeHash(categoryType) : 0;
}

// Linux XP2 RVA 0x22171a0
void ScoringCategory::SetName(const char* name) {
    m_Name = name ? name : "";
}

// XP2 pending 0x226dca0
void ScoringCategory::Construct() {
    /* XP2 assembly
    0x226dca0: push   r15
    0x226dca2: push   r14
    0x226dca4: push   rbx
    0x226dca5: mov    rbx,rdi
    0x226dca8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226dcad: mov    rax,QWORD PTR [rip+0x18b1dd4]        # 3b1fa88 <vtable for GameCore::Definition::ScoringCategory+0xf8560>
    0x226dcb4: add    rax,0x10
    0x226dcb8: mov    QWORD PTR [rbx],rax
    0x226dcbb: lea    r14,[rbx+0x20]
    0x226dcbf: mov    rdi,r14
    0x226dcc2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226dcc7: lea    rdi,[rbx+0x28]
    0x226dccb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226dcd0: add    rbx,0x30
    0x226dcd4: mov    rdi,rbx
    0x226dcd7: pop    rbx
    0x226dcd8: pop    r14
    0x226dcda: pop    r15
    0x226dcdc: jmp    1e5f460 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ScoringLineItem>::DefinitionReferenceCollection()@plt>
    0x226dce1: mov    r15,rax
    0x226dce4: mov    rdi,r14
    0x226dce7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226dcec: jmp    226dcf1
    0x226dcee: mov    r15,rax
    0x226dcf1: mov    rdi,rbx
    0x226dcf4: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226dcf9: mov    rdi,r15
    0x226dcfc: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x226dca0);
}

// XP2 pending 0x2280230
// XP2 pending 0x2280270
void ScoringCategory::Destruct() {
    /* XP2 assembly
    0x2280230: push   rbx
    0x2280231: mov    rbx,rdi
    0x2280234: mov    rax,QWORD PTR [rip+0x189f84d]        # 3b1fa88 <vtable for GameCore::Definition::ScoringCategory+0xf8560>
    0x228023b: add    rax,0x10
    0x228023f: mov    QWORD PTR [rbx],rax
    0x2280242: lea    rdi,[rbx+0x30]
    0x2280246: call   1e3de90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ScoringLineItem>::~DefinitionReferenceCollection()@plt>
    0x228024b: lea    rdi,[rbx+0x28]
    0x228024f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280254: lea    rdi,[rbx+0x20]
    0x2280258: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228025d: mov    rdi,rbx
    0x2280260: pop    rbx
    0x2280261: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2280270: push   rbx
    0x2280271: mov    rbx,rdi
    0x2280274: call   1ea9040 <GameCore::Definition::ScoringCategory::~ScoringCategory()@plt>
    0x2280279: mov    rdi,rbx
    0x228027c: pop    rbx
    0x228027d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2280230);
}

// XP2 pending 0x231e250
void ScoringCategory::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231e250: push   r14
    0x231e252: push   rbx
    0x231e253: push   rax
    0x231e254: mov    r14,rsi
    0x231e257: mov    rbx,rdi
    0x231e25a: call   1e2a590 <GameCore::Definition::ScoringCategory::GetTypeName() const@plt>
    0x231e25f: mov    rdi,rbx
    0x231e262: mov    rsi,r14
    0x231e265: mov    rdx,rax
    0x231e268: add    rsp,0x8
    0x231e26c: pop    rbx
    0x231e26d: pop    r14
    0x231e26f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231e250);
}

// Linux XP2 RVA 0x231e280
const char* ScoringCategory::GetTypeName() const {
    return m_CategoryType.c_str();
}

} // namespace GameCore::Definition
