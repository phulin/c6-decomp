
#if 0 // XP2 scaffold
// GameCore::Definition::Strategy_Priority
// XP2 pending 0x2270660
GameCore::Definition::Strategy_Priority::Strategy_Priority() {
    /* XP2 assembly
    0x2270660: push   r15
    0x2270662: push   r14
    0x2270664: push   rbx
    0x2270665: mov    rbx,rdi
    0x2270668: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x227066d: mov    rax,QWORD PTR [rip+0x18ae43c]        # 3b1eab0 <vtable for GameCore::Definition::Strategy_Priority+0xf7108>
    0x2270674: add    rax,0x10
    0x2270678: mov    QWORD PTR [rbx],rax
    0x227067b: lea    r14,[rbx+0x18]
    0x227067f: mov    rdi,r14
    0x2270682: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2270687: lea    rdi,[rbx+0x20]
    0x227068b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2270690: pop    rbx
    0x2270691: pop    r14
    0x2270693: pop    r15
    0x2270695: ret
    0x2270696: mov    r15,rax
    0x2270699: mov    rdi,r14
    0x227069c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22706a1: jmp    22706a6
    0x22706a3: mov    r15,rax
    0x22706a6: mov    rdi,rbx
    0x22706a9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22706ae: mov    rdi,r15
    0x22706b1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2270660";
}
// XP2 pending 0x2280960
GameCore::Definition::Strategy_Priority::~Strategy_Priority() {
    /* XP2 assembly
    0x2280960: push   rbx
    0x2280961: mov    rbx,rdi
    0x2280964: mov    rax,QWORD PTR [rip+0x189e145]        # 3b1eab0 <vtable for GameCore::Definition::Strategy_Priority+0xf7108>
    0x228096b: add    rax,0x10
    0x228096f: mov    QWORD PTR [rbx],rax
    0x2280972: lea    rdi,[rbx+0x20]
    0x2280976: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228097b: lea    rdi,[rbx+0x18]
    0x228097f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280984: mov    rdi,rbx
    0x2280987: pop    rbx
    0x2280988: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2280960";
}
// XP2 pending 0x2280990
GameCore::Definition::Strategy_Priority::~Strategy_Priority() {
    /* XP2 assembly
    0x2280990: push   rbx
    0x2280991: mov    rbx,rdi
    0x2280994: call   1f14f00 <GameCore::Definition::Strategy_Priority::~Strategy_Priority()@plt>
    0x2280999: mov    rdi,rbx
    0x228099c: pop    rbx
    0x228099d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2280990";
}
// XP2 pending 0x2321750
int32 GameCore::Definition::Strategy_Priority::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2321750: mov    eax,DWORD PTR [rdi+0x10]
    0x2321753: ret
    */
    throw "TODO: reconstruct 0x2321750";
}
// XP2 pending 0x22706c0
void GameCore::Definition::Strategy_Priority::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22706c0: mov    DWORD PTR [rdi+0x10],esi
    0x22706c3: ret
    */
    throw "TODO: reconstruct 0x22706c0";
}
// XP2 pending 0x2308d40
void GameCore::Definition::Strategy_Priority::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x2308d40: mov    DWORD PTR [rdi+0x14],esi
    0x2308d43: ret
    */
    throw "TODO: reconstruct 0x2308d40";
}
// XP2 pending 0x21dd5d0
const char * GameCore::Definition::Strategy_Priority::GetListType() const {
    /* XP2 assembly
    0x21dd5d0: add    rdi,0x18
    0x21dd5d4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x21dd5d0";
}
// XP2 pending 0x2219060
void GameCore::Definition::Strategy_Priority::SetListType(const char * listType) {
    /* XP2 assembly
    0x2219060: add    rdi,0x18
    0x2219064: test   rsi,rsi
    0x2219067: je     221906e
    0x2219069: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221906e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2219060";
}
// XP2 pending 0x2219080
void GameCore::Definition::Strategy_Priority::SetStrategyType(const char * strategyType) {
    /* XP2 assembly
    0x2219080: add    rdi,0x20
    0x2219084: test   rsi,rsi
    0x2219087: je     221908e
    0x2219089: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221908e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2219080";
}
// XP2 pending 0x231e770
void GameCore::Definition::Strategy_Priority::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e770: ret
    */
    throw "TODO: reconstruct 0x231e770";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Strategy_PriorityCollectionBuilder
// XP2 pending 0x22190a0
GameCore::Definition::Strategy_Priority * GameCore::Definition::Strategy_PriorityCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22190a0: push   r14
    0x22190a2: push   rbx
    0x22190a3: push   rax
    0x22190a4: mov    r14,rdi
    0x22190a7: mov    edi,0x28
    0x22190ac: call   1e72570 <operator new(unsigned long)@plt>
    0x22190b1: mov    rbx,rax
    0x22190b4: xorps  xmm0,xmm0
    0x22190b7: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22190bb: movaps XMMWORD PTR [rbx],xmm0
    0x22190be: mov    QWORD PTR [rbx+0x20],0x0
    0x22190c6: mov    rdi,rbx
    0x22190c9: call   1ee92a0 <GameCore::Definition::Strategy_Priority::Strategy_Priority()@plt>
    0x22190ce: mov    rax,QWORD PTR [r14]
    0x22190d1: xor    esi,esi
    0x22190d3: mov    rdi,r14
    0x22190d6: call   QWORD PTR [rax+0xf8]
    0x22190dc: mov    rdi,rbx
    0x22190df: mov    esi,eax
    0x22190e1: call   1f1aa40 <GameCore::Definition::Strategy_Priority::SetDatabaseRowId(int)@plt>
    0x22190e6: mov    rax,QWORD PTR [r14]
    0x22190e9: mov    esi,0x1
    0x22190ee: mov    rdi,r14
    0x22190f1: call   QWORD PTR [rax+0xe8]
    0x22190f7: mov    rdi,rbx
    0x22190fa: mov    rsi,rax
    0x22190fd: call   1e2f830 <GameCore::Definition::Strategy_Priority::SetListType(char const*)@plt>
    0x2219102: mov    rax,QWORD PTR [r14]
    0x2219105: mov    esi,0x2
    0x221910a: mov    rdi,r14
    0x221910d: call   QWORD PTR [rax+0xe8]
    0x2219113: mov    rdi,rbx
    0x2219116: mov    rsi,rax
    0x2219119: call   1f7fdb0 <GameCore::Definition::Strategy_Priority::SetStrategyType(char const*)@plt>
    0x221911e: mov    rax,rbx
    0x2219121: add    rsp,0x8
    0x2219125: pop    rbx
    0x2219126: pop    r14
    0x2219128: ret
    0x2219129: mov    r14,rax
    0x221912c: mov    rdi,rbx
    0x221912f: call   1e79f60 <operator delete(void*)@plt>
    0x2219134: mov    rdi,r14
    0x2219137: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22190a0";
}
// XP2 pending 0x2219140
const char * GameCore::Definition::Strategy_PriorityCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2219140: lea    rax,[rip+0xc28d25]        # 2e41e6c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc24c>
    0x2219147: ret
    */
    throw "TODO: reconstruct 0x2219140";
}
// XP2 pending 0x2219150
const char * GameCore::Definition::Strategy_PriorityCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2219150: lea    rax,[rip+0xc28d3e]        # 2e41e95 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc275>
    0x2219157: ret
    */
    throw "TODO: reconstruct 0x2219150";
}
#endif // XP2 scaffold
