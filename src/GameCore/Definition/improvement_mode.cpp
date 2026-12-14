#include "GameCore/Definition/improvement_mode.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2200150
void Improvement_MODE::SetImprovementType(const char * improvementType) {
    /* XP2 assembly
    0x2200150: push   r14
    0x2200152: push   rbx
    0x2200153: push   rax
    0x2200154: mov    rbx,rsi
    0x2200157: mov    r14,rdi
    0x220015a: lea    rdi,[r14+0x20]
    0x220015e: test   rbx,rbx
    0x2200161: je     2200175
    0x2200163: mov    rsi,rbx
    0x2200166: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220016b: mov    rdi,rbx
    0x220016e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2200173: jmp    220017c
    0x2200175: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220017a: xor    eax,eax
    0x220017c: mov    DWORD PTR [r14+0x18],eax
    0x2200180: add    rsp,0x8
    0x2200184: pop    rbx
    0x2200185: pop    r14
    0x2200187: ret
    */
    ::xp2::unimplemented(0x2200150);
}

// XP2 pending 0x223c050
void Improvement_MODE::Construct() {
    /* XP2 assembly
    0x223c050: push   r14
    0x223c052: push   rbx
    0x223c053: push   rax
    0x223c054: mov    rbx,rdi
    0x223c057: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223c05c: mov    rax,QWORD PTR [rip+0x18d8875]        # 3b148d8 <vtable for GameCore::Definition::Improvement_MODE+0xeedf0>
    0x223c063: add    rax,0x10
    0x223c067: mov    QWORD PTR [rbx],rax
    0x223c06a: lea    rdi,[rbx+0x20]
    0x223c06e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223c073: add    rsp,0x8
    0x223c077: pop    rbx
    0x223c078: pop    r14
    0x223c07a: ret
    0x223c07b: mov    r14,rax
    0x223c07e: mov    rdi,rbx
    0x223c081: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223c086: mov    rdi,r14
    0x223c089: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x223c050);
}

// XP2 pending 0x223c090
void Improvement_MODE::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223c090: mov    DWORD PTR [rdi+0x10],esi
    0x223c093: ret
    */
    ::xp2::unimplemented(0x223c090);
}

// XP2 pending 0x223c0a0
void Improvement_MODE::SetIsCorporation(bool corporation) {
    /* XP2 assembly
    0x223c0a0: mov    al,BYTE PTR [rdi+0x28]
    0x223c0a3: and    al,0xfe
    0x223c0a5: or     al,sil
    0x223c0a8: mov    BYTE PTR [rdi+0x28],al
    0x223c0ab: ret
    */
    ::xp2::unimplemented(0x223c0a0);
}

// XP2 pending 0x223c0b0
void Improvement_MODE::SetIsIndustry(bool industry) {
    /* XP2 assembly
    0x223c0b0: mov    al,BYTE PTR [rdi+0x28]
    0x223c0b3: add    sil,sil
    0x223c0b6: and    al,0xfd
    0x223c0b8: or     al,sil
    0x223c0bb: mov    BYTE PTR [rdi+0x28],al
    0x223c0be: ret
    */
    ::xp2::unimplemented(0x223c0b0);
}

// XP2 pending 0x227d720
// XP2 pending 0x227d750
void Improvement_MODE::Destruct() {
    /* XP2 assembly
    0x227d720: push   rbx
    0x227d721: mov    rbx,rdi
    0x227d724: mov    rax,QWORD PTR [rip+0x18971ad]        # 3b148d8 <vtable for GameCore::Definition::Improvement_MODE+0xeedf0>
    0x227d72b: add    rax,0x10
    0x227d72f: mov    QWORD PTR [rbx],rax
    0x227d732: lea    rdi,[rbx+0x20]
    0x227d736: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d73b: mov    rdi,rbx
    0x227d73e: pop    rbx
    0x227d73f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227d750: push   rbx
    0x227d751: mov    rbx,rdi
    0x227d754: call   1f80f00 <GameCore::Definition::Improvement_MODE::~Improvement_MODE()@plt>
    0x227d759: mov    rdi,rbx
    0x227d75c: pop    rbx
    0x227d75d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227d720);
}

// XP2 pending 0x22de9b0
void Improvement_MODE::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22de9b0: mov    DWORD PTR [rdi+0x14],esi
    0x22de9b3: ret
    */
    ::xp2::unimplemented(0x22de9b0);
}

// XP2 pending 0x231cab0
void Improvement_MODE::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231cab0: push   r14
    0x231cab2: push   rbx
    0x231cab3: push   rax
    0x231cab4: mov    r14,rsi
    0x231cab7: mov    rbx,rdi
    0x231caba: call   1f128d0 <GameCore::Definition::Improvement_MODE::GetTypeName() const@plt>
    0x231cabf: mov    rdi,rbx
    0x231cac2: mov    rsi,r14
    0x231cac5: mov    rdx,rax
    0x231cac8: add    rsp,0x8
    0x231cacc: pop    rbx
    0x231cacd: pop    r14
    0x231cacf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231cab0);
}

// XP2 pending 0x231cae0
const char * Improvement_MODE::GetTypeName() const {
    /* XP2 assembly
    0x231cae0: add    rdi,0x20
    0x231cae4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231cae0);
}

// XP2 pending 0x264cab0
bool Improvement_MODE::IsCorporation() const {
    /* XP2 assembly
    0x264cab0: mov    al,BYTE PTR [rdi+0x28]
    0x264cab3: and    al,0x1
    0x264cab5: ret
    */
    ::xp2::unimplemented(0x264cab0);
}

} // namespace GameCore::Definition
