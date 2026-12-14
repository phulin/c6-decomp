#include "GameCore/Definition/bonus_minor_starting_unit.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21eb310
void BonusMinorStartingUnit::SetDistrict(const char * district) {
    /* XP2 assembly
    0x21eb310: push   r14
    0x21eb312: push   rbx
    0x21eb313: push   rax
    0x21eb314: mov    rbx,rsi
    0x21eb317: mov    r14,rdi
    0x21eb31a: lea    rdi,[r14+0x28]
    0x21eb31e: test   rbx,rbx
    0x21eb321: je     21eb335
    0x21eb323: mov    rsi,rbx
    0x21eb326: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21eb32b: mov    rdi,rbx
    0x21eb32e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21eb333: jmp    21eb33c
    0x21eb335: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21eb33a: xor    eax,eax
    0x21eb33c: mov    DWORD PTR [r14+0x18],eax
    0x21eb340: add    rsp,0x8
    0x21eb344: pop    rbx
    0x21eb345: pop    r14
    0x21eb347: ret
    */
    ::xp2::unimplemented(0x21eb310);
}

// XP2 pending 0x21eb350
void BonusMinorStartingUnit::SetEra(const char * era) {
    /* XP2 assembly
    0x21eb350: add    rdi,0x30
    0x21eb354: test   rsi,rsi
    0x21eb357: je     21eb35e
    0x21eb359: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21eb35e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21eb350);
}

// XP2 pending 0x21eb370
void BonusMinorStartingUnit::SetMinDifficulty(const char * minDifficulty) {
    /* XP2 assembly
    0x21eb370: push   r14
    0x21eb372: push   rbx
    0x21eb373: push   rax
    0x21eb374: mov    rbx,rdi
    0x21eb377: test   rsi,rsi
    0x21eb37a: je     21eb3a6
    0x21eb37c: mov    r14,rsp
    0x21eb37f: mov    rdi,r14
    0x21eb382: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eb387: add    rbx,0x40
    0x21eb38b: mov    rdi,rbx
    0x21eb38e: mov    rsi,r14
    0x21eb391: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21eb396: mov    rdi,rsp
    0x21eb399: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb39e: add    rsp,0x8
    0x21eb3a2: pop    rbx
    0x21eb3a3: pop    r14
    0x21eb3a5: ret
    0x21eb3a6: add    rbx,0x40
    0x21eb3aa: mov    rdi,rbx
    0x21eb3ad: add    rsp,0x8
    0x21eb3b1: pop    rbx
    0x21eb3b2: pop    r14
    0x21eb3b4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21eb3b9: mov    rbx,rax
    0x21eb3bc: mov    rdi,rsp
    0x21eb3bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb3c4: mov    rdi,rbx
    0x21eb3c7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21eb370);
}

// XP2 pending 0x21eb3d0
void BonusMinorStartingUnit::SetUnit(const char * unit) {
    /* XP2 assembly
    0x21eb3d0: add    rdi,0x38
    0x21eb3d4: test   rsi,rsi
    0x21eb3d7: je     21eb3de
    0x21eb3d9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21eb3de: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21eb3d0);
}

// XP2 pending 0x2223150
void BonusMinorStartingUnit::Construct() {
    /* XP2 assembly
    0x2223150: push   r15
    0x2223152: push   r14
    0x2223154: push   r13
    0x2223156: push   r12
    0x2223158: push   rbx
    0x2223159: mov    rbx,rdi
    0x222315c: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2223161: mov    rax,QWORD PTR [rip+0x18e3be8]        # 3b06d50 <vtable for GameCore::Definition::BonusMinorStartingUnit+0xe3328>
    0x2223168: add    rax,0x10
    0x222316c: mov    QWORD PTR [rbx],rax
    0x222316f: lea    r14,[rbx+0x28]
    0x2223173: mov    rdi,r14
    0x2223176: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222317b: lea    r15,[rbx+0x30]
    0x222317f: mov    rdi,r15
    0x2223182: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2223187: lea    r13,[rbx+0x38]
    0x222318b: mov    rdi,r13
    0x222318e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2223193: lea    rdi,[rbx+0x40]
    0x2223197: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222319c: pop    rbx
    0x222319d: pop    r12
    0x222319f: pop    r13
    0x22231a1: pop    r14
    0x22231a3: pop    r15
    0x22231a5: ret
    0x22231a6: mov    r12,rax
    0x22231a9: mov    rdi,r13
    0x22231ac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22231b1: jmp    22231b6
    0x22231b3: mov    r12,rax
    0x22231b6: mov    rdi,r15
    0x22231b9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22231be: jmp    22231c3
    0x22231c0: mov    r12,rax
    0x22231c3: mov    rdi,r14
    0x22231c6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22231cb: jmp    22231d0
    0x22231cd: mov    r12,rax
    0x22231d0: mov    rdi,rbx
    0x22231d3: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22231d8: mov    rdi,r12
    0x22231db: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2223150);
}

// XP2 pending 0x22231e0
void BonusMinorStartingUnit::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22231e0: mov    DWORD PTR [rdi+0x10],esi
    0x22231e3: ret
    */
    ::xp2::unimplemented(0x22231e0);
}

// XP2 pending 0x22231f0
void BonusMinorStartingUnit::SetDifficultyDelta(float difficultyDelta) {
    /* XP2 assembly
    0x22231f0: movss  DWORD PTR [rdi+0x20],xmm0
    0x22231f5: ret
    */
    ::xp2::unimplemented(0x22231f0);
}

// XP2 pending 0x2223200
void BonusMinorStartingUnit::SetIsOnDistrictCreated(bool onDistrictCreated) {
    /* XP2 assembly
    0x2223200: mov    al,BYTE PTR [rdi+0x50]
    0x2223203: and    al,0xfe
    0x2223205: or     al,sil
    0x2223208: mov    BYTE PTR [rdi+0x50],al
    0x222320b: ret
    */
    ::xp2::unimplemented(0x2223200);
}

// XP2 pending 0x2223210
void BonusMinorStartingUnit::SetQuantity(int32_t quantity) {
    /* XP2 assembly
    0x2223210: mov    DWORD PTR [rdi+0x1c],esi
    0x2223213: ret
    */
    ::xp2::unimplemented(0x2223210);
}

// XP2 pending 0x2278c70
// XP2 pending 0x2278cb0
void BonusMinorStartingUnit::Destruct() {
    /* XP2 assembly
    0x2278c70: push   rbx
    0x2278c71: mov    rbx,rdi
    0x2278c74: mov    rax,QWORD PTR [rip+0x188e0d5]        # 3b06d50 <vtable for GameCore::Definition::BonusMinorStartingUnit+0xe3328>
    0x2278c7b: add    rax,0x10
    0x2278c7f: mov    QWORD PTR [rbx],rax
    0x2278c82: lea    rdi,[rbx+0x40]
    0x2278c86: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278c8b: lea    rdi,[rbx+0x38]
    0x2278c8f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278c94: lea    rdi,[rbx+0x30]
    0x2278c98: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278c9d: lea    rdi,[rbx+0x28]
    0x2278ca1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278ca6: mov    rdi,rbx
    0x2278ca9: pop    rbx
    0x2278caa: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2278cb0: push   rbx
    0x2278cb1: mov    rbx,rdi
    0x2278cb4: call   1ef5900 <GameCore::Definition::BonusMinorStartingUnit::~BonusMinorStartingUnit()@plt>
    0x2278cb9: mov    rdi,rbx
    0x2278cbc: pop    rbx
    0x2278cbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2278c70);
}

// XP2 pending 0x2284140
int32_t BonusMinorStartingUnit::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2284140: mov    eax,DWORD PTR [rdi+0x10]
    0x2284143: ret
    */
    ::xp2::unimplemented(0x2284140);
}

// XP2 pending 0x2284160
void BonusMinorStartingUnit::SetDifficultyReference(const GameCore::Definition::Difficulty * difficultyReference) {
    /* XP2 assembly
    0x2284160: mov    QWORD PTR [rdi+0x58],rsi
    0x2284164: ret
    */
    ::xp2::unimplemented(0x2284160);
}

// XP2 pending 0x22841f0
void BonusMinorStartingUnit::SetEraReference(const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x22841f0: mov    QWORD PTR [rdi+0x60],rsi
    0x22841f4: ret
    */
    ::xp2::unimplemented(0x22841f0);
}

// XP2 pending 0x2284220
void BonusMinorStartingUnit::SetUnitReference(const GameCore::Definition::Unit * unitReference) {
    /* XP2 assembly
    0x2284220: mov    QWORD PTR [rdi+0x68],rsi
    0x2284224: ret
    */
    ::xp2::unimplemented(0x2284220);
}

// XP2 pending 0x22af8a0
void BonusMinorStartingUnit::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22af8a0: mov    DWORD PTR [rdi+0x14],esi
    0x22af8a3: ret
    */
    ::xp2::unimplemented(0x22af8a0);
}

// XP2 pending 0x231af10
void BonusMinorStartingUnit::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231af10: ret
    */
    ::xp2::unimplemented(0x231af10);
}

} // namespace GameCore::Definition
