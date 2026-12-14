
#if 0 // XP2 scaffold
// GameCore::Definition::Feature_AdjacentYield
// XP2 pending 0x2234970
GameCore::Definition::Feature_AdjacentYield::Feature_AdjacentYield() {
    /* XP2 assembly
    0x2234970: push   r15
    0x2234972: push   r14
    0x2234974: push   rbx
    0x2234975: mov    rbx,rdi
    0x2234978: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223497d: mov    rax,QWORD PTR [rip+0x18d92c4]        # 3b0dc48 <vtable for GameCore::Definition::Feature_AdjacentYield+0xe8de0>
    0x2234984: add    rax,0x10
    0x2234988: mov    QWORD PTR [rbx],rax
    0x223498b: lea    r14,[rbx+0x20]
    0x223498f: mov    rdi,r14
    0x2234992: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2234997: lea    rdi,[rbx+0x28]
    0x223499b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22349a0: pop    rbx
    0x22349a1: pop    r14
    0x22349a3: pop    r15
    0x22349a5: ret
    0x22349a6: mov    r15,rax
    0x22349a9: mov    rdi,r14
    0x22349ac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22349b1: jmp    22349b6
    0x22349b3: mov    r15,rax
    0x22349b6: mov    rdi,rbx
    0x22349b9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22349be: mov    rdi,r15
    0x22349c1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2234970";
}
// XP2 pending 0x227beb0
GameCore::Definition::Feature_AdjacentYield::~Feature_AdjacentYield() {
    /* XP2 assembly
    0x227beb0: push   rbx
    0x227beb1: mov    rbx,rdi
    0x227beb4: mov    rax,QWORD PTR [rip+0x1891d8d]        # 3b0dc48 <vtable for GameCore::Definition::Feature_AdjacentYield+0xe8de0>
    0x227bebb: add    rax,0x10
    0x227bebf: mov    QWORD PTR [rbx],rax
    0x227bec2: lea    rdi,[rbx+0x28]
    0x227bec6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227becb: lea    rdi,[rbx+0x20]
    0x227becf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227bed4: mov    rdi,rbx
    0x227bed7: pop    rbx
    0x227bed8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227beb0";
}
// XP2 pending 0x227bee0
GameCore::Definition::Feature_AdjacentYield::~Feature_AdjacentYield() {
    /* XP2 assembly
    0x227bee0: push   rbx
    0x227bee1: mov    rbx,rdi
    0x227bee4: call   1e96cd0 <GameCore::Definition::Feature_AdjacentYield::~Feature_AdjacentYield()@plt>
    0x227bee9: mov    rdi,rbx
    0x227beec: pop    rbx
    0x227beed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227bee0";
}
// XP2 pending 0x2292ae0
int32 GameCore::Definition::Feature_AdjacentYield::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2292ae0: mov    eax,DWORD PTR [rdi+0x10]
    0x2292ae3: ret
    */
    throw "TODO: reconstruct 0x2292ae0";
}
// XP2 pending 0x22349d0
void GameCore::Definition::Feature_AdjacentYield::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22349d0: mov    DWORD PTR [rdi+0x10],esi
    0x22349d3: ret
    */
    throw "TODO: reconstruct 0x22349d0";
}
// XP2 pending 0x22cb3f0
void GameCore::Definition::Feature_AdjacentYield::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22cb3f0: mov    DWORD PTR [rdi+0x14],esi
    0x22cb3f3: ret
    */
    throw "TODO: reconstruct 0x22cb3f0";
}
// XP2 pending 0x21f9220
void GameCore::Definition::Feature_AdjacentYield::SetFeatureType(const char * featureType) {
    /* XP2 assembly
    0x21f9220: add    rdi,0x20
    0x21f9224: test   rsi,rsi
    0x21f9227: je     21f922e
    0x21f9229: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f922e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f9220";
}
// XP2 pending 0x22349e0
void GameCore::Definition::Feature_AdjacentYield::SetYieldChange(int32 yieldChange) {
    /* XP2 assembly
    0x22349e0: mov    DWORD PTR [rdi+0x18],esi
    0x22349e3: ret
    */
    throw "TODO: reconstruct 0x22349e0";
}
// XP2 pending 0x21f9240
void GameCore::Definition::Feature_AdjacentYield::SetYieldType(const char * yieldType) {
    /* XP2 assembly
    0x21f9240: add    rdi,0x28
    0x21f9244: test   rsi,rsi
    0x21f9247: je     21f924e
    0x21f9249: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f924e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f9240";
}
// XP2 pending 0x2293970
void GameCore::Definition::Feature_AdjacentYield::SetYieldReference(const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2293970: mov    QWORD PTR [rdi+0x30],rsi
    0x2293974: ret
    */
    throw "TODO: reconstruct 0x2293970";
}
// XP2 pending 0x231bf30
void GameCore::Definition::Feature_AdjacentYield::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231bf30: ret
    */
    throw "TODO: reconstruct 0x231bf30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Feature_AdjacentYieldCollectionBuilder
// XP2 pending 0x21f9260
GameCore::Definition::Feature_AdjacentYield * GameCore::Definition::Feature_AdjacentYieldCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f9260: push   r14
    0x21f9262: push   rbx
    0x21f9263: push   rax
    0x21f9264: mov    r14,rdi
    0x21f9267: mov    edi,0x38
    0x21f926c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f9271: mov    rbx,rax
    0x21f9274: xorps  xmm0,xmm0
    0x21f9277: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f927b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f927f: movaps XMMWORD PTR [rbx],xmm0
    0x21f9282: mov    QWORD PTR [rbx+0x30],0x0
    0x21f928a: mov    rdi,rbx
    0x21f928d: call   1e68180 <GameCore::Definition::Feature_AdjacentYield::Feature_AdjacentYield()@plt>
    0x21f9292: mov    rax,QWORD PTR [r14]
    0x21f9295: xor    esi,esi
    0x21f9297: mov    rdi,r14
    0x21f929a: call   QWORD PTR [rax+0xf8]
    0x21f92a0: mov    rdi,rbx
    0x21f92a3: mov    esi,eax
    0x21f92a5: call   1f15a20 <GameCore::Definition::Feature_AdjacentYield::SetDatabaseRowId(int)@plt>
    0x21f92aa: mov    rax,QWORD PTR [r14]
    0x21f92ad: mov    esi,0x1
    0x21f92b2: mov    rdi,r14
    0x21f92b5: call   QWORD PTR [rax+0xe8]
    0x21f92bb: mov    rdi,rbx
    0x21f92be: mov    rsi,rax
    0x21f92c1: call   1e5a030 <GameCore::Definition::Feature_AdjacentYield::SetFeatureType(char const*)@plt>
    0x21f92c6: mov    rax,QWORD PTR [r14]
    0x21f92c9: mov    esi,0x2
    0x21f92ce: mov    rdi,r14
    0x21f92d1: call   QWORD PTR [rax+0xf8]
    0x21f92d7: mov    rdi,rbx
    0x21f92da: mov    esi,eax
    0x21f92dc: call   1ebb510 <GameCore::Definition::Feature_AdjacentYield::SetYieldChange(int)@plt>
    0x21f92e1: mov    rax,QWORD PTR [r14]
    0x21f92e4: mov    esi,0x3
    0x21f92e9: mov    rdi,r14
    0x21f92ec: call   QWORD PTR [rax+0xe8]
    0x21f92f2: mov    rdi,rbx
    0x21f92f5: mov    rsi,rax
    0x21f92f8: call   1e4aa80 <GameCore::Definition::Feature_AdjacentYield::SetYieldType(char const*)@plt>
    0x21f92fd: mov    rax,rbx
    0x21f9300: add    rsp,0x8
    0x21f9304: pop    rbx
    0x21f9305: pop    r14
    0x21f9307: ret
    0x21f9308: mov    r14,rax
    0x21f930b: mov    rdi,rbx
    0x21f930e: call   1e79f60 <operator delete(void*)@plt>
    0x21f9313: mov    rdi,r14
    0x21f9316: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f9260";
}
// XP2 pending 0x21f9320
const char * GameCore::Definition::Feature_AdjacentYieldCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f9320: lea    rax,[rip+0xc41ab2]        # 2e3add9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x51b9>
    0x21f9327: ret
    */
    throw "TODO: reconstruct 0x21f9320";
}
// XP2 pending 0x21f9330
const char * GameCore::Definition::Feature_AdjacentYieldCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f9330: lea    rax,[rip+0xc41ace]        # 2e3ae05 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x51e5>
    0x21f9337: ret
    */
    throw "TODO: reconstruct 0x21f9330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Feature_AdjacentYieldYieldReferencePropertyBuilder
// XP2 pending 0x2293930
const char * GameCore::Definition::Feature_AdjacentYieldYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2293930: lea    rax,[rip+0xbb90b6]        # 2e4c9ed <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x16dcd>
    0x2293937: ret
    */
    throw "TODO: reconstruct 0x2293930";
}
// XP2 pending 0x2293960
void GameCore::Definition::Feature_AdjacentYieldYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Feature_AdjacentYield * feature_AdjacentYield, const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2293960: jmp    1e78530 <GameCore::Definition::Feature_AdjacentYield::SetYieldReference(GameCore::Definition::Yield const*)@plt>
    */
    throw "TODO: reconstruct 0x2293960";
}
#endif // XP2 scaffold
