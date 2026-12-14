#include "GameCore/Definition/unit_rockband_result_xp2.hpp"

namespace GameCore::Definition {

// XP2 pending 0x221e730
void Unit_RockbandResult_XP2::SetDescription(const char * description) {
    /* XP2 assembly
    0x221e730: add    rdi,0x30
    0x221e734: test   rsi,rsi
    0x221e737: je     221e73e
    0x221e739: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221e73e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x221e730);
}

// XP2 pending 0x221e750
void Unit_RockbandResult_XP2::SetName(const char * name) {
    /* XP2 assembly
    0x221e750: add    rdi,0x38
    0x221e754: test   rsi,rsi
    0x221e757: je     221e75e
    0x221e759: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221e75e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x221e750);
}

// XP2 pending 0x221e770
void Unit_RockbandResult_XP2::SetResultType(const char * resultType) {
    /* XP2 assembly
    0x221e770: push   r14
    0x221e772: push   rbx
    0x221e773: push   rax
    0x221e774: mov    rbx,rsi
    0x221e777: mov    r14,rdi
    0x221e77a: lea    rdi,[r14+0x40]
    0x221e77e: test   rbx,rbx
    0x221e781: je     221e795
    0x221e783: mov    rsi,rbx
    0x221e786: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221e78b: mov    rdi,rbx
    0x221e78e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221e793: jmp    221e79c
    0x221e795: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221e79a: xor    eax,eax
    0x221e79c: mov    DWORD PTR [r14+0x18],eax
    0x221e7a0: add    rsp,0x8
    0x221e7a4: pop    rbx
    0x221e7a5: pop    r14
    0x221e7a7: ret
    */
    ::xp2::unimplemented(0x221e770);
}

// XP2 pending 0x2277320
void Unit_RockbandResult_XP2::Construct() {
    /* XP2 assembly
    0x2277320: push   r15
    0x2277322: push   r14
    0x2277324: push   r12
    0x2277326: push   rbx
    0x2277327: push   rax
    0x2277328: mov    rbx,rdi
    0x227732b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2277330: mov    rax,QWORD PTR [rip+0x1890b61]        # 3b07e98 <vtable for GameCore::Definition::Unit_RockbandResult_XP2+0xdfc30>
    0x2277337: add    rax,0x10
    0x227733b: mov    QWORD PTR [rbx],rax
    0x227733e: lea    r14,[rbx+0x30]
    0x2277342: mov    rdi,r14
    0x2277345: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x227734a: lea    r12,[rbx+0x38]
    0x227734e: mov    rdi,r12
    0x2277351: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2277356: lea    rdi,[rbx+0x40]
    0x227735a: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x227735f: add    rsp,0x8
    0x2277363: pop    rbx
    0x2277364: pop    r12
    0x2277366: pop    r14
    0x2277368: pop    r15
    0x227736a: ret
    0x227736b: mov    r15,rax
    0x227736e: mov    rdi,r12
    0x2277371: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2277376: jmp    227737b
    0x2277378: mov    r15,rax
    0x227737b: mov    rdi,r14
    0x227737e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2277383: jmp    2277388
    0x2277385: mov    r15,rax
    0x2277388: mov    rdi,rbx
    0x227738b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2277390: mov    rdi,r15
    0x2277393: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2277320);
}

// XP2 pending 0x22773a0
void Unit_RockbandResult_XP2::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22773a0: mov    DWORD PTR [rdi+0x10],esi
    0x22773a3: ret
    */
    ::xp2::unimplemented(0x22773a0);
}

// XP2 pending 0x22773b0
void Unit_RockbandResult_XP2::SetAlbumSales(int32_t albumSales) {
    /* XP2 assembly
    0x22773b0: mov    DWORD PTR [rdi+0x1c],esi
    0x22773b3: ret
    */
    ::xp2::unimplemented(0x22773b0);
}

// XP2 pending 0x22773c0
void Unit_RockbandResult_XP2::SetBaseProbability(int32_t baseProbability) {
    /* XP2 assembly
    0x22773c0: mov    DWORD PTR [rdi+0x20],esi
    0x22773c3: ret
    */
    ::xp2::unimplemented(0x22773c0);
}

// XP2 pending 0x22773d0
void Unit_RockbandResult_XP2::SetIsDies(bool dies) {
    /* XP2 assembly
    0x22773d0: mov    al,BYTE PTR [rdi+0x48]
    0x22773d3: and    al,0xfe
    0x22773d5: or     al,sil
    0x22773d8: mov    BYTE PTR [rdi+0x48],al
    0x22773db: ret
    */
    ::xp2::unimplemented(0x22773d0);
}

// XP2 pending 0x22773e0
void Unit_RockbandResult_XP2::SetIsExtraPromotion(bool extraPromotion) {
    /* XP2 assembly
    0x22773e0: mov    al,BYTE PTR [rdi+0x48]
    0x22773e3: add    sil,sil
    0x22773e6: and    al,0xfd
    0x22773e8: or     al,sil
    0x22773eb: mov    BYTE PTR [rdi+0x48],al
    0x22773ee: ret
    */
    ::xp2::unimplemented(0x22773e0);
}

// XP2 pending 0x22773f0
void Unit_RockbandResult_XP2::SetIsGainsLevel(bool gainsLevel) {
    /* XP2 assembly
    0x22773f0: mov    al,BYTE PTR [rdi+0x48]
    0x22773f3: shl    sil,0x2
    0x22773f7: and    al,0xfb
    0x22773f9: or     al,sil
    0x22773fc: mov    BYTE PTR [rdi+0x48],al
    0x22773ff: ret
    */
    ::xp2::unimplemented(0x22773f0);
}

// XP2 pending 0x2277400
void Unit_RockbandResult_XP2::SetPerformanceStars(int32_t performanceStars) {
    /* XP2 assembly
    0x2277400: mov    DWORD PTR [rdi+0x24],esi
    0x2277403: ret
    */
    ::xp2::unimplemented(0x2277400);
}

// XP2 pending 0x2277410
void Unit_RockbandResult_XP2::SetTourismBomb(int32_t tourismBomb) {
    /* XP2 assembly
    0x2277410: mov    DWORD PTR [rdi+0x28],esi
    0x2277413: ret
    */
    ::xp2::unimplemented(0x2277410);
}

// XP2 pending 0x2281b80
// XP2 pending 0x2281bc0
void Unit_RockbandResult_XP2::Destruct() {
    /* XP2 assembly
    0x2281b80: push   rbx
    0x2281b81: mov    rbx,rdi
    0x2281b84: mov    rax,QWORD PTR [rip+0x188630d]        # 3b07e98 <vtable for GameCore::Definition::Unit_RockbandResult_XP2+0xdfc30>
    0x2281b8b: add    rax,0x10
    0x2281b8f: mov    QWORD PTR [rbx],rax
    0x2281b92: lea    rdi,[rbx+0x40]
    0x2281b96: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281b9b: lea    rdi,[rbx+0x38]
    0x2281b9f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281ba4: lea    rdi,[rbx+0x30]
    0x2281ba8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281bad: mov    rdi,rbx
    0x2281bb0: pop    rbx
    0x2281bb1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2281bc0: push   rbx
    0x2281bc1: mov    rbx,rdi
    0x2281bc4: call   1f5ed20 <GameCore::Definition::Unit_RockbandResult_XP2::~Unit_RockbandResult_XP2()@plt>
    0x2281bc9: mov    rdi,rbx
    0x2281bcc: pop    rbx
    0x2281bcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2281b80);
}

// XP2 pending 0x2310d10
void Unit_RockbandResult_XP2::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2310d10: mov    DWORD PTR [rdi+0x14],esi
    0x2310d13: ret
    */
    ::xp2::unimplemented(0x2310d10);
}

// XP2 pending 0x231edb0
void Unit_RockbandResult_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231edb0: push   r14
    0x231edb2: push   rbx
    0x231edb3: push   rax
    0x231edb4: mov    r14,rsi
    0x231edb7: mov    rbx,rdi
    0x231edba: call   1e0e360 <GameCore::Definition::Unit_RockbandResult_XP2::GetTypeName() const@plt>
    0x231edbf: mov    rdi,rbx
    0x231edc2: mov    rsi,r14
    0x231edc5: mov    rdx,rax
    0x231edc8: add    rsp,0x8
    0x231edcc: pop    rbx
    0x231edcd: pop    r14
    0x231edcf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231edb0);
}

// XP2 pending 0x231ede0
const char * Unit_RockbandResult_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231ede0: add    rdi,0x40
    0x231ede4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231ede0);
}

// XP2 pending 0x295e350
const char * Unit_RockbandResult_XP2::GetName() const {
    /* XP2 assembly
    0x295e350: add    rdi,0x38
    0x295e354: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x295e350);
}

} // namespace GameCore::Definition
