
#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidAdjacentResource
// XP2 pending 0x223c470
GameCore::Definition::Improvement_ValidAdjacentResource::Improvement_ValidAdjacentResource() {
    /* XP2 assembly
    0x223c470: push   r15
    0x223c472: push   r14
    0x223c474: push   rbx
    0x223c475: mov    rbx,rdi
    0x223c478: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223c47d: mov    rax,QWORD PTR [rip+0x18dd10c]        # 3b19590 <vtable for GameCore::Definition::Improvement_ValidAdjacentResource+0xf3a28>
    0x223c484: add    rax,0x10
    0x223c488: mov    QWORD PTR [rbx],rax
    0x223c48b: lea    r14,[rbx+0x18]
    0x223c48f: mov    rdi,r14
    0x223c492: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223c497: lea    rdi,[rbx+0x20]
    0x223c49b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223c4a0: pop    rbx
    0x223c4a1: pop    r14
    0x223c4a3: pop    r15
    0x223c4a5: ret
    0x223c4a6: mov    r15,rax
    0x223c4a9: mov    rdi,r14
    0x223c4ac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223c4b1: jmp    223c4b6
    0x223c4b3: mov    r15,rax
    0x223c4b6: mov    rdi,rbx
    0x223c4b9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223c4be: mov    rdi,r15
    0x223c4c1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223c470";
}
// XP2 pending 0x227d7d0
GameCore::Definition::Improvement_ValidAdjacentResource::~Improvement_ValidAdjacentResource() {
    /* XP2 assembly
    0x227d7d0: push   rbx
    0x227d7d1: mov    rbx,rdi
    0x227d7d4: mov    rax,QWORD PTR [rip+0x189bdb5]        # 3b19590 <vtable for GameCore::Definition::Improvement_ValidAdjacentResource+0xf3a28>
    0x227d7db: add    rax,0x10
    0x227d7df: mov    QWORD PTR [rbx],rax
    0x227d7e2: lea    rdi,[rbx+0x20]
    0x227d7e6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d7eb: lea    rdi,[rbx+0x18]
    0x227d7ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d7f4: mov    rdi,rbx
    0x227d7f7: pop    rbx
    0x227d7f8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227d7d0";
}
// XP2 pending 0x227d800
GameCore::Definition::Improvement_ValidAdjacentResource::~Improvement_ValidAdjacentResource() {
    /* XP2 assembly
    0x227d800: push   rbx
    0x227d801: mov    rbx,rdi
    0x227d804: call   1f8fff0 <GameCore::Definition::Improvement_ValidAdjacentResource::~Improvement_ValidAdjacentResource()@plt>
    0x227d809: mov    rdi,rbx
    0x227d80c: pop    rbx
    0x227d80d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227d800";
}
// XP2 pending 0x2297870
int32 GameCore::Definition::Improvement_ValidAdjacentResource::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2297870: mov    eax,DWORD PTR [rdi+0x10]
    0x2297873: ret
    */
    throw "TODO: reconstruct 0x2297870";
}
// XP2 pending 0x223c4d0
void GameCore::Definition::Improvement_ValidAdjacentResource::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x223c4d0: mov    DWORD PTR [rdi+0x10],esi
    0x223c4d3: ret
    */
    throw "TODO: reconstruct 0x223c4d0";
}
// XP2 pending 0x22df9f0
void GameCore::Definition::Improvement_ValidAdjacentResource::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22df9f0: mov    DWORD PTR [rdi+0x14],esi
    0x22df9f3: ret
    */
    throw "TODO: reconstruct 0x22df9f0";
}
// XP2 pending 0x2200540
void GameCore::Definition::Improvement_ValidAdjacentResource::SetImprovementType(const char * improvementType) {
    /* XP2 assembly
    0x2200540: add    rdi,0x18
    0x2200544: test   rsi,rsi
    0x2200547: je     220054e
    0x2200549: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220054e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2200540";
}
// XP2 pending 0x2200560
void GameCore::Definition::Improvement_ValidAdjacentResource::SetResourceType(const char * resourceType) {
    /* XP2 assembly
    0x2200560: add    rdi,0x20
    0x2200564: test   rsi,rsi
    0x2200567: je     220056e
    0x2200569: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220056e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2200560";
}
// XP2 pending 0x2298c80
void GameCore::Definition::Improvement_ValidAdjacentResource::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) {
    /* XP2 assembly
    0x2298c80: mov    QWORD PTR [rdi+0x28],rsi
    0x2298c84: ret
    */
    throw "TODO: reconstruct 0x2298c80";
}
// XP2 pending 0x2298cb0
void GameCore::Definition::Improvement_ValidAdjacentResource::SetResourceReference(const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x2298cb0: mov    QWORD PTR [rdi+0x30],rsi
    0x2298cb4: ret
    */
    throw "TODO: reconstruct 0x2298cb0";
}
// XP2 pending 0x231cb30
void GameCore::Definition::Improvement_ValidAdjacentResource::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231cb30: ret
    */
    throw "TODO: reconstruct 0x231cb30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidAdjacentResourceCollectionBuilder
// XP2 pending 0x2200580
GameCore::Definition::Improvement_ValidAdjacentResource * GameCore::Definition::Improvement_ValidAdjacentResourceCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2200580: push   r14
    0x2200582: push   rbx
    0x2200583: push   rax
    0x2200584: mov    r14,rdi
    0x2200587: mov    edi,0x38
    0x220058c: call   1e72570 <operator new(unsigned long)@plt>
    0x2200591: mov    rbx,rax
    0x2200594: xorps  xmm0,xmm0
    0x2200597: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220059b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220059f: movaps XMMWORD PTR [rbx],xmm0
    0x22005a2: mov    QWORD PTR [rbx+0x30],0x0
    0x22005aa: mov    rdi,rbx
    0x22005ad: call   1f456c0 <GameCore::Definition::Improvement_ValidAdjacentResource::Improvement_ValidAdjacentResource()@plt>
    0x22005b2: mov    rax,QWORD PTR [r14]
    0x22005b5: xor    esi,esi
    0x22005b7: mov    rdi,r14
    0x22005ba: call   QWORD PTR [rax+0xf8]
    0x22005c0: mov    rdi,rbx
    0x22005c3: mov    esi,eax
    0x22005c5: call   1e5f350 <GameCore::Definition::Improvement_ValidAdjacentResource::SetDatabaseRowId(int)@plt>
    0x22005ca: mov    rax,QWORD PTR [r14]
    0x22005cd: mov    esi,0x1
    0x22005d2: mov    rdi,r14
    0x22005d5: call   QWORD PTR [rax+0xe8]
    0x22005db: mov    rdi,rbx
    0x22005de: mov    rsi,rax
    0x22005e1: call   1e2b630 <GameCore::Definition::Improvement_ValidAdjacentResource::SetImprovementType(char const*)@plt>
    0x22005e6: mov    rax,QWORD PTR [r14]
    0x22005e9: mov    esi,0x2
    0x22005ee: mov    rdi,r14
    0x22005f1: call   QWORD PTR [rax+0xe8]
    0x22005f7: mov    rdi,rbx
    0x22005fa: mov    rsi,rax
    0x22005fd: call   1e06270 <GameCore::Definition::Improvement_ValidAdjacentResource::SetResourceType(char const*)@plt>
    0x2200602: mov    rax,rbx
    0x2200605: add    rsp,0x8
    0x2200609: pop    rbx
    0x220060a: pop    r14
    0x220060c: ret
    0x220060d: mov    r14,rax
    0x2200610: mov    rdi,rbx
    0x2200613: call   1e79f60 <operator delete(void*)@plt>
    0x2200618: mov    rdi,r14
    0x220061b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2200580";
}
// XP2 pending 0x2200620
const char * GameCore::Definition::Improvement_ValidAdjacentResourceCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2200620: lea    rax,[rip+0xc3cd88]        # 2e3d3af <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x778f>
    0x2200627: ret
    */
    throw "TODO: reconstruct 0x2200620";
}
// XP2 pending 0x2200630
const char * GameCore::Definition::Improvement_ValidAdjacentResourceCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2200630: lea    rax,[rip+0xc3cdb0]        # 2e3d3e7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x77c7>
    0x2200637: ret
    */
    throw "TODO: reconstruct 0x2200630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidAdjacentResourceImprovementReferencePropertyBuilder
// XP2 pending 0x2298c40
const char * GameCore::Definition::Improvement_ValidAdjacentResourceImprovementReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2298c40: lea    rax,[rip+0xbb7257]        # 2e4fe9e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1a27e>
    0x2298c47: ret
    */
    throw "TODO: reconstruct 0x2298c40";
}
// XP2 pending 0x2298c70
void GameCore::Definition::Improvement_ValidAdjacentResourceImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidAdjacentResource * improvement_ValidAdjacentResource, const GameCore::Definition::Improvement * improvementReference) {
    /* XP2 assembly
    0x2298c70: jmp    1f21dc0 <GameCore::Definition::Improvement_ValidAdjacentResource::SetImprovementReference(GameCore::Definition::Improvement const*)@plt>
    */
    throw "TODO: reconstruct 0x2298c70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder
// XP2 pending 0x2298c90
const char * GameCore::Definition::Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2298c90: lea    rax,[rip+0xbb72bf]        # 2e4ff56 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1a336>
    0x2298c97: ret
    */
    throw "TODO: reconstruct 0x2298c90";
}
// XP2 pending 0x2298ca0
void GameCore::Definition::Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidAdjacentResource * improvement_ValidAdjacentResource, const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x2298ca0: jmp    1f18cc0 <GameCore::Definition::Improvement_ValidAdjacentResource::SetResourceReference(GameCore::Definition::Resource const*)@plt>
    */
    throw "TODO: reconstruct 0x2298ca0";
}
#endif // XP2 scaffold
