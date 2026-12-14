
#if 0 // XP2 scaffold
// GameCore::Definition::UnitRetreat_XP1
// XP2 pending 0x2276ca0
GameCore::Definition::UnitRetreat_XP1::UnitRetreat_XP1() {
    /* XP2 assembly
    0x2276ca0: push   r15
    0x2276ca2: push   r14
    0x2276ca4: push   r13
    0x2276ca6: push   r12
    0x2276ca8: push   rbx
    0x2276ca9: mov    rbx,rdi
    0x2276cac: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2276cb1: mov    rax,QWORD PTR [rip+0x18a26b0]        # 3b19368 <vtable for GameCore::Definition::UnitRetreat_XP1+0xf1240>
    0x2276cb8: add    rax,0x10
    0x2276cbc: mov    QWORD PTR [rbx],rax
    0x2276cbf: lea    r14,[rbx+0x28]
    0x2276cc3: mov    rdi,r14
    0x2276cc6: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2276ccb: lea    r15,[rbx+0x30]
    0x2276ccf: mov    rdi,r15
    0x2276cd2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2276cd7: lea    r13,[rbx+0x38]
    0x2276cdb: mov    rdi,r13
    0x2276cde: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2276ce3: lea    rdi,[rbx+0x48]
    0x2276ce7: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2276cec: pop    rbx
    0x2276ced: pop    r12
    0x2276cef: pop    r13
    0x2276cf1: pop    r14
    0x2276cf3: pop    r15
    0x2276cf5: ret
    0x2276cf6: mov    r12,rax
    0x2276cf9: mov    rdi,r13
    0x2276cfc: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2276d01: jmp    2276d06
    0x2276d03: mov    r12,rax
    0x2276d06: mov    rdi,r15
    0x2276d09: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2276d0e: jmp    2276d13
    0x2276d10: mov    r12,rax
    0x2276d13: mov    rdi,r14
    0x2276d16: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2276d1b: jmp    2276d20
    0x2276d1d: mov    r12,rax
    0x2276d20: mov    rdi,rbx
    0x2276d23: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2276d28: mov    rdi,r12
    0x2276d2b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2276ca0";
}
// XP2 pending 0x22819e0
GameCore::Definition::UnitRetreat_XP1::~UnitRetreat_XP1() {
    /* XP2 assembly
    0x22819e0: push   rbx
    0x22819e1: mov    rbx,rdi
    0x22819e4: mov    rax,QWORD PTR [rip+0x189797d]        # 3b19368 <vtable for GameCore::Definition::UnitRetreat_XP1+0xf1240>
    0x22819eb: add    rax,0x10
    0x22819ef: mov    QWORD PTR [rbx],rax
    0x22819f2: lea    rdi,[rbx+0x48]
    0x22819f6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22819fb: lea    rdi,[rbx+0x38]
    0x22819ff: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281a04: lea    rdi,[rbx+0x30]
    0x2281a08: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281a0d: lea    rdi,[rbx+0x28]
    0x2281a11: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281a16: mov    rdi,rbx
    0x2281a19: pop    rbx
    0x2281a1a: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x22819e0";
}
// XP2 pending 0x2281a20
GameCore::Definition::UnitRetreat_XP1::~UnitRetreat_XP1() {
    /* XP2 assembly
    0x2281a20: push   rbx
    0x2281a21: mov    rbx,rdi
    0x2281a24: call   1f90950 <GameCore::Definition::UnitRetreat_XP1::~UnitRetreat_XP1()@plt>
    0x2281a29: mov    rdi,rbx
    0x2281a2c: pop    rbx
    0x2281a2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2281a20";
}
// XP2 pending 0x2276d30
void GameCore::Definition::UnitRetreat_XP1::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2276d30: mov    DWORD PTR [rdi+0x10],esi
    0x2276d33: ret
    */
    throw "TODO: reconstruct 0x2276d30";
}
// XP2 pending 0x2316a60
void GameCore::Definition::UnitRetreat_XP1::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x2316a60: mov    DWORD PTR [rdi+0x14],esi
    0x2316a63: ret
    */
    throw "TODO: reconstruct 0x2316a60";
}
// XP2 pending 0x221df90
void GameCore::Definition::UnitRetreat_XP1::SetBuildingType(const char * buildingType) {
    /* XP2 assembly
    0x221df90: push   r15
    0x221df92: push   r14
    0x221df94: push   rbx
    0x221df95: sub    rsp,0x10
    0x221df99: mov    rbx,rsi
    0x221df9c: mov    r14,rdi
    0x221df9f: test   rbx,rbx
    0x221dfa2: je     221dfd4
    0x221dfa4: lea    r15,[rsp+0x8]
    0x221dfa9: mov    rdi,r15
    0x221dfac: mov    rsi,rbx
    0x221dfaf: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221dfb4: lea    rdi,[r14+0x38]
    0x221dfb8: mov    rsi,r15
    0x221dfbb: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221dfc0: lea    rdi,[rsp+0x8]
    0x221dfc5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221dfca: mov    rdi,rbx
    0x221dfcd: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221dfd2: jmp    221dfdf
    0x221dfd4: lea    rdi,[r14+0x38]
    0x221dfd8: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221dfdd: xor    eax,eax
    0x221dfdf: mov    DWORD PTR [r14+0x20],eax
    0x221dfe3: add    rsp,0x10
    0x221dfe7: pop    rbx
    0x221dfe8: pop    r14
    0x221dfea: pop    r15
    0x221dfec: ret
    0x221dfed: mov    rbx,rax
    0x221dff0: lea    rdi,[rsp+0x8]
    0x221dff5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221dffa: mov    rdi,rbx
    0x221dffd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221df90";
}
// XP2 pending 0x221e010
void GameCore::Definition::UnitRetreat_XP1::SetImprovementType(const char * improvementType) {
    /* XP2 assembly
    0x221e010: push   r15
    0x221e012: push   r14
    0x221e014: push   rbx
    0x221e015: sub    rsp,0x10
    0x221e019: mov    rbx,rsi
    0x221e01c: mov    r14,rdi
    0x221e01f: test   rbx,rbx
    0x221e022: je     221e054
    0x221e024: lea    r15,[rsp+0x8]
    0x221e029: mov    rdi,r15
    0x221e02c: mov    rsi,rbx
    0x221e02f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221e034: lea    rdi,[r14+0x48]
    0x221e038: mov    rsi,r15
    0x221e03b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221e040: lea    rdi,[rsp+0x8]
    0x221e045: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221e04a: mov    rdi,rbx
    0x221e04d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221e052: jmp    221e05f
    0x221e054: lea    rdi,[r14+0x48]
    0x221e058: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221e05d: xor    eax,eax
    0x221e05f: mov    DWORD PTR [r14+0x24],eax
    0x221e063: add    rsp,0x10
    0x221e067: pop    rbx
    0x221e068: pop    r14
    0x221e06a: pop    r15
    0x221e06c: ret
    0x221e06d: mov    rbx,rax
    0x221e070: lea    rdi,[rsp+0x8]
    0x221e075: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221e07a: mov    rdi,rbx
    0x221e07d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221e010";
}
// XP2 pending 0x221e090
void GameCore::Definition::UnitRetreat_XP1::SetUnitRetreatType(const char * unitRetreatType) {
    /* XP2 assembly
    0x221e090: push   r14
    0x221e092: push   rbx
    0x221e093: push   rax
    0x221e094: mov    rbx,rsi
    0x221e097: mov    r14,rdi
    0x221e09a: lea    rdi,[r14+0x28]
    0x221e09e: test   rbx,rbx
    0x221e0a1: je     221e0b5
    0x221e0a3: mov    rsi,rbx
    0x221e0a6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221e0ab: mov    rdi,rbx
    0x221e0ae: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221e0b3: jmp    221e0bc
    0x221e0b5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221e0ba: xor    eax,eax
    0x221e0bc: mov    DWORD PTR [r14+0x18],eax
    0x221e0c0: add    rsp,0x8
    0x221e0c4: pop    rbx
    0x221e0c5: pop    r14
    0x221e0c7: ret
    */
    throw "TODO: reconstruct 0x221e090";
}
// XP2 pending 0x221e0d0
void GameCore::Definition::UnitRetreat_XP1::SetUnitType(const char * unitType) {
    /* XP2 assembly
    0x221e0d0: push   r14
    0x221e0d2: push   rbx
    0x221e0d3: push   rax
    0x221e0d4: mov    rbx,rsi
    0x221e0d7: mov    r14,rdi
    0x221e0da: lea    rdi,[r14+0x30]
    0x221e0de: test   rbx,rbx
    0x221e0e1: je     221e0f5
    0x221e0e3: mov    rsi,rbx
    0x221e0e6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221e0eb: mov    rdi,rbx
    0x221e0ee: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221e0f3: jmp    221e0fc
    0x221e0f5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221e0fa: xor    eax,eax
    0x221e0fc: mov    DWORD PTR [r14+0x1c],eax
    0x221e100: add    rsp,0x8
    0x221e104: pop    rbx
    0x221e105: pop    r14
    0x221e107: ret
    */
    throw "TODO: reconstruct 0x221e0d0";
}
// XP2 pending 0x231f200
void GameCore::Definition::UnitRetreat_XP1::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231f200: ret
    */
    throw "TODO: reconstruct 0x231f200";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitRetreat_XP1CollectionBuilder
// XP2 pending 0x221e110
GameCore::Definition::UnitRetreat_XP1 * GameCore::Definition::UnitRetreat_XP1CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221e110: push   r14
    0x221e112: push   rbx
    0x221e113: push   rax
    0x221e114: mov    r14,rdi
    0x221e117: mov    edi,0x58
    0x221e11c: call   1e72570 <operator new(unsigned long)@plt>
    0x221e121: mov    rbx,rax
    0x221e124: xorps  xmm0,xmm0
    0x221e127: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x221e12b: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x221e12f: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221e133: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221e137: movaps XMMWORD PTR [rbx],xmm0
    0x221e13a: mov    QWORD PTR [rbx+0x50],0x0
    0x221e142: mov    rdi,rbx
    0x221e145: call   1fb2430 <GameCore::Definition::UnitRetreat_XP1::UnitRetreat_XP1()@plt>
    0x221e14a: mov    rax,QWORD PTR [r14]
    0x221e14d: xor    esi,esi
    0x221e14f: mov    rdi,r14
    0x221e152: call   QWORD PTR [rax+0xf8]
    0x221e158: mov    rdi,rbx
    0x221e15b: mov    esi,eax
    0x221e15d: call   1e118e0 <GameCore::Definition::UnitRetreat_XP1::SetDatabaseRowId(int)@plt>
    0x221e162: mov    rax,QWORD PTR [r14]
    0x221e165: mov    esi,0x1
    0x221e16a: mov    rdi,r14
    0x221e16d: call   QWORD PTR [rax+0xd0]
    0x221e173: cmp    eax,0x5
    0x221e176: jne    221e17f
    0x221e178: xor    esi,esi
    0x221e17a: mov    rdi,rbx
    0x221e17d: jmp    221e196
    0x221e17f: mov    rax,QWORD PTR [r14]
    0x221e182: mov    esi,0x1
    0x221e187: mov    rdi,r14
    0x221e18a: call   QWORD PTR [rax+0xe8]
    0x221e190: mov    rdi,rbx
    0x221e193: mov    rsi,rax
    0x221e196: call   1e623e0 <GameCore::Definition::UnitRetreat_XP1::SetBuildingType(char const*)@plt>
    0x221e19b: mov    rax,QWORD PTR [r14]
    0x221e19e: mov    esi,0x2
    0x221e1a3: mov    rdi,r14
    0x221e1a6: call   QWORD PTR [rax+0xd0]
    0x221e1ac: cmp    eax,0x5
    0x221e1af: jne    221e1b8
    0x221e1b1: xor    esi,esi
    0x221e1b3: mov    rdi,rbx
    0x221e1b6: jmp    221e1cf
    0x221e1b8: mov    rax,QWORD PTR [r14]
    0x221e1bb: mov    esi,0x2
    0x221e1c0: mov    rdi,r14
    0x221e1c3: call   QWORD PTR [rax+0xe8]
    0x221e1c9: mov    rdi,rbx
    0x221e1cc: mov    rsi,rax
    0x221e1cf: call   1fa8dc0 <GameCore::Definition::UnitRetreat_XP1::SetImprovementType(char const*)@plt>
    0x221e1d4: mov    rax,QWORD PTR [r14]
    0x221e1d7: mov    esi,0x3
    0x221e1dc: mov    rdi,r14
    0x221e1df: call   QWORD PTR [rax+0xe8]
    0x221e1e5: mov    rdi,rbx
    0x221e1e8: mov    rsi,rax
    0x221e1eb: call   1ee1970 <GameCore::Definition::UnitRetreat_XP1::SetUnitRetreatType(char const*)@plt>
    0x221e1f0: mov    rax,QWORD PTR [r14]
    0x221e1f3: mov    esi,0x4
    0x221e1f8: mov    rdi,r14
    0x221e1fb: call   QWORD PTR [rax+0xe8]
    0x221e201: mov    rdi,rbx
    0x221e204: mov    rsi,rax
    0x221e207: call   1f2c2e0 <GameCore::Definition::UnitRetreat_XP1::SetUnitType(char const*)@plt>
    0x221e20c: mov    rax,rbx
    0x221e20f: add    rsp,0x8
    0x221e213: pop    rbx
    0x221e214: pop    r14
    0x221e216: ret
    0x221e217: mov    r14,rax
    0x221e21a: mov    rdi,rbx
    0x221e21d: call   1e79f60 <operator delete(void*)@plt>
    0x221e222: mov    rdi,r14
    0x221e225: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221e110";
}
// XP2 pending 0x221e230
const char * GameCore::Definition::UnitRetreat_XP1CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221e230: lea    rax,[rip+0xc25117]        # 2e4334e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd72e>
    0x221e237: ret
    */
    throw "TODO: reconstruct 0x221e230";
}
// XP2 pending 0x221e240
const char * GameCore::Definition::UnitRetreat_XP1CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221e240: lea    rax,[rip+0xc2512d]        # 2e43374 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd754>
    0x221e247: ret
    */
    throw "TODO: reconstruct 0x221e240";
}
#endif // XP2 scaffold
