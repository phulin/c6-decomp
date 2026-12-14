
#if 0 // XP2 scaffold
// GameCore::Definition::ResourceCorporation
// XP2 pending 0x226c390
GameCore::Definition::ResourceCorporation::ResourceCorporation() {
    /* XP2 assembly
    0x226c390: push   r15
    0x226c392: push   r14
    0x226c394: push   r12
    0x226c396: push   rbx
    0x226c397: push   rax
    0x226c398: mov    rbx,rdi
    0x226c39b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226c3a0: mov    rax,QWORD PTR [rip+0x18af099]        # 3b1b440 <vtable for GameCore::Definition::ResourceCorporation+0xf4358>
    0x226c3a7: add    rax,0x10
    0x226c3ab: mov    QWORD PTR [rbx],rax
    0x226c3ae: lea    r14,[rbx+0x20]
    0x226c3b2: mov    rdi,r14
    0x226c3b5: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226c3ba: lea    r12,[rbx+0x28]
    0x226c3be: mov    rdi,r12
    0x226c3c1: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226c3c6: lea    rdi,[rbx+0x38]
    0x226c3ca: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226c3cf: add    rsp,0x8
    0x226c3d3: pop    rbx
    0x226c3d4: pop    r12
    0x226c3d6: pop    r14
    0x226c3d8: pop    r15
    0x226c3da: ret
    0x226c3db: mov    r15,rax
    0x226c3de: mov    rdi,r12
    0x226c3e1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x226c3e6: jmp    226c3eb
    0x226c3e8: mov    r15,rax
    0x226c3eb: mov    rdi,r14
    0x226c3ee: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226c3f3: jmp    226c3f8
    0x226c3f5: mov    r15,rax
    0x226c3f8: mov    rdi,rbx
    0x226c3fb: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226c400: mov    rdi,r15
    0x226c403: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226c390";
}
// XP2 pending 0x227fcc0
GameCore::Definition::ResourceCorporation::~ResourceCorporation() {
    /* XP2 assembly
    0x227fcc0: push   rbx
    0x227fcc1: mov    rbx,rdi
    0x227fcc4: mov    rax,QWORD PTR [rip+0x189b775]        # 3b1b440 <vtable for GameCore::Definition::ResourceCorporation+0xf4358>
    0x227fccb: add    rax,0x10
    0x227fccf: mov    QWORD PTR [rbx],rax
    0x227fcd2: lea    rdi,[rbx+0x38]
    0x227fcd6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227fcdb: lea    rdi,[rbx+0x28]
    0x227fcdf: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227fce4: lea    rdi,[rbx+0x20]
    0x227fce8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227fced: mov    rdi,rbx
    0x227fcf0: pop    rbx
    0x227fcf1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227fcc0";
}
// XP2 pending 0x227fd00
GameCore::Definition::ResourceCorporation::~ResourceCorporation() {
    /* XP2 assembly
    0x227fd00: push   rbx
    0x227fd01: mov    rbx,rdi
    0x227fd04: call   1e8ca20 <GameCore::Definition::ResourceCorporation::~ResourceCorporation()@plt>
    0x227fd09: mov    rdi,rbx
    0x227fd0c: pop    rbx
    0x227fd0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227fd00";
}
// XP2 pending 0x226c410
void GameCore::Definition::ResourceCorporation::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x226c410: mov    DWORD PTR [rdi+0x10],esi
    0x226c413: ret
    */
    throw "TODO: reconstruct 0x226c410";
}
// XP2 pending 0x22ffa10
void GameCore::Definition::ResourceCorporation::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22ffa10: mov    DWORD PTR [rdi+0x14],esi
    0x22ffa13: ret
    */
    throw "TODO: reconstruct 0x22ffa10";
}
// XP2 pending 0x22fff40
uint32 GameCore::Definition::ResourceCorporation::GetTypeHash() const {
    /* XP2 assembly
    0x22fff40: mov    eax,DWORD PTR [rdi+0x18]
    0x22fff43: ret
    */
    throw "TODO: reconstruct 0x22fff40";
}
// XP2 pending 0x231e010
const char * GameCore::Definition::ResourceCorporation::GetTypeName() const {
    /* XP2 assembly
    0x231e010: add    rdi,0x20
    0x231e014: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231e010";
}
// XP2 pending 0x2215540
void GameCore::Definition::ResourceCorporation::SetResourceEffect(const char * resourceEffect) {
    /* XP2 assembly
    0x2215540: push   r14
    0x2215542: push   rbx
    0x2215543: push   rax
    0x2215544: mov    rbx,rdi
    0x2215547: test   rsi,rsi
    0x221554a: je     2215576
    0x221554c: mov    r14,rsp
    0x221554f: mov    rdi,r14
    0x2215552: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2215557: add    rbx,0x28
    0x221555b: mov    rdi,rbx
    0x221555e: mov    rsi,r14
    0x2215561: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2215566: mov    rdi,rsp
    0x2215569: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221556e: add    rsp,0x8
    0x2215572: pop    rbx
    0x2215573: pop    r14
    0x2215575: ret
    0x2215576: add    rbx,0x28
    0x221557a: mov    rdi,rbx
    0x221557d: add    rsp,0x8
    0x2215581: pop    rbx
    0x2215582: pop    r14
    0x2215584: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2215589: mov    rbx,rax
    0x221558c: mov    rdi,rsp
    0x221558f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2215594: mov    rdi,rbx
    0x2215597: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2215540";
}
// XP2 pending 0x2d98840
const char * GameCore::Definition::ResourceCorporation::GetResourceEffectTExt() const {
    /* XP2 assembly
    0x2d98840: push   rbx
    0x2d98841: mov    rbx,rdi
    0x2d98844: add    rbx,0x38
    0x2d98848: mov    rdi,rbx
    0x2d9884b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x2d98850: test   al,al
    0x2d98852: je     2d98865
    0x2d98854: mov    rdi,rbx
    0x2d98857: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x2d9885c: mov    rdi,rax
    0x2d9885f: pop    rbx
    0x2d98860: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d98865: xor    eax,eax
    0x2d98867: pop    rbx
    0x2d98868: ret
    */
    throw "TODO: reconstruct 0x2d98840";
}
// XP2 pending 0x22155a0
void GameCore::Definition::ResourceCorporation::SetResourceEffectTExt(const char * resourceEffectTExt) {
    /* XP2 assembly
    0x22155a0: push   r14
    0x22155a2: push   rbx
    0x22155a3: push   rax
    0x22155a4: mov    rbx,rdi
    0x22155a7: test   rsi,rsi
    0x22155aa: je     22155d6
    0x22155ac: mov    r14,rsp
    0x22155af: mov    rdi,r14
    0x22155b2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x22155b7: add    rbx,0x38
    0x22155bb: mov    rdi,rbx
    0x22155be: mov    rsi,r14
    0x22155c1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x22155c6: mov    rdi,rsp
    0x22155c9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22155ce: add    rsp,0x8
    0x22155d2: pop    rbx
    0x22155d3: pop    r14
    0x22155d5: ret
    0x22155d6: add    rbx,0x38
    0x22155da: mov    rdi,rbx
    0x22155dd: add    rsp,0x8
    0x22155e1: pop    rbx
    0x22155e2: pop    r14
    0x22155e4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x22155e9: mov    rbx,rax
    0x22155ec: mov    rdi,rsp
    0x22155ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22155f4: mov    rdi,rbx
    0x22155f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22155a0";
}
// XP2 pending 0x2215600
void GameCore::Definition::ResourceCorporation::SetResourceType(const char * resourceType) {
    /* XP2 assembly
    0x2215600: push   r14
    0x2215602: push   rbx
    0x2215603: push   rax
    0x2215604: mov    rbx,rsi
    0x2215607: mov    r14,rdi
    0x221560a: lea    rdi,[r14+0x20]
    0x221560e: test   rbx,rbx
    0x2215611: je     2215625
    0x2215613: mov    rsi,rbx
    0x2215616: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221561b: mov    rdi,rbx
    0x221561e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2215623: jmp    221562c
    0x2215625: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221562a: xor    eax,eax
    0x221562c: mov    DWORD PTR [r14+0x18],eax
    0x2215630: add    rsp,0x8
    0x2215634: pop    rbx
    0x2215635: pop    r14
    0x2215637: ret
    */
    throw "TODO: reconstruct 0x2215600";
}
// XP2 pending 0x231dfe0
void GameCore::Definition::ResourceCorporation::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231dfe0: push   r14
    0x231dfe2: push   rbx
    0x231dfe3: push   rax
    0x231dfe4: mov    r14,rsi
    0x231dfe7: mov    rbx,rdi
    0x231dfea: call   1f764f0 <GameCore::Definition::ResourceCorporation::GetTypeName() const@plt>
    0x231dfef: mov    rdi,rbx
    0x231dff2: mov    rsi,r14
    0x231dff5: mov    rdx,rax
    0x231dff8: add    rsp,0x8
    0x231dffc: pop    rbx
    0x231dffd: pop    r14
    0x231dfff: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231dfe0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ResourceCorporationCollectionBuilder
// XP2 pending 0x2215640
GameCore::Definition::ResourceCorporation * GameCore::Definition::ResourceCorporationCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2215640: push   r14
    0x2215642: push   rbx
    0x2215643: push   rax
    0x2215644: mov    r14,rdi
    0x2215647: mov    edi,0x48
    0x221564c: call   1e72570 <operator new(unsigned long)@plt>
    0x2215651: mov    rbx,rax
    0x2215654: xorps  xmm0,xmm0
    0x2215657: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x221565b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221565f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2215663: movaps XMMWORD PTR [rbx],xmm0
    0x2215666: mov    QWORD PTR [rbx+0x40],0x0
    0x221566e: mov    rdi,rbx
    0x2215671: call   1e3ff70 <GameCore::Definition::ResourceCorporation::ResourceCorporation()@plt>
    0x2215676: mov    rax,QWORD PTR [r14]
    0x2215679: xor    esi,esi
    0x221567b: mov    rdi,r14
    0x221567e: call   QWORD PTR [rax+0xf8]
    0x2215684: mov    rdi,rbx
    0x2215687: mov    esi,eax
    0x2215689: call   1e50690 <GameCore::Definition::ResourceCorporation::SetDatabaseRowId(int)@plt>
    0x221568e: mov    rax,QWORD PTR [r14]
    0x2215691: mov    esi,0x1
    0x2215696: mov    rdi,r14
    0x2215699: call   QWORD PTR [rax+0xd0]
    0x221569f: cmp    eax,0x5
    0x22156a2: jne    22156ab
    0x22156a4: xor    esi,esi
    0x22156a6: mov    rdi,rbx
    0x22156a9: jmp    22156c2
    0x22156ab: mov    rax,QWORD PTR [r14]
    0x22156ae: mov    esi,0x1
    0x22156b3: mov    rdi,r14
    0x22156b6: call   QWORD PTR [rax+0xe8]
    0x22156bc: mov    rdi,rbx
    0x22156bf: mov    rsi,rax
    0x22156c2: call   1f343a0 <GameCore::Definition::ResourceCorporation::SetResourceEffect(char const*)@plt>
    0x22156c7: mov    rax,QWORD PTR [r14]
    0x22156ca: mov    esi,0x2
    0x22156cf: mov    rdi,r14
    0x22156d2: call   QWORD PTR [rax+0xd0]
    0x22156d8: cmp    eax,0x5
    0x22156db: jne    22156e4
    0x22156dd: xor    esi,esi
    0x22156df: mov    rdi,rbx
    0x22156e2: jmp    22156fb
    0x22156e4: mov    rax,QWORD PTR [r14]
    0x22156e7: mov    esi,0x2
    0x22156ec: mov    rdi,r14
    0x22156ef: call   QWORD PTR [rax+0xe8]
    0x22156f5: mov    rdi,rbx
    0x22156f8: mov    rsi,rax
    0x22156fb: call   1e99fa0 <GameCore::Definition::ResourceCorporation::SetResourceEffectTExt(char const*)@plt>
    0x2215700: mov    rax,QWORD PTR [r14]
    0x2215703: mov    esi,0x3
    0x2215708: mov    rdi,r14
    0x221570b: call   QWORD PTR [rax+0xe8]
    0x2215711: mov    rdi,rbx
    0x2215714: mov    rsi,rax
    0x2215717: call   1fa4900 <GameCore::Definition::ResourceCorporation::SetResourceType(char const*)@plt>
    0x221571c: mov    rax,rbx
    0x221571f: add    rsp,0x8
    0x2215723: pop    rbx
    0x2215724: pop    r14
    0x2215726: ret
    0x2215727: mov    r14,rax
    0x221572a: mov    rdi,rbx
    0x221572d: call   1e79f60 <operator delete(void*)@plt>
    0x2215732: mov    rdi,r14
    0x2215735: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2215640";
}
// XP2 pending 0x2215740
const char * GameCore::Definition::ResourceCorporationCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2215740: lea    rax,[rip+0xc2b1ab]        # 2e408f2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xacd2>
    0x2215747: ret
    */
    throw "TODO: reconstruct 0x2215740";
}
// XP2 pending 0x2215750
const char * GameCore::Definition::ResourceCorporationCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2215750: lea    rax,[rip+0xc2b1c5]        # 2e4091c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xacfc>
    0x2215757: ret
    */
    throw "TODO: reconstruct 0x2215750";
}
#endif // XP2 scaffold
