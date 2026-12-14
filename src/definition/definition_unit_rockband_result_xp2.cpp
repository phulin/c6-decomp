
#if 0 // XP2 scaffold
// GameCore::Definition::Unit_RockbandResult_XP2
// XP2 pending 0x2277320
GameCore::Definition::Unit_RockbandResult_XP2::Unit_RockbandResult_XP2() {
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
    throw "TODO: reconstruct 0x2277320";
}
// XP2 pending 0x2281b80
GameCore::Definition::Unit_RockbandResult_XP2::~Unit_RockbandResult_XP2() {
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
    throw "TODO: reconstruct 0x2281b80";
}
// XP2 pending 0x2281bc0
GameCore::Definition::Unit_RockbandResult_XP2::~Unit_RockbandResult_XP2() {
    /* XP2 assembly
    0x2281bc0: push   rbx
    0x2281bc1: mov    rbx,rdi
    0x2281bc4: call   1f5ed20 <GameCore::Definition::Unit_RockbandResult_XP2::~Unit_RockbandResult_XP2()@plt>
    0x2281bc9: mov    rdi,rbx
    0x2281bcc: pop    rbx
    0x2281bcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2281bc0";
}
// XP2 pending 0x22773a0
void GameCore::Definition::Unit_RockbandResult_XP2::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22773a0: mov    DWORD PTR [rdi+0x10],esi
    0x22773a3: ret
    */
    throw "TODO: reconstruct 0x22773a0";
}
// XP2 pending 0x2310d10
void GameCore::Definition::Unit_RockbandResult_XP2::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x2310d10: mov    DWORD PTR [rdi+0x14],esi
    0x2310d13: ret
    */
    throw "TODO: reconstruct 0x2310d10";
}
// XP2 pending 0x231ede0
const char * GameCore::Definition::Unit_RockbandResult_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231ede0: add    rdi,0x40
    0x231ede4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231ede0";
}
// XP2 pending 0x22773b0
void GameCore::Definition::Unit_RockbandResult_XP2::SetAlbumSales(int32 albumSales) {
    /* XP2 assembly
    0x22773b0: mov    DWORD PTR [rdi+0x1c],esi
    0x22773b3: ret
    */
    throw "TODO: reconstruct 0x22773b0";
}
// XP2 pending 0x22773c0
void GameCore::Definition::Unit_RockbandResult_XP2::SetBaseProbability(int32 baseProbability) {
    /* XP2 assembly
    0x22773c0: mov    DWORD PTR [rdi+0x20],esi
    0x22773c3: ret
    */
    throw "TODO: reconstruct 0x22773c0";
}
// XP2 pending 0x221e730
void GameCore::Definition::Unit_RockbandResult_XP2::SetDescription(const char * description) {
    /* XP2 assembly
    0x221e730: add    rdi,0x30
    0x221e734: test   rsi,rsi
    0x221e737: je     221e73e
    0x221e739: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221e73e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x221e730";
}
// XP2 pending 0x22773d0
void GameCore::Definition::Unit_RockbandResult_XP2::SetIsDies(bool dies) {
    /* XP2 assembly
    0x22773d0: mov    al,BYTE PTR [rdi+0x48]
    0x22773d3: and    al,0xfe
    0x22773d5: or     al,sil
    0x22773d8: mov    BYTE PTR [rdi+0x48],al
    0x22773db: ret
    */
    throw "TODO: reconstruct 0x22773d0";
}
// XP2 pending 0x22773e0
void GameCore::Definition::Unit_RockbandResult_XP2::SetIsExtraPromotion(bool extraPromotion) {
    /* XP2 assembly
    0x22773e0: mov    al,BYTE PTR [rdi+0x48]
    0x22773e3: add    sil,sil
    0x22773e6: and    al,0xfd
    0x22773e8: or     al,sil
    0x22773eb: mov    BYTE PTR [rdi+0x48],al
    0x22773ee: ret
    */
    throw "TODO: reconstruct 0x22773e0";
}
// XP2 pending 0x22773f0
void GameCore::Definition::Unit_RockbandResult_XP2::SetIsGainsLevel(bool gainsLevel) {
    /* XP2 assembly
    0x22773f0: mov    al,BYTE PTR [rdi+0x48]
    0x22773f3: shl    sil,0x2
    0x22773f7: and    al,0xfb
    0x22773f9: or     al,sil
    0x22773fc: mov    BYTE PTR [rdi+0x48],al
    0x22773ff: ret
    */
    throw "TODO: reconstruct 0x22773f0";
}
// XP2 pending 0x295e350
const char * GameCore::Definition::Unit_RockbandResult_XP2::GetName() const {
    /* XP2 assembly
    0x295e350: add    rdi,0x38
    0x295e354: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x295e350";
}
// XP2 pending 0x221e750
void GameCore::Definition::Unit_RockbandResult_XP2::SetName(const char * name) {
    /* XP2 assembly
    0x221e750: add    rdi,0x38
    0x221e754: test   rsi,rsi
    0x221e757: je     221e75e
    0x221e759: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221e75e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x221e750";
}
// XP2 pending 0x2277400
void GameCore::Definition::Unit_RockbandResult_XP2::SetPerformanceStars(int32 performanceStars) {
    /* XP2 assembly
    0x2277400: mov    DWORD PTR [rdi+0x24],esi
    0x2277403: ret
    */
    throw "TODO: reconstruct 0x2277400";
}
// XP2 pending 0x221e770
void GameCore::Definition::Unit_RockbandResult_XP2::SetResultType(const char * resultType) {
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
    throw "TODO: reconstruct 0x221e770";
}
// XP2 pending 0x2277410
void GameCore::Definition::Unit_RockbandResult_XP2::SetTourismBomb(int32 tourismBomb) {
    /* XP2 assembly
    0x2277410: mov    DWORD PTR [rdi+0x28],esi
    0x2277413: ret
    */
    throw "TODO: reconstruct 0x2277410";
}
// XP2 pending 0x231edb0
void GameCore::Definition::Unit_RockbandResult_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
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
    throw "TODO: reconstruct 0x231edb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Unit_RockbandResult_XP2CollectionBuilder
// XP2 pending 0x221e7b0
GameCore::Definition::Unit_RockbandResult_XP2 * GameCore::Definition::Unit_RockbandResult_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221e7b0: push   r14
    0x221e7b2: push   rbx
    0x221e7b3: push   rax
    0x221e7b4: mov    rbx,rdi
    0x221e7b7: mov    edi,0x50
    0x221e7bc: call   1e72570 <operator new(unsigned long)@plt>
    0x221e7c1: mov    r14,rax
    0x221e7c4: xorps  xmm0,xmm0
    0x221e7c7: movaps XMMWORD PTR [r14+0x40],xmm0
    0x221e7cc: movaps XMMWORD PTR [r14+0x30],xmm0
    0x221e7d1: movaps XMMWORD PTR [r14+0x20],xmm0
    0x221e7d6: movaps XMMWORD PTR [r14+0x10],xmm0
    0x221e7db: movaps XMMWORD PTR [r14],xmm0
    0x221e7df: mov    rdi,r14
    0x221e7e2: call   1ead240 <GameCore::Definition::Unit_RockbandResult_XP2::Unit_RockbandResult_XP2()@plt>
    0x221e7e7: mov    rax,QWORD PTR [rbx]
    0x221e7ea: xor    esi,esi
    0x221e7ec: mov    rdi,rbx
    0x221e7ef: call   QWORD PTR [rax+0xf8]
    0x221e7f5: mov    rdi,r14
    0x221e7f8: mov    esi,eax
    0x221e7fa: call   1ebfd40 <GameCore::Definition::Unit_RockbandResult_XP2::SetDatabaseRowId(int)@plt>
    0x221e7ff: mov    rax,QWORD PTR [rbx]
    0x221e802: mov    esi,0x1
    0x221e807: mov    rdi,rbx
    0x221e80a: call   QWORD PTR [rax+0xf8]
    0x221e810: mov    rdi,r14
    0x221e813: mov    esi,eax
    0x221e815: call   1ed27f0 <GameCore::Definition::Unit_RockbandResult_XP2::SetAlbumSales(int)@plt>
    0x221e81a: mov    rax,QWORD PTR [rbx]
    0x221e81d: mov    esi,0x2
    0x221e822: mov    rdi,rbx
    0x221e825: call   QWORD PTR [rax+0xf8]
    0x221e82b: mov    rdi,r14
    0x221e82e: mov    esi,eax
    0x221e830: call   1f88b50 <GameCore::Definition::Unit_RockbandResult_XP2::SetBaseProbability(int)@plt>
    0x221e835: mov    rax,QWORD PTR [rbx]
    0x221e838: mov    esi,0x3
    0x221e83d: mov    rdi,rbx
    0x221e840: call   QWORD PTR [rax+0xe8]
    0x221e846: mov    rdi,r14
    0x221e849: mov    rsi,rax
    0x221e84c: call   1e38470 <GameCore::Definition::Unit_RockbandResult_XP2::SetDescription(char const*)@plt>
    0x221e851: mov    rax,QWORD PTR [rbx]
    0x221e854: mov    esi,0x4
    0x221e859: mov    rdi,rbx
    0x221e85c: call   QWORD PTR [rax+0xf0]
    0x221e862: movzx  esi,al
    0x221e865: mov    rdi,r14
    0x221e868: call   1e84ca0 <GameCore::Definition::Unit_RockbandResult_XP2::SetIsDies(bool)@plt>
    0x221e86d: mov    rax,QWORD PTR [rbx]
    0x221e870: mov    esi,0x5
    0x221e875: mov    rdi,rbx
    0x221e878: call   QWORD PTR [rax+0xf0]
    0x221e87e: movzx  esi,al
    0x221e881: mov    rdi,r14
    0x221e884: call   1ea5cf0 <GameCore::Definition::Unit_RockbandResult_XP2::SetIsExtraPromotion(bool)@plt>
    0x221e889: mov    rax,QWORD PTR [rbx]
    0x221e88c: mov    esi,0x6
    0x221e891: mov    rdi,rbx
    0x221e894: call   QWORD PTR [rax+0xf0]
    0x221e89a: movzx  esi,al
    0x221e89d: mov    rdi,r14
    0x221e8a0: call   1ea68b0 <GameCore::Definition::Unit_RockbandResult_XP2::SetIsGainsLevel(bool)@plt>
    0x221e8a5: mov    rax,QWORD PTR [rbx]
    0x221e8a8: mov    esi,0x7
    0x221e8ad: mov    rdi,rbx
    0x221e8b0: call   QWORD PTR [rax+0xe8]
    0x221e8b6: mov    rdi,r14
    0x221e8b9: mov    rsi,rax
    0x221e8bc: call   1f1f0f0 <GameCore::Definition::Unit_RockbandResult_XP2::SetName(char const*)@plt>
    0x221e8c1: mov    rax,QWORD PTR [rbx]
    0x221e8c4: mov    esi,0x8
    0x221e8c9: mov    rdi,rbx
    0x221e8cc: call   QWORD PTR [rax+0xf8]
    0x221e8d2: mov    rdi,r14
    0x221e8d5: mov    esi,eax
    0x221e8d7: call   1e47c50 <GameCore::Definition::Unit_RockbandResult_XP2::SetPerformanceStars(int)@plt>
    0x221e8dc: mov    rax,QWORD PTR [rbx]
    0x221e8df: mov    esi,0x9
    0x221e8e4: mov    rdi,rbx
    0x221e8e7: call   QWORD PTR [rax+0xe8]
    0x221e8ed: mov    rdi,r14
    0x221e8f0: mov    rsi,rax
    0x221e8f3: call   1e35f80 <GameCore::Definition::Unit_RockbandResult_XP2::SetResultType(char const*)@plt>
    0x221e8f8: mov    rax,QWORD PTR [rbx]
    0x221e8fb: mov    esi,0xa
    0x221e900: mov    rdi,rbx
    0x221e903: call   QWORD PTR [rax+0xf8]
    0x221e909: mov    rdi,r14
    0x221e90c: mov    esi,eax
    0x221e90e: call   1ecb090 <GameCore::Definition::Unit_RockbandResult_XP2::SetTourismBomb(int)@plt>
    0x221e913: mov    rax,r14
    0x221e916: add    rsp,0x8
    0x221e91a: pop    rbx
    0x221e91b: pop    r14
    0x221e91d: ret
    0x221e91e: mov    rbx,rax
    0x221e921: mov    rdi,r14
    0x221e924: call   1e79f60 <operator delete(void*)@plt>
    0x221e929: mov    rdi,rbx
    0x221e92c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221e7b0";
}
// XP2 pending 0x221e940
const char * GameCore::Definition::Unit_RockbandResult_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221e940: lea    rax,[rip+0xc24c70]        # 2e435b7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd997>
    0x221e947: ret
    */
    throw "TODO: reconstruct 0x221e940";
}
// XP2 pending 0x221e950
const char * GameCore::Definition::Unit_RockbandResult_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221e950: lea    rax,[rip+0xc24c8e]        # 2e435e5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd9c5>
    0x221e957: ret
    */
    throw "TODO: reconstruct 0x221e950";
}
#endif // XP2 scaffold
