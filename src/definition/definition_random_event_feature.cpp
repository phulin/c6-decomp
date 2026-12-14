
#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_Feature
// XP2 pending 0x2245d80
GameCore::Definition::RandomEvent_Feature::RandomEvent_Feature() {
    /* XP2 assembly
    0x2245d80: push   r15
    0x2245d82: push   r14
    0x2245d84: push   rbx
    0x2245d85: mov    rbx,rdi
    0x2245d88: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2245d8d: mov    rax,QWORD PTR [rip+0x18c11e4]        # 3b06f78 <vtable for GameCore::Definition::RandomEvent_Feature+0xe0210>
    0x2245d94: add    rax,0x10
    0x2245d98: mov    QWORD PTR [rbx],rax
    0x2245d9b: lea    r14,[rbx+0x20]
    0x2245d9f: mov    rdi,r14
    0x2245da2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245da7: lea    rdi,[rbx+0x28]
    0x2245dab: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245db0: pop    rbx
    0x2245db1: pop    r14
    0x2245db3: pop    r15
    0x2245db5: ret
    0x2245db6: mov    r15,rax
    0x2245db9: mov    rdi,r14
    0x2245dbc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2245dc1: jmp    2245dc6
    0x2245dc3: mov    r15,rax
    0x2245dc6: mov    rdi,rbx
    0x2245dc9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2245dce: mov    rdi,r15
    0x2245dd1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2245d80";
}
// XP2 pending 0x227f630
GameCore::Definition::RandomEvent_Feature::~RandomEvent_Feature() {
    /* XP2 assembly
    0x227f630: push   rbx
    0x227f631: mov    rbx,rdi
    0x227f634: mov    rax,QWORD PTR [rip+0x188793d]        # 3b06f78 <vtable for GameCore::Definition::RandomEvent_Feature+0xe0210>
    0x227f63b: add    rax,0x10
    0x227f63f: mov    QWORD PTR [rbx],rax
    0x227f642: lea    rdi,[rbx+0x28]
    0x227f646: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f64b: lea    rdi,[rbx+0x20]
    0x227f64f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f654: mov    rdi,rbx
    0x227f657: pop    rbx
    0x227f658: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227f630";
}
// XP2 pending 0x227f660
GameCore::Definition::RandomEvent_Feature::~RandomEvent_Feature() {
    /* XP2 assembly
    0x227f660: push   rbx
    0x227f661: mov    rbx,rdi
    0x227f664: call   1e3b750 <GameCore::Definition::RandomEvent_Feature::~RandomEvent_Feature()@plt>
    0x227f669: mov    rdi,rbx
    0x227f66c: pop    rbx
    0x227f66d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227f660";
}
// XP2 pending 0x2245de0
void GameCore::Definition::RandomEvent_Feature::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2245de0: mov    DWORD PTR [rdi+0x10],esi
    0x2245de3: ret
    */
    throw "TODO: reconstruct 0x2245de0";
}
// XP2 pending 0x22f9640
void GameCore::Definition::RandomEvent_Feature::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22f9640: mov    DWORD PTR [rdi+0x14],esi
    0x22f9643: ret
    */
    throw "TODO: reconstruct 0x22f9640";
}
// XP2 pending 0x22090f0
void GameCore::Definition::RandomEvent_Feature::SetFeatureType(const char * featureType) {
    /* XP2 assembly
    0x22090f0: push   r14
    0x22090f2: push   rbx
    0x22090f3: push   rax
    0x22090f4: mov    rbx,rsi
    0x22090f7: mov    r14,rdi
    0x22090fa: lea    rdi,[r14+0x20]
    0x22090fe: test   rbx,rbx
    0x2209101: je     2209115
    0x2209103: mov    rsi,rbx
    0x2209106: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220910b: mov    rdi,rbx
    0x220910e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2209113: jmp    220911c
    0x2209115: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220911a: xor    eax,eax
    0x220911c: mov    DWORD PTR [r14+0x18],eax
    0x2209120: add    rsp,0x8
    0x2209124: pop    rbx
    0x2209125: pop    r14
    0x2209127: ret
    */
    throw "TODO: reconstruct 0x22090f0";
}
// XP2 pending 0x2209130
void GameCore::Definition::RandomEvent_Feature::SetRandomEventType(const char * randomEventType) {
    /* XP2 assembly
    0x2209130: push   r14
    0x2209132: push   rbx
    0x2209133: push   rax
    0x2209134: mov    rbx,rsi
    0x2209137: mov    r14,rdi
    0x220913a: lea    rdi,[r14+0x28]
    0x220913e: test   rbx,rbx
    0x2209141: je     2209155
    0x2209143: mov    rsi,rbx
    0x2209146: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220914b: mov    rdi,rbx
    0x220914e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2209153: jmp    220915c
    0x2209155: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220915a: xor    eax,eax
    0x220915c: mov    DWORD PTR [r14+0x1c],eax
    0x2209160: add    rsp,0x8
    0x2209164: pop    rbx
    0x2209165: pop    r14
    0x2209167: ret
    */
    throw "TODO: reconstruct 0x2209130";
}
// XP2 pending 0x231da80
void GameCore::Definition::RandomEvent_Feature::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231da80: ret
    */
    throw "TODO: reconstruct 0x231da80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_FeatureCollectionBuilder
// XP2 pending 0x2209170
GameCore::Definition::RandomEvent_Feature * GameCore::Definition::RandomEvent_FeatureCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2209170: push   r14
    0x2209172: push   rbx
    0x2209173: push   rax
    0x2209174: mov    r14,rdi
    0x2209177: mov    edi,0x30
    0x220917c: call   1e72570 <operator new(unsigned long)@plt>
    0x2209181: mov    rbx,rax
    0x2209184: xorps  xmm0,xmm0
    0x2209187: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220918b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220918f: movaps XMMWORD PTR [rbx],xmm0
    0x2209192: mov    rdi,rbx
    0x2209195: call   1f959a0 <GameCore::Definition::RandomEvent_Feature::RandomEvent_Feature()@plt>
    0x220919a: mov    rax,QWORD PTR [r14]
    0x220919d: xor    esi,esi
    0x220919f: mov    rdi,r14
    0x22091a2: call   QWORD PTR [rax+0xf8]
    0x22091a8: mov    rdi,rbx
    0x22091ab: mov    esi,eax
    0x22091ad: call   1f3b270 <GameCore::Definition::RandomEvent_Feature::SetDatabaseRowId(int)@plt>
    0x22091b2: mov    rax,QWORD PTR [r14]
    0x22091b5: mov    esi,0x1
    0x22091ba: mov    rdi,r14
    0x22091bd: call   QWORD PTR [rax+0xe8]
    0x22091c3: mov    rdi,rbx
    0x22091c6: mov    rsi,rax
    0x22091c9: call   1f9def0 <GameCore::Definition::RandomEvent_Feature::SetFeatureType(char const*)@plt>
    0x22091ce: mov    rax,QWORD PTR [r14]
    0x22091d1: mov    esi,0x2
    0x22091d6: mov    rdi,r14
    0x22091d9: call   QWORD PTR [rax+0xe8]
    0x22091df: mov    rdi,rbx
    0x22091e2: mov    rsi,rax
    0x22091e5: call   1e22650 <GameCore::Definition::RandomEvent_Feature::SetRandomEventType(char const*)@plt>
    0x22091ea: mov    rax,rbx
    0x22091ed: add    rsp,0x8
    0x22091f1: pop    rbx
    0x22091f2: pop    r14
    0x22091f4: ret
    0x22091f5: mov    r14,rax
    0x22091f8: mov    rdi,rbx
    0x22091fb: call   1e79f60 <operator delete(void*)@plt>
    0x2209200: mov    rdi,r14
    0x2209203: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2209170";
}
// XP2 pending 0x2209210
const char * GameCore::Definition::RandomEvent_FeatureCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2209210: lea    rax,[rip+0xc36db0]        # 2e3ffc7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa3a7>
    0x2209217: ret
    */
    throw "TODO: reconstruct 0x2209210";
}
// XP2 pending 0x2209220
const char * GameCore::Definition::RandomEvent_FeatureCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2209220: lea    rax,[rip+0xc36dca]        # 2e3fff1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa3d1>
    0x2209227: ret
    */
    throw "TODO: reconstruct 0x2209220";
}
#endif // XP2 scaffold
