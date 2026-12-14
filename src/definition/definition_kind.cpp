
#if 0 // XP2 scaffold
// GameCore::Definition::Kind
// XP2 pending 0x223d900
GameCore::Definition::Kind::Kind() {
    /* XP2 assembly
    0x223d900: push   r14
    0x223d902: push   rbx
    0x223d903: push   rax
    0x223d904: mov    rbx,rdi
    0x223d907: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223d90c: mov    rax,QWORD PTR [rip+0x18dd4bd]        # 3b1add0 <vtable for GameCore::Definition::Kind+0xf5028>
    0x223d913: add    rax,0x10
    0x223d917: mov    QWORD PTR [rbx],rax
    0x223d91a: lea    rdi,[rbx+0x20]
    0x223d91e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223d923: add    rsp,0x8
    0x223d927: pop    rbx
    0x223d928: pop    r14
    0x223d92a: ret
    0x223d92b: mov    r14,rax
    0x223d92e: mov    rdi,rbx
    0x223d931: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223d936: mov    rdi,r14
    0x223d939: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223d900";
}
// XP2 pending 0x227dac0
GameCore::Definition::Kind::~Kind() {
    /* XP2 assembly
    0x227dac0: push   rbx
    0x227dac1: mov    rbx,rdi
    0x227dac4: mov    rax,QWORD PTR [rip+0x189d305]        # 3b1add0 <vtable for GameCore::Definition::Kind+0xf5028>
    0x227dacb: add    rax,0x10
    0x227dacf: mov    QWORD PTR [rbx],rax
    0x227dad2: lea    rdi,[rbx+0x20]
    0x227dad6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227dadb: mov    rdi,rbx
    0x227dade: pop    rbx
    0x227dadf: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227dac0";
}
// XP2 pending 0x227daf0
GameCore::Definition::Kind::~Kind() {
    /* XP2 assembly
    0x227daf0: push   rbx
    0x227daf1: mov    rbx,rdi
    0x227daf4: call   1ec1570 <GameCore::Definition::Kind::~Kind()@plt>
    0x227daf9: mov    rdi,rbx
    0x227dafc: pop    rbx
    0x227dafd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227daf0";
}
// XP2 pending 0x223d940
void GameCore::Definition::Kind::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x223d940: mov    DWORD PTR [rdi+0x10],esi
    0x223d943: ret
    */
    throw "TODO: reconstruct 0x223d940";
}
// XP2 pending 0x22e1f50
void GameCore::Definition::Kind::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22e1f50: mov    DWORD PTR [rdi+0x14],esi
    0x22e1f53: ret
    */
    throw "TODO: reconstruct 0x22e1f50";
}
// XP2 pending 0x223d950
void GameCore::Definition::Kind::SetHash(int32 hash) {
    /* XP2 assembly
    0x223d950: mov    DWORD PTR [rdi+0x18],esi
    0x223d953: ret
    */
    throw "TODO: reconstruct 0x223d950";
}
// XP2 pending 0x2201270
void GameCore::Definition::Kind::SetKind(const char * kind) {
    /* XP2 assembly
    0x2201270: add    rdi,0x20
    0x2201274: test   rsi,rsi
    0x2201277: je     220127e
    0x2201279: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220127e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2201270";
}
// XP2 pending 0x231cc80
void GameCore::Definition::Kind::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231cc80: ret
    */
    throw "TODO: reconstruct 0x231cc80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::KindCollectionBuilder
// XP2 pending 0x2201290
GameCore::Definition::Kind * GameCore::Definition::KindCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2201290: push   r14
    0x2201292: push   rbx
    0x2201293: push   rax
    0x2201294: mov    r14,rdi
    0x2201297: mov    edi,0x28
    0x220129c: call   1e72570 <operator new(unsigned long)@plt>
    0x22012a1: mov    rbx,rax
    0x22012a4: xorps  xmm0,xmm0
    0x22012a7: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22012ab: movaps XMMWORD PTR [rbx],xmm0
    0x22012ae: mov    QWORD PTR [rbx+0x20],0x0
    0x22012b6: mov    rdi,rbx
    0x22012b9: call   1f0e690 <GameCore::Definition::Kind::Kind()@plt>
    0x22012be: mov    rax,QWORD PTR [r14]
    0x22012c1: xor    esi,esi
    0x22012c3: mov    rdi,r14
    0x22012c6: call   QWORD PTR [rax+0xf8]
    0x22012cc: mov    rdi,rbx
    0x22012cf: mov    esi,eax
    0x22012d1: call   1e40560 <GameCore::Definition::Kind::SetDatabaseRowId(int)@plt>
    0x22012d6: mov    rax,QWORD PTR [r14]
    0x22012d9: mov    esi,0x1
    0x22012de: mov    rdi,r14
    0x22012e1: call   QWORD PTR [rax+0xf8]
    0x22012e7: mov    rdi,rbx
    0x22012ea: mov    esi,eax
    0x22012ec: call   1dfee30 <GameCore::Definition::Kind::SetHash(int)@plt>
    0x22012f1: mov    rax,QWORD PTR [r14]
    0x22012f4: mov    esi,0x2
    0x22012f9: mov    rdi,r14
    0x22012fc: call   QWORD PTR [rax+0xe8]
    0x2201302: mov    rdi,rbx
    0x2201305: mov    rsi,rax
    0x2201308: call   1e0f500 <GameCore::Definition::Kind::SetKind(char const*)@plt>
    0x220130d: mov    rax,rbx
    0x2201310: add    rsp,0x8
    0x2201314: pop    rbx
    0x2201315: pop    r14
    0x2201317: ret
    0x2201318: mov    r14,rax
    0x220131b: mov    rdi,rbx
    0x220131e: call   1e79f60 <operator delete(void*)@plt>
    0x2201323: mov    rdi,r14
    0x2201326: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2201290";
}
// XP2 pending 0x2201330
const char * GameCore::Definition::KindCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2201330: lea    rax,[rip+0xc3c612]        # 2e3d949 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7d29>
    0x2201337: ret
    */
    throw "TODO: reconstruct 0x2201330";
}
// XP2 pending 0x2201340
const char * GameCore::Definition::KindCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2201340: lea    rax,[rip+0xc3c61d]        # 2e3d964 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7d44>
    0x2201347: ret
    */
    throw "TODO: reconstruct 0x2201340";
}
#endif // XP2 scaffold
