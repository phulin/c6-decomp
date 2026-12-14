#include "GameCore/Definition/scoring_category.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2217160
void ScoringCategory::SetCategoryType(const char * categoryType) {
    /* XP2 assembly
    0x2217160: push   r14
    0x2217162: push   rbx
    0x2217163: push   rax
    0x2217164: mov    rbx,rsi
    0x2217167: mov    r14,rdi
    0x221716a: lea    rdi,[r14+0x20]
    0x221716e: test   rbx,rbx
    0x2217171: je     2217185
    0x2217173: mov    rsi,rbx
    0x2217176: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221717b: mov    rdi,rbx
    0x221717e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2217183: jmp    221718c
    0x2217185: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221718a: xor    eax,eax
    0x221718c: mov    DWORD PTR [r14+0x18],eax
    0x2217190: add    rsp,0x8
    0x2217194: pop    rbx
    0x2217195: pop    r14
    0x2217197: ret
    */
    ::xp2::unimplemented(0x2217160);
}

// XP2 pending 0x22171a0
void ScoringCategory::SetName(const char * name) {
    /* XP2 assembly
    0x22171a0: add    rdi,0x28
    0x22171a4: test   rsi,rsi
    0x22171a7: je     22171ae
    0x22171a9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22171ae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x22171a0);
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

// XP2 pending 0x226dd10
void ScoringCategory::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226dd10: mov    DWORD PTR [rdi+0x10],esi
    0x226dd13: ret
    */
    ::xp2::unimplemented(0x226dd10);
}

// XP2 pending 0x226dd20
void ScoringCategory::SetMultiplier(float multiplier) {
    /* XP2 assembly
    0x226dd20: movss  DWORD PTR [rdi+0x1c],xmm0
    0x226dd25: ret
    */
    ::xp2::unimplemented(0x226dd20);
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

// XP2 pending 0x2302bf0
void ScoringCategory::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2302bf0: mov    DWORD PTR [rdi+0x14],esi
    0x2302bf3: ret
    */
    ::xp2::unimplemented(0x2302bf0);
}

// XP2 pending 0x2303120
uint32_t ScoringCategory::GetTypeHash() const {
    /* XP2 assembly
    0x2303120: mov    eax,DWORD PTR [rdi+0x18]
    0x2303123: ret
    */
    ::xp2::unimplemented(0x2303120);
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

// XP2 pending 0x231e280
const char * ScoringCategory::GetTypeName() const {
    /* XP2 assembly
    0x231e280: add    rdi,0x20
    0x231e284: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231e280);
}

// XP2 pending 0x2320b40
int32_t ScoringCategory::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2320b40: mov    eax,DWORD PTR [rdi+0x10]
    0x2320b43: ret
    */
    ::xp2::unimplemented(0x2320b40);
}

// XP2 pending 0x2320e20
void ScoringCategory::SetScoringLineItemCollection(GameCore::Definition::ScoringLineItemReferenceCollection && scoringLineItemCollection) {
    /* XP2 assembly
    0x2320e20: add    rdi,0x30
    0x2320e24: jmp    1ef8f70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ScoringLineItem>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ScoringLineItem>&&)@plt>
    */
    ::xp2::unimplemented(0x2320e20);
}

} // namespace GameCore::Definition
