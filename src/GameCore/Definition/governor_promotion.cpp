#include "GameCore/Definition/governor_promotion.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2104380
const char * GovernorPromotion::GetGovernorPromotionType() const {
    /* XP2 assembly
    0x2104380: add    rdi,0x30
    0x2104384: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x2104380);
}

// XP2 pending 0x21d5d10
int32_t GovernorPromotion::GetLevel() const {
    /* XP2 assembly
    0x21d5d10: mov    eax,DWORD PTR [rdi+0x20]
    0x21d5d13: ret
    */
    ::xp2::unimplemented(0x21d5d10);
}

// XP2 pending 0x21fb940
void GovernorPromotion::SetDescription(const char * description) {
    /* XP2 assembly
    0x21fb940: add    rdi,0x28
    0x21fb944: test   rsi,rsi
    0x21fb947: je     21fb94e
    0x21fb949: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fb94e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21fb940);
}

// XP2 pending 0x21fb960
void GovernorPromotion::SetGovernorPromotionType(const char * governorPromotionType) {
    /* XP2 assembly
    0x21fb960: push   r14
    0x21fb962: push   rbx
    0x21fb963: push   rax
    0x21fb964: mov    rbx,rsi
    0x21fb967: mov    r14,rdi
    0x21fb96a: lea    rdi,[r14+0x30]
    0x21fb96e: test   rbx,rbx
    0x21fb971: je     21fb985
    0x21fb973: mov    rsi,rbx
    0x21fb976: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fb97b: mov    rdi,rbx
    0x21fb97e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fb983: jmp    21fb98c
    0x21fb985: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fb98a: xor    eax,eax
    0x21fb98c: mov    DWORD PTR [r14+0x18],eax
    0x21fb990: add    rsp,0x8
    0x21fb994: pop    rbx
    0x21fb995: pop    r14
    0x21fb997: ret
    */
    ::xp2::unimplemented(0x21fb960);
}

// XP2 pending 0x21fb9a0
void GovernorPromotion::SetName(const char * name) {
    /* XP2 assembly
    0x21fb9a0: add    rdi,0x38
    0x21fb9a4: test   rsi,rsi
    0x21fb9a7: je     21fb9ae
    0x21fb9a9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fb9ae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21fb9a0);
}

// XP2 pending 0x2236cd0
void GovernorPromotion::Construct() {
    /* XP2 assembly
    0x2236cd0: push   r15
    0x2236cd2: push   r14
    0x2236cd4: push   r12
    0x2236cd6: push   rbx
    0x2236cd7: push   rax
    0x2236cd8: mov    rbx,rdi
    0x2236cdb: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2236ce0: mov    rax,QWORD PTR [rip+0x18d12c1]        # 3b07fa8 <vtable for GameCore::Definition::GovernorPromotion+0xe2b40>
    0x2236ce7: add    rax,0x10
    0x2236ceb: mov    QWORD PTR [rbx],rax
    0x2236cee: lea    r14,[rbx+0x28]
    0x2236cf2: mov    rdi,r14
    0x2236cf5: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2236cfa: lea    r12,[rbx+0x30]
    0x2236cfe: mov    rdi,r12
    0x2236d01: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2236d06: lea    rdi,[rbx+0x38]
    0x2236d0a: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2236d0f: lea    rdi,[rbx+0x48]
    0x2236d13: call   1e16c40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Governor>::DefinitionReferenceCollection()@plt>
    0x2236d18: add    rbx,0x60
    0x2236d1c: mov    rdi,rbx
    0x2236d1f: add    rsp,0x8
    0x2236d23: pop    rbx
    0x2236d24: pop    r12
    0x2236d26: pop    r14
    0x2236d28: pop    r15
    0x2236d2a: jmp    1e7bc40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>::DefinitionReferenceCollection()@plt>
    0x2236d2f: mov    r15,rax
    0x2236d32: mov    rdi,r12
    0x2236d35: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2236d3a: jmp    2236d3f
    0x2236d3c: mov    r15,rax
    0x2236d3f: mov    rdi,r14
    0x2236d42: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2236d47: jmp    2236d4c
    0x2236d49: mov    r15,rax
    0x2236d4c: mov    rdi,rbx
    0x2236d4f: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2236d54: mov    rdi,r15
    0x2236d57: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2236cd0);
}

// XP2 pending 0x2236d60
void GovernorPromotion::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2236d60: mov    DWORD PTR [rdi+0x10],esi
    0x2236d63: ret
    */
    ::xp2::unimplemented(0x2236d60);
}

// XP2 pending 0x2236d70
void GovernorPromotion::SetIsBaseAbility(bool baseAbility) {
    /* XP2 assembly
    0x2236d70: mov    al,BYTE PTR [rdi+0x40]
    0x2236d73: and    al,0xfe
    0x2236d75: or     al,sil
    0x2236d78: mov    BYTE PTR [rdi+0x40],al
    0x2236d7b: ret
    */
    ::xp2::unimplemented(0x2236d70);
}

// XP2 pending 0x2236d80
void GovernorPromotion::SetColumn(int32_t column) {
    /* XP2 assembly
    0x2236d80: mov    DWORD PTR [rdi+0x1c],esi
    0x2236d83: ret
    */
    ::xp2::unimplemented(0x2236d80);
}

// XP2 pending 0x2236d90
void GovernorPromotion::SetLevel(int32_t level) {
    /* XP2 assembly
    0x2236d90: mov    DWORD PTR [rdi+0x20],esi
    0x2236d93: ret
    */
    ::xp2::unimplemented(0x2236d90);
}

// XP2 pending 0x227c900
// XP2 pending 0x227c950
void GovernorPromotion::Destruct() {
    /* XP2 assembly
    0x227c900: push   rbx
    0x227c901: mov    rbx,rdi
    0x227c904: mov    rax,QWORD PTR [rip+0x188b69d]        # 3b07fa8 <vtable for GameCore::Definition::GovernorPromotion+0xe2b40>
    0x227c90b: add    rax,0x10
    0x227c90f: mov    QWORD PTR [rbx],rax
    0x227c912: lea    rdi,[rbx+0x60]
    0x227c916: call   1ed7670 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>::~DefinitionReferenceCollection()@plt>
    0x227c91b: lea    rdi,[rbx+0x48]
    0x227c91f: call   1fb1330 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Governor>::~DefinitionReferenceCollection()@plt>
    0x227c924: lea    rdi,[rbx+0x38]
    0x227c928: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c92d: lea    rdi,[rbx+0x30]
    0x227c931: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c936: lea    rdi,[rbx+0x28]
    0x227c93a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c93f: mov    rdi,rbx
    0x227c942: pop    rbx
    0x227c943: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227c950: push   rbx
    0x227c951: mov    rbx,rdi
    0x227c954: call   1e74880 <GameCore::Definition::GovernorPromotion::~GovernorPromotion()@plt>
    0x227c959: mov    rdi,rbx
    0x227c95c: pop    rbx
    0x227c95d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227c900);
}

// XP2 pending 0x2294fd0
int32_t GovernorPromotion::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2294fd0: mov    eax,DWORD PTR [rdi+0x10]
    0x2294fd3: ret
    */
    ::xp2::unimplemented(0x2294fd0);
}

// XP2 pending 0x2295920
void GovernorPromotion::SetGovernorCollection(GameCore::Definition::GovernorReferenceCollection && governorCollection) {
    /* XP2 assembly
    0x2295920: add    rdi,0x48
    0x2295924: jmp    1f7dd30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Governor>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Governor>&&)@plt>
    */
    ::xp2::unimplemented(0x2295920);
}

// XP2 pending 0x22959e0
void GovernorPromotion::SetPrereqGovernorPromotions(GameCore::Definition::GovernorPromotionReferenceCollection && prereqGovernorPromotions) {
    /* XP2 assembly
    0x22959e0: add    rdi,0x60
    0x22959e4: jmp    1fb0db0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>&&)@plt>
    */
    ::xp2::unimplemented(0x22959e0);
}

// XP2 pending 0x22d5bd0
void GovernorPromotion::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22d5bd0: mov    DWORD PTR [rdi+0x14],esi
    0x22d5bd3: ret
    */
    ::xp2::unimplemented(0x22d5bd0);
}

// XP2 pending 0x231c5d0
void GovernorPromotion::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c5d0: push   r14
    0x231c5d2: push   rbx
    0x231c5d3: push   rax
    0x231c5d4: mov    r14,rsi
    0x231c5d7: mov    rbx,rdi
    0x231c5da: call   1e7e660 <GameCore::Definition::GovernorPromotion::GetTypeName() const@plt>
    0x231c5df: mov    rdi,rbx
    0x231c5e2: mov    rsi,r14
    0x231c5e5: mov    rdx,rax
    0x231c5e8: add    rsp,0x8
    0x231c5ec: pop    rbx
    0x231c5ed: pop    r14
    0x231c5ef: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231c5d0);
}

// XP2 pending 0x295d3e0
const char * GovernorPromotion::GetName() const {
    /* XP2 assembly
    0x295d3e0: add    rdi,0x38
    0x295d3e4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x295d3e0);
}

// XP2 pending 0x2dcec20
uint32_t GovernorPromotion::GetGovernorPromotionTypeHash() const {
    /* XP2 assembly
    0x2dcec20: mov    eax,DWORD PTR [rdi+0x18]
    0x2dcec23: ret
    */
    ::xp2::unimplemented(0x2dcec20);
}

} // namespace GameCore::Definition
