
#if 0 // XP2 scaffold
// GameCore::Definition::Era_XP2
// XP2 pending 0x2232f10
GameCore::Definition::Era_XP2::Era_XP2() {
    /* XP2 assembly
    0x2232f10: push   r14
    0x2232f12: push   rbx
    0x2232f13: push   rax
    0x2232f14: mov    rbx,rdi
    0x2232f17: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2232f1c: mov    rax,QWORD PTR [rip+0x18da855]        # 3b0d778 <vtable for GameCore::Definition::Era_XP2+0xe8ad0>
    0x2232f23: add    rax,0x10
    0x2232f27: mov    QWORD PTR [rbx],rax
    0x2232f2a: lea    rdi,[rbx+0x24]
    0x2232f2e: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2232f33: lea    rdi,[rbx+0x2c]
    0x2232f37: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2232f3c: lea    rdi,[rbx+0x38]
    0x2232f40: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2232f45: add    rsp,0x8
    0x2232f49: pop    rbx
    0x2232f4a: pop    r14
    0x2232f4c: ret
    0x2232f4d: mov    r14,rax
    0x2232f50: mov    rdi,rbx
    0x2232f53: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2232f58: mov    rdi,r14
    0x2232f5b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2232f10";
}
// XP2 pending 0x227bab0
GameCore::Definition::Era_XP2::~Era_XP2() {
    /* XP2 assembly
    0x227bab0: push   rbx
    0x227bab1: mov    rbx,rdi
    0x227bab4: mov    rax,QWORD PTR [rip+0x1891cbd]        # 3b0d778 <vtable for GameCore::Definition::Era_XP2+0xe8ad0>
    0x227babb: add    rax,0x10
    0x227babf: mov    QWORD PTR [rbx],rax
    0x227bac2: lea    rdi,[rbx+0x38]
    0x227bac6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227bacb: mov    rdi,rbx
    0x227bace: pop    rbx
    0x227bacf: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227bab0";
}
// XP2 pending 0x227bae0
GameCore::Definition::Era_XP2::~Era_XP2() {
    /* XP2 assembly
    0x227bae0: push   rbx
    0x227bae1: mov    rbx,rdi
    0x227bae4: call   1e9afe0 <GameCore::Definition::Era_XP2::~Era_XP2()@plt>
    0x227bae9: mov    rdi,rbx
    0x227baec: pop    rbx
    0x227baed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227bae0";
}
// XP2 pending 0x2232f60
void GameCore::Definition::Era_XP2::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2232f60: mov    DWORD PTR [rdi+0x10],esi
    0x2232f63: ret
    */
    throw "TODO: reconstruct 0x2232f60";
}
// XP2 pending 0x22c94d0
void GameCore::Definition::Era_XP2::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22c94d0: mov    DWORD PTR [rdi+0x14],esi
    0x22c94d3: ret
    */
    throw "TODO: reconstruct 0x22c94d0";
}
// XP2 pending 0x231be80
const char * GameCore::Definition::Era_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231be80: add    rdi,0x38
    0x231be84: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231be80";
}
// XP2 pending 0x2232f70
void GameCore::Definition::Era_XP2::SetEraScoreThresholdShift(const GameCore::Optional<int> & eraScoreThresholdShift) {
    /* XP2 assembly
    0x2232f70: add    rdi,0x24
    0x2232f74: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x2232f70";
}
// XP2 pending 0x21f8110
void GameCore::Definition::Era_XP2::SetEraType(const char * eraType) {
    /* XP2 assembly
    0x21f8110: push   r14
    0x21f8112: push   rbx
    0x21f8113: push   rax
    0x21f8114: mov    rbx,rsi
    0x21f8117: mov    r14,rdi
    0x21f811a: lea    rdi,[r14+0x38]
    0x21f811e: test   rbx,rbx
    0x21f8121: je     21f8135
    0x21f8123: mov    rsi,rbx
    0x21f8126: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f812b: mov    rdi,rbx
    0x21f812e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f8133: jmp    21f813c
    0x21f8135: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f813a: xor    eax,eax
    0x21f813c: mov    DWORD PTR [r14+0x18],eax
    0x21f8140: add    rsp,0x8
    0x21f8144: pop    rbx
    0x21f8145: pop    r14
    0x21f8147: ret
    */
    throw "TODO: reconstruct 0x21f8110";
}
// XP2 pending 0x2232f80
void GameCore::Definition::Era_XP2::SetGrievanceDecayRate(int32 grievanceDecayRate) {
    /* XP2 assembly
    0x2232f80: mov    DWORD PTR [rdi+0x1c],esi
    0x2232f83: ret
    */
    throw "TODO: reconstruct 0x2232f80";
}
// XP2 pending 0x2232f90
void GameCore::Definition::Era_XP2::SetTensionDecayRate(int32 tensionDecayRate) {
    /* XP2 assembly
    0x2232f90: mov    DWORD PTR [rdi+0x20],esi
    0x2232f93: ret
    */
    throw "TODO: reconstruct 0x2232f90";
}
// XP2 pending 0x2232fa0
void GameCore::Definition::Era_XP2::SetTradeRouteMinimumEndTurnChange(const GameCore::Optional<int> & tradeRouteMinimumEndTurnChange) {
    /* XP2 assembly
    0x2232fa0: add    rdi,0x2c
    0x2232fa4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x2232fa0";
}
// XP2 pending 0x231be50
void GameCore::Definition::Era_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231be50: push   r14
    0x231be52: push   rbx
    0x231be53: push   rax
    0x231be54: mov    r14,rsi
    0x231be57: mov    rbx,rdi
    0x231be5a: call   1e9f200 <GameCore::Definition::Era_XP2::GetTypeName() const@plt>
    0x231be5f: mov    rdi,rbx
    0x231be62: mov    rsi,r14
    0x231be65: mov    rdx,rax
    0x231be68: add    rsp,0x8
    0x231be6c: pop    rbx
    0x231be6d: pop    r14
    0x231be6f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231be50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Era_XP2CollectionBuilder
// XP2 pending 0x21f8150
GameCore::Definition::Era_XP2 * GameCore::Definition::Era_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f8150: push   r15
    0x21f8152: push   r14
    0x21f8154: push   rbx
    0x21f8155: sub    rsp,0x10
    0x21f8159: mov    rbx,rdi
    0x21f815c: mov    edi,0x40
    0x21f8161: call   1e72570 <operator new(unsigned long)@plt>
    0x21f8166: mov    r14,rax
    0x21f8169: xorps  xmm0,xmm0
    0x21f816c: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21f8171: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f8176: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f817b: movaps XMMWORD PTR [r14],xmm0
    0x21f817f: mov    rdi,r14
    0x21f8182: call   1ef02f0 <GameCore::Definition::Era_XP2::Era_XP2()@plt>
    0x21f8187: mov    rax,QWORD PTR [rbx]
    0x21f818a: xor    esi,esi
    0x21f818c: mov    rdi,rbx
    0x21f818f: call   QWORD PTR [rax+0xf8]
    0x21f8195: mov    rdi,r14
    0x21f8198: mov    esi,eax
    0x21f819a: call   1fa7730 <GameCore::Definition::Era_XP2::SetDatabaseRowId(int)@plt>
    0x21f819f: mov    rax,QWORD PTR [rbx]
    0x21f81a2: mov    esi,0x1
    0x21f81a7: mov    rdi,rbx
    0x21f81aa: call   QWORD PTR [rax+0xd0]
    0x21f81b0: cmp    eax,0x5
    0x21f81b3: jne    21f81cf
    0x21f81b5: mov    QWORD PTR [rsp],0x0
    0x21f81bd: lea    r15,[rsp+0x8]
    0x21f81c2: mov    rsi,rsp
    0x21f81c5: mov    rdi,r15
    0x21f81c8: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21f81cd: jmp    21f81f3
    0x21f81cf: mov    rax,QWORD PTR [rbx]
    0x21f81d2: mov    esi,0x1
    0x21f81d7: mov    rdi,rbx
    0x21f81da: call   QWORD PTR [rax+0xf8]
    0x21f81e0: mov    DWORD PTR [rsp],eax
    0x21f81e3: lea    r15,[rsp+0x8]
    0x21f81e8: mov    rsi,rsp
    0x21f81eb: mov    rdi,r15
    0x21f81ee: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21f81f3: mov    rdi,r14
    0x21f81f6: mov    rsi,r15
    0x21f81f9: call   1ee8160 <GameCore::Definition::Era_XP2::SetEraScoreThresholdShift(GameCore::Optional<int> const&)@plt>
    0x21f81fe: mov    rax,QWORD PTR [rbx]
    0x21f8201: mov    esi,0x2
    0x21f8206: mov    rdi,rbx
    0x21f8209: call   QWORD PTR [rax+0xe8]
    0x21f820f: mov    rdi,r14
    0x21f8212: mov    rsi,rax
    0x21f8215: call   1f2ead0 <GameCore::Definition::Era_XP2::SetEraType(char const*)@plt>
    0x21f821a: mov    rax,QWORD PTR [rbx]
    0x21f821d: mov    esi,0x3
    0x21f8222: mov    rdi,rbx
    0x21f8225: call   QWORD PTR [rax+0xf8]
    0x21f822b: mov    rdi,r14
    0x21f822e: mov    esi,eax
    0x21f8230: call   1f87bd0 <GameCore::Definition::Era_XP2::SetGrievanceDecayRate(int)@plt>
    0x21f8235: mov    rax,QWORD PTR [rbx]
    0x21f8238: mov    esi,0x4
    0x21f823d: mov    rdi,rbx
    0x21f8240: call   QWORD PTR [rax+0xf8]
    0x21f8246: mov    rdi,r14
    0x21f8249: mov    esi,eax
    0x21f824b: call   1f01900 <GameCore::Definition::Era_XP2::SetTensionDecayRate(int)@plt>
    0x21f8250: mov    rax,QWORD PTR [rbx]
    0x21f8253: mov    esi,0x5
    0x21f8258: mov    rdi,rbx
    0x21f825b: call   QWORD PTR [rax+0xd0]
    0x21f8261: cmp    eax,0x5
    0x21f8264: jne    21f8280
    0x21f8266: mov    QWORD PTR [rsp],0x0
    0x21f826e: lea    rbx,[rsp+0x8]
    0x21f8273: mov    rsi,rsp
    0x21f8276: mov    rdi,rbx
    0x21f8279: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21f827e: jmp    21f82a4
    0x21f8280: mov    rax,QWORD PTR [rbx]
    0x21f8283: mov    esi,0x5
    0x21f8288: mov    rdi,rbx
    0x21f828b: call   QWORD PTR [rax+0xf8]
    0x21f8291: mov    DWORD PTR [rsp],eax
    0x21f8294: lea    rbx,[rsp+0x8]
    0x21f8299: mov    rsi,rsp
    0x21f829c: mov    rdi,rbx
    0x21f829f: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21f82a4: mov    rdi,r14
    0x21f82a7: mov    rsi,rbx
    0x21f82aa: call   1f4b980 <GameCore::Definition::Era_XP2::SetTradeRouteMinimumEndTurnChange(GameCore::Optional<int> const&)@plt>
    0x21f82af: mov    rax,r14
    0x21f82b2: add    rsp,0x10
    0x21f82b6: pop    rbx
    0x21f82b7: pop    r14
    0x21f82b9: pop    r15
    0x21f82bb: ret
    0x21f82bc: mov    rbx,rax
    0x21f82bf: mov    rdi,r14
    0x21f82c2: call   1e79f60 <operator delete(void*)@plt>
    0x21f82c7: mov    rdi,rbx
    0x21f82ca: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f8150";
}
// XP2 pending 0x21f82d0
const char * GameCore::Definition::Era_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f82d0: lea    rax,[rip+0xc425c7]        # 2e3a89e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4c7e>
    0x21f82d7: ret
    */
    throw "TODO: reconstruct 0x21f82d0";
}
// XP2 pending 0x21f82e0
const char * GameCore::Definition::Era_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f82e0: lea    rax,[rip+0xc425d5]        # 2e3a8bc <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4c9c>
    0x21f82e7: ret
    */
    throw "TODO: reconstruct 0x21f82e0";
}
#endif // XP2 scaffold
