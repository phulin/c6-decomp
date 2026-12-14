
#if 0 // XP2 scaffold
// GameCore::Definition::District_Adjacency
// XP2 pending 0x2230220
GameCore::Definition::District_Adjacency::District_Adjacency() {
    /* XP2 assembly
    0x2230220: push   r15
    0x2230222: push   r14
    0x2230224: push   rbx
    0x2230225: mov    rbx,rdi
    0x2230228: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223022d: mov    rax,QWORD PTR [rip+0x18eb244]        # 3b1b478 <vtable for GameCore::Definition::District_Adjacency+0xf6bd0>
    0x2230234: add    rax,0x10
    0x2230238: mov    QWORD PTR [rbx],rax
    0x223023b: lea    r14,[rbx+0x18]
    0x223023f: mov    rdi,r14
    0x2230242: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2230247: lea    rdi,[rbx+0x20]
    0x223024b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2230250: pop    rbx
    0x2230251: pop    r14
    0x2230253: pop    r15
    0x2230255: ret
    0x2230256: mov    r15,rax
    0x2230259: mov    rdi,r14
    0x223025c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2230261: jmp    2230266
    0x2230263: mov    r15,rax
    0x2230266: mov    rdi,rbx
    0x2230269: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223026e: mov    rdi,r15
    0x2230271: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2230220";
}
// XP2 pending 0x227b0f0
GameCore::Definition::District_Adjacency::~District_Adjacency() {
    /* XP2 assembly
    0x227b0f0: push   rbx
    0x227b0f1: mov    rbx,rdi
    0x227b0f4: mov    rax,QWORD PTR [rip+0x18a037d]        # 3b1b478 <vtable for GameCore::Definition::District_Adjacency+0xf6bd0>
    0x227b0fb: add    rax,0x10
    0x227b0ff: mov    QWORD PTR [rbx],rax
    0x227b102: lea    rdi,[rbx+0x20]
    0x227b106: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b10b: lea    rdi,[rbx+0x18]
    0x227b10f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b114: mov    rdi,rbx
    0x227b117: pop    rbx
    0x227b118: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227b0f0";
}
// XP2 pending 0x227b120
GameCore::Definition::District_Adjacency::~District_Adjacency() {
    /* XP2 assembly
    0x227b120: push   rbx
    0x227b121: mov    rbx,rdi
    0x227b124: call   1edf020 <GameCore::Definition::District_Adjacency::~District_Adjacency()@plt>
    0x227b129: mov    rdi,rbx
    0x227b12c: pop    rbx
    0x227b12d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227b120";
}
// XP2 pending 0x228d610
int32 GameCore::Definition::District_Adjacency::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228d610: mov    eax,DWORD PTR [rdi+0x10]
    0x228d613: ret
    */
    throw "TODO: reconstruct 0x228d610";
}
// XP2 pending 0x2230280
void GameCore::Definition::District_Adjacency::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2230280: mov    DWORD PTR [rdi+0x10],esi
    0x2230283: ret
    */
    throw "TODO: reconstruct 0x2230280";
}
// XP2 pending 0x22c3350
void GameCore::Definition::District_Adjacency::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22c3350: mov    DWORD PTR [rdi+0x14],esi
    0x22c3353: ret
    */
    throw "TODO: reconstruct 0x22c3350";
}
// XP2 pending 0x21f5460
void GameCore::Definition::District_Adjacency::SetDistrictType(const char * districtType) {
    /* XP2 assembly
    0x21f5460: add    rdi,0x18
    0x21f5464: test   rsi,rsi
    0x21f5467: je     21f546e
    0x21f5469: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f546e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f5460";
}
// XP2 pending 0x21f5480
void GameCore::Definition::District_Adjacency::SetYieldChangeId(const char * yieldChangeId) {
    /* XP2 assembly
    0x21f5480: add    rdi,0x20
    0x21f5484: test   rsi,rsi
    0x21f5487: je     21f548e
    0x21f5489: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f548e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f5480";
}
// XP2 pending 0x228faa0
void GameCore::Definition::District_Adjacency::SetYieldChangeReference(const GameCore::Definition::Adjacency_YieldChange * yieldChangeReference) {
    /* XP2 assembly
    0x228faa0: mov    QWORD PTR [rdi+0x28],rsi
    0x228faa4: ret
    */
    throw "TODO: reconstruct 0x228faa0";
}
// XP2 pending 0x231ba60
void GameCore::Definition::District_Adjacency::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ba60: ret
    */
    throw "TODO: reconstruct 0x231ba60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::District_AdjacencyCollectionBuilder
// XP2 pending 0x21f54a0
GameCore::Definition::District_Adjacency * GameCore::Definition::District_AdjacencyCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f54a0: push   r14
    0x21f54a2: push   rbx
    0x21f54a3: push   rax
    0x21f54a4: mov    r14,rdi
    0x21f54a7: mov    edi,0x30
    0x21f54ac: call   1e72570 <operator new(unsigned long)@plt>
    0x21f54b1: mov    rbx,rax
    0x21f54b4: xorps  xmm0,xmm0
    0x21f54b7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f54bb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f54bf: movaps XMMWORD PTR [rbx],xmm0
    0x21f54c2: mov    rdi,rbx
    0x21f54c5: call   1f9c0d0 <GameCore::Definition::District_Adjacency::District_Adjacency()@plt>
    0x21f54ca: mov    rax,QWORD PTR [r14]
    0x21f54cd: xor    esi,esi
    0x21f54cf: mov    rdi,r14
    0x21f54d2: call   QWORD PTR [rax+0xf8]
    0x21f54d8: mov    rdi,rbx
    0x21f54db: mov    esi,eax
    0x21f54dd: call   1e9f670 <GameCore::Definition::District_Adjacency::SetDatabaseRowId(int)@plt>
    0x21f54e2: mov    rax,QWORD PTR [r14]
    0x21f54e5: mov    esi,0x1
    0x21f54ea: mov    rdi,r14
    0x21f54ed: call   QWORD PTR [rax+0xe8]
    0x21f54f3: mov    rdi,rbx
    0x21f54f6: mov    rsi,rax
    0x21f54f9: call   1ea8470 <GameCore::Definition::District_Adjacency::SetDistrictType(char const*)@plt>
    0x21f54fe: mov    rax,QWORD PTR [r14]
    0x21f5501: mov    esi,0x2
    0x21f5506: mov    rdi,r14
    0x21f5509: call   QWORD PTR [rax+0xe8]
    0x21f550f: mov    rdi,rbx
    0x21f5512: mov    rsi,rax
    0x21f5515: call   1e82700 <GameCore::Definition::District_Adjacency::SetYieldChangeId(char const*)@plt>
    0x21f551a: mov    rax,rbx
    0x21f551d: add    rsp,0x8
    0x21f5521: pop    rbx
    0x21f5522: pop    r14
    0x21f5524: ret
    0x21f5525: mov    r14,rax
    0x21f5528: mov    rdi,rbx
    0x21f552b: call   1e79f60 <operator delete(void*)@plt>
    0x21f5530: mov    rdi,r14
    0x21f5533: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f54a0";
}
// XP2 pending 0x21f5540
const char * GameCore::Definition::District_AdjacencyCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f5540: lea    rax,[rip+0xc44685]        # 2e39bcc <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x3fac>
    0x21f5547: ret
    */
    throw "TODO: reconstruct 0x21f5540";
}
// XP2 pending 0x21f5550
const char * GameCore::Definition::District_AdjacencyCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f5550: lea    rax,[rip+0xc4469f]        # 2e39bf6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x3fd6>
    0x21f5557: ret
    */
    throw "TODO: reconstruct 0x21f5550";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::District_AdjacencyYieldChangeReferencePropertyBuilder
// XP2 pending 0x228fa10
const char * GameCore::Definition::District_AdjacencyYieldChangeReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228fa10: lea    rax,[rip+0xbbb460]        # 2e4ae77 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x15257>
    0x228fa17: ret
    */
    throw "TODO: reconstruct 0x228fa10";
}
// XP2 pending 0x228fa90
void GameCore::Definition::District_AdjacencyYieldChangeReferencePropertyBuilder::AssignProperty(GameCore::Definition::District_Adjacency * district_Adjacency, const GameCore::Definition::Adjacency_YieldChange * yieldChangeReference) {
    /* XP2 assembly
    0x228fa90: jmp    1e1c660 <GameCore::Definition::District_Adjacency::SetYieldChangeReference(GameCore::Definition::Adjacency_YieldChange const*)@plt>
    */
    throw "TODO: reconstruct 0x228fa90";
}
#endif // XP2 scaffold
