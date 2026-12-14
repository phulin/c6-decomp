#include "GameCore/Definition/major_starting_unit.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2201b90
void MajorStartingUnit::SetDistrict(const char * district) {
    /* XP2 assembly
    0x2201b90: push   r14
    0x2201b92: push   rbx
    0x2201b93: push   rax
    0x2201b94: mov    rbx,rsi
    0x2201b97: mov    r14,rdi
    0x2201b9a: lea    rdi,[r14+0x28]
    0x2201b9e: test   rbx,rbx
    0x2201ba1: je     2201bb5
    0x2201ba3: mov    rsi,rbx
    0x2201ba6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2201bab: mov    rdi,rbx
    0x2201bae: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2201bb3: jmp    2201bbc
    0x2201bb5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2201bba: xor    eax,eax
    0x2201bbc: mov    DWORD PTR [r14+0x18],eax
    0x2201bc0: add    rsp,0x8
    0x2201bc4: pop    rbx
    0x2201bc5: pop    r14
    0x2201bc7: ret
    */
    ::xp2::unimplemented(0x2201b90);
}

// XP2 pending 0x2201bd0
void MajorStartingUnit::SetEra(const char * era) {
    /* XP2 assembly
    0x2201bd0: add    rdi,0x30
    0x2201bd4: test   rsi,rsi
    0x2201bd7: je     2201bde
    0x2201bd9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2201bde: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x2201bd0);
}

// XP2 pending 0x2201bf0
void MajorStartingUnit::SetMinDifficulty(const char * minDifficulty) {
    /* XP2 assembly
    0x2201bf0: push   r14
    0x2201bf2: push   rbx
    0x2201bf3: push   rax
    0x2201bf4: mov    rbx,rdi
    0x2201bf7: test   rsi,rsi
    0x2201bfa: je     2201c26
    0x2201bfc: mov    r14,rsp
    0x2201bff: mov    rdi,r14
    0x2201c02: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2201c07: add    rbx,0x40
    0x2201c0b: mov    rdi,rbx
    0x2201c0e: mov    rsi,r14
    0x2201c11: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2201c16: mov    rdi,rsp
    0x2201c19: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2201c1e: add    rsp,0x8
    0x2201c22: pop    rbx
    0x2201c23: pop    r14
    0x2201c25: ret
    0x2201c26: add    rbx,0x40
    0x2201c2a: mov    rdi,rbx
    0x2201c2d: add    rsp,0x8
    0x2201c31: pop    rbx
    0x2201c32: pop    r14
    0x2201c34: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2201c39: mov    rbx,rax
    0x2201c3c: mov    rdi,rsp
    0x2201c3f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2201c44: mov    rdi,rbx
    0x2201c47: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2201bf0);
}

// XP2 pending 0x2201c50
void MajorStartingUnit::SetUnit(const char * unit) {
    /* XP2 assembly
    0x2201c50: add    rdi,0x38
    0x2201c54: test   rsi,rsi
    0x2201c57: je     2201c5e
    0x2201c59: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2201c5e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x2201c50);
}

// XP2 pending 0x223e210
void MajorStartingUnit::Construct() {
    /* XP2 assembly
    0x223e210: push   r15
    0x223e212: push   r14
    0x223e214: push   r13
    0x223e216: push   r12
    0x223e218: push   rbx
    0x223e219: mov    rbx,rdi
    0x223e21c: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223e221: mov    rax,QWORD PTR [rip+0x18c8050]        # 3b06278 <vtable for GameCore::Definition::MajorStartingUnit+0xe0390>
    0x223e228: add    rax,0x10
    0x223e22c: mov    QWORD PTR [rbx],rax
    0x223e22f: lea    r14,[rbx+0x28]
    0x223e233: mov    rdi,r14
    0x223e236: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223e23b: lea    r15,[rbx+0x30]
    0x223e23f: mov    rdi,r15
    0x223e242: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223e247: lea    r13,[rbx+0x38]
    0x223e24b: mov    rdi,r13
    0x223e24e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223e253: lea    rdi,[rbx+0x40]
    0x223e257: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223e25c: pop    rbx
    0x223e25d: pop    r12
    0x223e25f: pop    r13
    0x223e261: pop    r14
    0x223e263: pop    r15
    0x223e265: ret
    0x223e266: mov    r12,rax
    0x223e269: mov    rdi,r13
    0x223e26c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223e271: jmp    223e276
    0x223e273: mov    r12,rax
    0x223e276: mov    rdi,r15
    0x223e279: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223e27e: jmp    223e283
    0x223e280: mov    r12,rax
    0x223e283: mov    rdi,r14
    0x223e286: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223e28b: jmp    223e290
    0x223e28d: mov    r12,rax
    0x223e290: mov    rdi,rbx
    0x223e293: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223e298: mov    rdi,r12
    0x223e29b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x223e210);
}

// XP2 pending 0x223e2a0
void MajorStartingUnit::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223e2a0: mov    DWORD PTR [rdi+0x10],esi
    0x223e2a3: ret
    */
    ::xp2::unimplemented(0x223e2a0);
}

// XP2 pending 0x223e2b0
void MajorStartingUnit::SetIsAiOnly(bool aiOnly) {
    /* XP2 assembly
    0x223e2b0: mov    al,BYTE PTR [rdi+0x50]
    0x223e2b3: and    al,0xfe
    0x223e2b5: or     al,sil
    0x223e2b8: mov    BYTE PTR [rdi+0x50],al
    0x223e2bb: ret
    */
    ::xp2::unimplemented(0x223e2b0);
}

// XP2 pending 0x223e2c0
void MajorStartingUnit::SetDifficultyDelta(float difficultyDelta) {
    /* XP2 assembly
    0x223e2c0: movss  DWORD PTR [rdi+0x20],xmm0
    0x223e2c5: ret
    */
    ::xp2::unimplemented(0x223e2c0);
}

// XP2 pending 0x223e2d0
void MajorStartingUnit::SetIsNotStartTile(bool notStartTile) {
    /* XP2 assembly
    0x223e2d0: mov    al,BYTE PTR [rdi+0x50]
    0x223e2d3: add    sil,sil
    0x223e2d6: and    al,0xfd
    0x223e2d8: or     al,sil
    0x223e2db: mov    BYTE PTR [rdi+0x50],al
    0x223e2de: ret
    */
    ::xp2::unimplemented(0x223e2d0);
}

// XP2 pending 0x223e2e0
void MajorStartingUnit::SetIsOnDistrictCreated(bool onDistrictCreated) {
    /* XP2 assembly
    0x223e2e0: mov    al,BYTE PTR [rdi+0x50]
    0x223e2e3: shl    sil,0x2
    0x223e2e7: and    al,0xfb
    0x223e2e9: or     al,sil
    0x223e2ec: mov    BYTE PTR [rdi+0x50],al
    0x223e2ef: ret
    */
    ::xp2::unimplemented(0x223e2e0);
}

// XP2 pending 0x223e2f0
void MajorStartingUnit::SetQuantity(int32_t quantity) {
    /* XP2 assembly
    0x223e2f0: mov    DWORD PTR [rdi+0x1c],esi
    0x223e2f3: ret
    */
    ::xp2::unimplemented(0x223e2f0);
}

// XP2 pending 0x227dd30
// XP2 pending 0x227dd70
void MajorStartingUnit::Destruct() {
    /* XP2 assembly
    0x227dd30: push   rbx
    0x227dd31: mov    rbx,rdi
    0x227dd34: mov    rax,QWORD PTR [rip+0x188853d]        # 3b06278 <vtable for GameCore::Definition::MajorStartingUnit+0xe0390>
    0x227dd3b: add    rax,0x10
    0x227dd3f: mov    QWORD PTR [rbx],rax
    0x227dd42: lea    rdi,[rbx+0x40]
    0x227dd46: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227dd4b: lea    rdi,[rbx+0x38]
    0x227dd4f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227dd54: lea    rdi,[rbx+0x30]
    0x227dd58: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227dd5d: lea    rdi,[rbx+0x28]
    0x227dd61: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227dd66: mov    rdi,rbx
    0x227dd69: pop    rbx
    0x227dd6a: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227dd70: push   rbx
    0x227dd71: mov    rbx,rdi
    0x227dd74: call   1eb23b0 <GameCore::Definition::MajorStartingUnit::~MajorStartingUnit()@plt>
    0x227dd79: mov    rdi,rbx
    0x227dd7c: pop    rbx
    0x227dd7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227dd30);
}

// XP2 pending 0x2291390
int32_t MajorStartingUnit::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2291390: mov    eax,DWORD PTR [rdi+0x10]
    0x2291393: ret
    */
    ::xp2::unimplemented(0x2291390);
}

// XP2 pending 0x2299810
void MajorStartingUnit::SetDifficultyReference(const GameCore::Definition::Difficulty * difficultyReference) {
    /* XP2 assembly
    0x2299810: mov    QWORD PTR [rdi+0x58],rsi
    0x2299814: ret
    */
    ::xp2::unimplemented(0x2299810);
}

// XP2 pending 0x2299840
void MajorStartingUnit::SetEraReference(const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x2299840: mov    QWORD PTR [rdi+0x60],rsi
    0x2299844: ret
    */
    ::xp2::unimplemented(0x2299840);
}

// XP2 pending 0x2299870
void MajorStartingUnit::SetUnitReference(const GameCore::Definition::Unit * unitReference) {
    /* XP2 assembly
    0x2299870: mov    QWORD PTR [rdi+0x68],rsi
    0x2299874: ret
    */
    ::xp2::unimplemented(0x2299870);
}

// XP2 pending 0x22e3dd0
void MajorStartingUnit::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22e3dd0: mov    DWORD PTR [rdi+0x14],esi
    0x22e3dd3: ret
    */
    ::xp2::unimplemented(0x22e3dd0);
}

// XP2 pending 0x231cdc0
void MajorStartingUnit::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231cdc0: ret
    */
    ::xp2::unimplemented(0x231cdc0);
}

} // namespace GameCore::Definition
