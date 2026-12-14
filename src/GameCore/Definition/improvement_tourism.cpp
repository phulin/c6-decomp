#include "GameCore/Definition/improvement_tourism.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21d5e70
int32_t Improvement_Tourism::GetScalingFactor() const {
    /* XP2 assembly
    0x21d5e70: mov    eax,DWORD PTR [rdi+0x20]
    0x21d5e73: ret
    */
    ::xp2::unimplemented(0x21d5e70);
}

// XP2 pending 0x21d6290
const GameCore::Definition::Improvement * Improvement_Tourism::GetImprovementReference() const {
    /* XP2 assembly
    0x21d6290: mov    rax,QWORD PTR [rdi+0x58]
    0x21d6294: ret
    */
    ::xp2::unimplemented(0x21d6290);
}

// XP2 pending 0x2200270
void Improvement_Tourism::SetImprovementType(const char * improvementType) {
    /* XP2 assembly
    0x2200270: push   r14
    0x2200272: push   rbx
    0x2200273: push   rax
    0x2200274: mov    rbx,rsi
    0x2200277: mov    r14,rdi
    0x220027a: lea    rdi,[r14+0x28]
    0x220027e: test   rbx,rbx
    0x2200281: je     2200295
    0x2200283: mov    rsi,rbx
    0x2200286: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220028b: mov    rdi,rbx
    0x220028e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2200293: jmp    220029c
    0x2200295: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220029a: xor    eax,eax
    0x220029c: mov    DWORD PTR [r14+0x18],eax
    0x22002a0: add    rsp,0x8
    0x22002a4: pop    rbx
    0x22002a5: pop    r14
    0x22002a7: ret
    */
    ::xp2::unimplemented(0x2200270);
}

// XP2 pending 0x22002b0
void Improvement_Tourism::SetPrereqCivic(const char * prereqCivic) {
    /* XP2 assembly
    0x22002b0: push   r14
    0x22002b2: push   rbx
    0x22002b3: push   rax
    0x22002b4: mov    rbx,rdi
    0x22002b7: test   rsi,rsi
    0x22002ba: je     22002e6
    0x22002bc: mov    r14,rsp
    0x22002bf: mov    rdi,r14
    0x22002c2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x22002c7: add    rbx,0x38
    0x22002cb: mov    rdi,rbx
    0x22002ce: mov    rsi,r14
    0x22002d1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x22002d6: mov    rdi,rsp
    0x22002d9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22002de: add    rsp,0x8
    0x22002e2: pop    rbx
    0x22002e3: pop    r14
    0x22002e5: ret
    0x22002e6: add    rbx,0x38
    0x22002ea: mov    rdi,rbx
    0x22002ed: add    rsp,0x8
    0x22002f1: pop    rbx
    0x22002f2: pop    r14
    0x22002f4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x22002f9: mov    rbx,rax
    0x22002fc: mov    rdi,rsp
    0x22002ff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2200304: mov    rdi,rbx
    0x2200307: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x22002b0);
}

// XP2 pending 0x2200310
void Improvement_Tourism::SetPrereqTech(const char * prereqTech) {
    /* XP2 assembly
    0x2200310: push   r14
    0x2200312: push   rbx
    0x2200313: push   rax
    0x2200314: mov    rbx,rdi
    0x2200317: test   rsi,rsi
    0x220031a: je     2200346
    0x220031c: mov    r14,rsp
    0x220031f: mov    rdi,r14
    0x2200322: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2200327: add    rbx,0x48
    0x220032b: mov    rdi,rbx
    0x220032e: mov    rsi,r14
    0x2200331: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2200336: mov    rdi,rsp
    0x2200339: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220033e: add    rsp,0x8
    0x2200342: pop    rbx
    0x2200343: pop    r14
    0x2200345: ret
    0x2200346: add    rbx,0x48
    0x220034a: mov    rdi,rbx
    0x220034d: add    rsp,0x8
    0x2200351: pop    rbx
    0x2200352: pop    r14
    0x2200354: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2200359: mov    rbx,rax
    0x220035c: mov    rdi,rsp
    0x220035f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2200364: mov    rdi,rbx
    0x2200367: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2200310);
}

// XP2 pending 0x2200370
void Improvement_Tourism::SetTourismSource(const char * tourismSource) {
    /* XP2 assembly
    0x2200370: push   r14
    0x2200372: push   rbx
    0x2200373: push   rax
    0x2200374: mov    rbx,rsi
    0x2200377: mov    r14,rdi
    0x220037a: lea    rdi,[r14+0x30]
    0x220037e: test   rbx,rbx
    0x2200381: je     2200395
    0x2200383: mov    rsi,rbx
    0x2200386: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220038b: mov    rdi,rbx
    0x220038e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2200393: jmp    220039c
    0x2200395: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220039a: xor    eax,eax
    0x220039c: mov    DWORD PTR [r14+0x1c],eax
    0x22003a0: add    rsp,0x8
    0x22003a4: pop    rbx
    0x22003a5: pop    r14
    0x22003a7: ret
    */
    ::xp2::unimplemented(0x2200370);
}

// XP2 pending 0x223c0c0
void Improvement_Tourism::Construct() {
    /* XP2 assembly
    0x223c0c0: push   r15
    0x223c0c2: push   r14
    0x223c0c4: push   r13
    0x223c0c6: push   r12
    0x223c0c8: push   rbx
    0x223c0c9: mov    rbx,rdi
    0x223c0cc: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223c0d1: mov    rax,QWORD PTR [rip+0x18d4818]        # 3b108f0 <vtable for GameCore::Definition::Improvement_Tourism+0xeadc8>
    0x223c0d8: add    rax,0x10
    0x223c0dc: mov    QWORD PTR [rbx],rax
    0x223c0df: lea    r14,[rbx+0x28]
    0x223c0e3: mov    rdi,r14
    0x223c0e6: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223c0eb: lea    r15,[rbx+0x30]
    0x223c0ef: mov    rdi,r15
    0x223c0f2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223c0f7: lea    r13,[rbx+0x38]
    0x223c0fb: mov    rdi,r13
    0x223c0fe: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223c103: lea    rdi,[rbx+0x48]
    0x223c107: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223c10c: pop    rbx
    0x223c10d: pop    r12
    0x223c10f: pop    r13
    0x223c111: pop    r14
    0x223c113: pop    r15
    0x223c115: ret
    0x223c116: mov    r12,rax
    0x223c119: mov    rdi,r13
    0x223c11c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223c121: jmp    223c126
    0x223c123: mov    r12,rax
    0x223c126: mov    rdi,r15
    0x223c129: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223c12e: jmp    223c133
    0x223c130: mov    r12,rax
    0x223c133: mov    rdi,r14
    0x223c136: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223c13b: jmp    223c140
    0x223c13d: mov    r12,rax
    0x223c140: mov    rdi,rbx
    0x223c143: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223c148: mov    rdi,r12
    0x223c14b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x223c0c0);
}

// XP2 pending 0x223c150
void Improvement_Tourism::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223c150: mov    DWORD PTR [rdi+0x10],esi
    0x223c153: ret
    */
    ::xp2::unimplemented(0x223c150);
}

// XP2 pending 0x223c160
void Improvement_Tourism::SetScalingFactor(int32_t scalingFactor) {
    /* XP2 assembly
    0x223c160: mov    DWORD PTR [rdi+0x20],esi
    0x223c163: ret
    */
    ::xp2::unimplemented(0x223c160);
}

// XP2 pending 0x227d770
// XP2 pending 0x227d7b0
void Improvement_Tourism::Destruct() {
    /* XP2 assembly
    0x227d770: push   rbx
    0x227d771: mov    rbx,rdi
    0x227d774: mov    rax,QWORD PTR [rip+0x1893175]        # 3b108f0 <vtable for GameCore::Definition::Improvement_Tourism+0xeadc8>
    0x227d77b: add    rax,0x10
    0x227d77f: mov    QWORD PTR [rbx],rax
    0x227d782: lea    rdi,[rbx+0x48]
    0x227d786: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d78b: lea    rdi,[rbx+0x38]
    0x227d78f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d794: lea    rdi,[rbx+0x30]
    0x227d798: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d79d: lea    rdi,[rbx+0x28]
    0x227d7a1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d7a6: mov    rdi,rbx
    0x227d7a9: pop    rbx
    0x227d7aa: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227d7b0: push   rbx
    0x227d7b1: mov    rbx,rdi
    0x227d7b4: call   1eacb10 <GameCore::Definition::Improvement_Tourism::~Improvement_Tourism()@plt>
    0x227d7b9: mov    rdi,rbx
    0x227d7bc: pop    rbx
    0x227d7bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227d770);
}

// XP2 pending 0x2288860
int32_t Improvement_Tourism::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2288860: mov    eax,DWORD PTR [rdi+0x10]
    0x2288863: ret
    */
    ::xp2::unimplemented(0x2288860);
}

// XP2 pending 0x2298bd0
void Improvement_Tourism::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) {
    /* XP2 assembly
    0x2298bd0: mov    QWORD PTR [rdi+0x58],rsi
    0x2298bd4: ret
    */
    ::xp2::unimplemented(0x2298bd0);
}

// XP2 pending 0x2298c00
void Improvement_Tourism::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x2298c00: mov    QWORD PTR [rdi+0x60],rsi
    0x2298c04: ret
    */
    ::xp2::unimplemented(0x2298c00);
}

// XP2 pending 0x2298c30
void Improvement_Tourism::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2298c30: mov    QWORD PTR [rdi+0x68],rsi
    0x2298c34: ret
    */
    ::xp2::unimplemented(0x2298c30);
}

// XP2 pending 0x22df1e0
void Improvement_Tourism::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22df1e0: mov    DWORD PTR [rdi+0x14],esi
    0x22df1e3: ret
    */
    ::xp2::unimplemented(0x22df1e0);
}

// XP2 pending 0x231caf0
void Improvement_Tourism::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231caf0: push   r14
    0x231caf2: push   rbx
    0x231caf3: push   rax
    0x231caf4: mov    r14,rsi
    0x231caf7: mov    rbx,rdi
    0x231cafa: call   1e03d30 <GameCore::Definition::Improvement_Tourism::GetTypeName() const@plt>
    0x231caff: mov    rdi,rbx
    0x231cb02: mov    rsi,r14
    0x231cb05: mov    rdx,rax
    0x231cb08: add    rsp,0x8
    0x231cb0c: pop    rbx
    0x231cb0d: pop    r14
    0x231cb0f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231caf0);
}

// XP2 pending 0x231cb20
const char * Improvement_Tourism::GetTypeName() const {
    /* XP2 assembly
    0x231cb20: add    rdi,0x28
    0x231cb24: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231cb20);
}

} // namespace GameCore::Definition
