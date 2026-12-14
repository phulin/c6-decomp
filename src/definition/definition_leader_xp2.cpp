
#if 0 // XP2 scaffold
// GameCore::Definition::Leader_XP2
// XP2 pending 0x223e0b0
GameCore::Definition::Leader_XP2::Leader_XP2() {
    /* XP2 assembly
    0x223e0b0: push   r15
    0x223e0b2: push   r14
    0x223e0b4: push   rbx
    0x223e0b5: mov    rbx,rdi
    0x223e0b8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223e0bd: mov    rax,QWORD PTR [rip+0x18ca85c]        # 3b08920 <vtable for GameCore::Definition::Leader_XP2+0xe2ab8>
    0x223e0c4: add    rax,0x10
    0x223e0c8: mov    QWORD PTR [rbx],rax
    0x223e0cb: lea    r14,[rbx+0x20]
    0x223e0cf: mov    rdi,r14
    0x223e0d2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223e0d7: lea    rdi,[rbx+0x28]
    0x223e0db: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223e0e0: pop    rbx
    0x223e0e1: pop    r14
    0x223e0e3: pop    r15
    0x223e0e5: ret
    0x223e0e6: mov    r15,rax
    0x223e0e9: mov    rdi,r14
    0x223e0ec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223e0f1: jmp    223e0f6
    0x223e0f3: mov    r15,rax
    0x223e0f6: mov    rdi,rbx
    0x223e0f9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223e0fe: mov    rdi,r15
    0x223e101: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223e0b0";
}
// XP2 pending 0x227dc80
GameCore::Definition::Leader_XP2::~Leader_XP2() {
    /* XP2 assembly
    0x227dc80: push   rbx
    0x227dc81: mov    rbx,rdi
    0x227dc84: mov    rax,QWORD PTR [rip+0x188ac95]        # 3b08920 <vtable for GameCore::Definition::Leader_XP2+0xe2ab8>
    0x227dc8b: add    rax,0x10
    0x227dc8f: mov    QWORD PTR [rbx],rax
    0x227dc92: lea    rdi,[rbx+0x28]
    0x227dc96: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227dc9b: lea    rdi,[rbx+0x20]
    0x227dc9f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227dca4: mov    rdi,rbx
    0x227dca7: pop    rbx
    0x227dca8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227dc80";
}
// XP2 pending 0x227dcb0
GameCore::Definition::Leader_XP2::~Leader_XP2() {
    /* XP2 assembly
    0x227dcb0: push   rbx
    0x227dcb1: mov    rbx,rdi
    0x227dcb4: call   1f54cc0 <GameCore::Definition::Leader_XP2::~Leader_XP2()@plt>
    0x227dcb9: mov    rdi,rbx
    0x227dcbc: pop    rbx
    0x227dcbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227dcb0";
}
// XP2 pending 0x223e110
void GameCore::Definition::Leader_XP2::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x223e110: mov    DWORD PTR [rdi+0x10],esi
    0x223e113: ret
    */
    throw "TODO: reconstruct 0x223e110";
}
// XP2 pending 0x22e2a90
void GameCore::Definition::Leader_XP2::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22e2a90: mov    DWORD PTR [rdi+0x14],esi
    0x22e2a93: ret
    */
    throw "TODO: reconstruct 0x22e2a90";
}
// XP2 pending 0x231cd20
const char * GameCore::Definition::Leader_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231cd20: add    rdi,0x20
    0x231cd24: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231cd20";
}
// XP2 pending 0x22017b0
void GameCore::Definition::Leader_XP2::SetLeaderType(const char * leaderType) {
    /* XP2 assembly
    0x22017b0: push   r14
    0x22017b2: push   rbx
    0x22017b3: push   rax
    0x22017b4: mov    rbx,rsi
    0x22017b7: mov    r14,rdi
    0x22017ba: lea    rdi,[r14+0x20]
    0x22017be: test   rbx,rbx
    0x22017c1: je     22017d5
    0x22017c3: mov    rsi,rbx
    0x22017c6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22017cb: mov    rdi,rbx
    0x22017ce: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22017d3: jmp    22017dc
    0x22017d5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22017da: xor    eax,eax
    0x22017dc: mov    DWORD PTR [r14+0x18],eax
    0x22017e0: add    rsp,0x8
    0x22017e4: pop    rbx
    0x22017e5: pop    r14
    0x22017e7: ret
    */
    throw "TODO: reconstruct 0x22017b0";
}
// XP2 pending 0x22017f0
void GameCore::Definition::Leader_XP2::SetMinorCivBonusType(const char * minorCivBonusType) {
    /* XP2 assembly
    0x22017f0: push   r14
    0x22017f2: push   rbx
    0x22017f3: push   rax
    0x22017f4: mov    rbx,rdi
    0x22017f7: test   rsi,rsi
    0x22017fa: je     2201826
    0x22017fc: mov    r14,rsp
    0x22017ff: mov    rdi,r14
    0x2201802: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2201807: add    rbx,0x28
    0x220180b: mov    rdi,rbx
    0x220180e: mov    rsi,r14
    0x2201811: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2201816: mov    rdi,rsp
    0x2201819: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220181e: add    rsp,0x8
    0x2201822: pop    rbx
    0x2201823: pop    r14
    0x2201825: ret
    0x2201826: add    rbx,0x28
    0x220182a: mov    rdi,rbx
    0x220182d: add    rsp,0x8
    0x2201831: pop    rbx
    0x2201832: pop    r14
    0x2201834: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2201839: mov    rbx,rax
    0x220183c: mov    rdi,rsp
    0x220183f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2201844: mov    rdi,rbx
    0x2201847: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22017f0";
}
// XP2 pending 0x223e120
void GameCore::Definition::Leader_XP2::SetIsOceanStart(bool oceanStart) {
    /* XP2 assembly
    0x223e120: mov    al,BYTE PTR [rdi+0x38]
    0x223e123: and    al,0xfe
    0x223e125: or     al,sil
    0x223e128: mov    BYTE PTR [rdi+0x38],al
    0x223e12b: ret
    */
    throw "TODO: reconstruct 0x223e120";
}
// XP2 pending 0x231ccf0
void GameCore::Definition::Leader_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ccf0: push   r14
    0x231ccf2: push   rbx
    0x231ccf3: push   rax
    0x231ccf4: mov    r14,rsi
    0x231ccf7: mov    rbx,rdi
    0x231ccfa: call   1f37860 <GameCore::Definition::Leader_XP2::GetTypeName() const@plt>
    0x231ccff: mov    rdi,rbx
    0x231cd02: mov    rsi,r14
    0x231cd05: mov    rdx,rax
    0x231cd08: add    rsp,0x8
    0x231cd0c: pop    rbx
    0x231cd0d: pop    r14
    0x231cd0f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231ccf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Leader_XP2CollectionBuilder
// XP2 pending 0x2201850
GameCore::Definition::Leader_XP2 * GameCore::Definition::Leader_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2201850: push   r14
    0x2201852: push   rbx
    0x2201853: push   rax
    0x2201854: mov    r14,rdi
    0x2201857: mov    edi,0x40
    0x220185c: call   1e72570 <operator new(unsigned long)@plt>
    0x2201861: mov    rbx,rax
    0x2201864: xorps  xmm0,xmm0
    0x2201867: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x220186b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220186f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2201873: movaps XMMWORD PTR [rbx],xmm0
    0x2201876: mov    rdi,rbx
    0x2201879: call   1f782f0 <GameCore::Definition::Leader_XP2::Leader_XP2()@plt>
    0x220187e: mov    rax,QWORD PTR [r14]
    0x2201881: xor    esi,esi
    0x2201883: mov    rdi,r14
    0x2201886: call   QWORD PTR [rax+0xf8]
    0x220188c: mov    rdi,rbx
    0x220188f: mov    esi,eax
    0x2201891: call   1f412e0 <GameCore::Definition::Leader_XP2::SetDatabaseRowId(int)@plt>
    0x2201896: mov    rax,QWORD PTR [r14]
    0x2201899: mov    esi,0x1
    0x220189e: mov    rdi,r14
    0x22018a1: call   QWORD PTR [rax+0xe8]
    0x22018a7: mov    rdi,rbx
    0x22018aa: mov    rsi,rax
    0x22018ad: call   1f972b0 <GameCore::Definition::Leader_XP2::SetLeaderType(char const*)@plt>
    0x22018b2: mov    rax,QWORD PTR [r14]
    0x22018b5: mov    esi,0x2
    0x22018ba: mov    rdi,r14
    0x22018bd: call   QWORD PTR [rax+0xd0]
    0x22018c3: cmp    eax,0x5
    0x22018c6: jne    22018cf
    0x22018c8: xor    esi,esi
    0x22018ca: mov    rdi,rbx
    0x22018cd: jmp    22018e6
    0x22018cf: mov    rax,QWORD PTR [r14]
    0x22018d2: mov    esi,0x2
    0x22018d7: mov    rdi,r14
    0x22018da: call   QWORD PTR [rax+0xe8]
    0x22018e0: mov    rdi,rbx
    0x22018e3: mov    rsi,rax
    0x22018e6: call   1e69950 <GameCore::Definition::Leader_XP2::SetMinorCivBonusType(char const*)@plt>
    0x22018eb: mov    rax,QWORD PTR [r14]
    0x22018ee: mov    esi,0x3
    0x22018f3: mov    rdi,r14
    0x22018f6: call   QWORD PTR [rax+0xf0]
    0x22018fc: movzx  esi,al
    0x22018ff: mov    rdi,rbx
    0x2201902: call   1e65fb0 <GameCore::Definition::Leader_XP2::SetIsOceanStart(bool)@plt>
    0x2201907: mov    rax,rbx
    0x220190a: add    rsp,0x8
    0x220190e: pop    rbx
    0x220190f: pop    r14
    0x2201911: ret
    0x2201912: mov    r14,rax
    0x2201915: mov    rdi,rbx
    0x2201918: call   1e79f60 <operator delete(void*)@plt>
    0x220191d: mov    rdi,r14
    0x2201920: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2201850";
}
// XP2 pending 0x2201930
const char * GameCore::Definition::Leader_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2201930: lea    rax,[rip+0xc3c173]        # 2e3daaa <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7e8a>
    0x2201937: ret
    */
    throw "TODO: reconstruct 0x2201930";
}
// XP2 pending 0x2201940
const char * GameCore::Definition::Leader_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2201940: lea    rax,[rip+0xc3c184]        # 2e3dacb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7eab>
    0x2201947: ret
    */
    throw "TODO: reconstruct 0x2201940";
}
#endif // XP2 scaffold
