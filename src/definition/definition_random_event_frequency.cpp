
#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_Frequency
// XP2 pending 0x2245df0
GameCore::Definition::RandomEvent_Frequency::RandomEvent_Frequency() {
    /* XP2 assembly
    0x2245df0: push   r15
    0x2245df2: push   r14
    0x2245df4: push   rbx
    0x2245df5: mov    rbx,rdi
    0x2245df8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2245dfd: mov    rax,QWORD PTR [rip+0x18d4dd4]        # 3b1abd8 <vtable for GameCore::Definition::RandomEvent_Frequency+0xf3e30>
    0x2245e04: add    rax,0x10
    0x2245e08: mov    QWORD PTR [rbx],rax
    0x2245e0b: lea    r14,[rbx+0x28]
    0x2245e0f: mov    rdi,r14
    0x2245e12: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245e17: lea    rdi,[rbx+0x30]
    0x2245e1b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245e20: pop    rbx
    0x2245e21: pop    r14
    0x2245e23: pop    r15
    0x2245e25: ret
    0x2245e26: mov    r15,rax
    0x2245e29: mov    rdi,r14
    0x2245e2c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2245e31: jmp    2245e36
    0x2245e33: mov    r15,rax
    0x2245e36: mov    rdi,rbx
    0x2245e39: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2245e3e: mov    rdi,r15
    0x2245e41: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2245df0";
}
// XP2 pending 0x227f680
GameCore::Definition::RandomEvent_Frequency::~RandomEvent_Frequency() {
    /* XP2 assembly
    0x227f680: push   rbx
    0x227f681: mov    rbx,rdi
    0x227f684: mov    rax,QWORD PTR [rip+0x189b54d]        # 3b1abd8 <vtable for GameCore::Definition::RandomEvent_Frequency+0xf3e30>
    0x227f68b: add    rax,0x10
    0x227f68f: mov    QWORD PTR [rbx],rax
    0x227f692: lea    rdi,[rbx+0x30]
    0x227f696: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f69b: lea    rdi,[rbx+0x28]
    0x227f69f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f6a4: mov    rdi,rbx
    0x227f6a7: pop    rbx
    0x227f6a8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227f680";
}
// XP2 pending 0x227f6b0
GameCore::Definition::RandomEvent_Frequency::~RandomEvent_Frequency() {
    /* XP2 assembly
    0x227f6b0: push   rbx
    0x227f6b1: mov    rbx,rdi
    0x227f6b4: call   1f027b0 <GameCore::Definition::RandomEvent_Frequency::~RandomEvent_Frequency()@plt>
    0x227f6b9: mov    rdi,rbx
    0x227f6bc: pop    rbx
    0x227f6bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227f6b0";
}
// XP2 pending 0x229cc10
int32 GameCore::Definition::RandomEvent_Frequency::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229cc10: mov    eax,DWORD PTR [rdi+0x10]
    0x229cc13: ret
    */
    throw "TODO: reconstruct 0x229cc10";
}
// XP2 pending 0x2245e50
void GameCore::Definition::RandomEvent_Frequency::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2245e50: mov    DWORD PTR [rdi+0x10],esi
    0x2245e53: ret
    */
    throw "TODO: reconstruct 0x2245e50";
}
// XP2 pending 0x22f9940
void GameCore::Definition::RandomEvent_Frequency::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22f9940: mov    DWORD PTR [rdi+0x14],esi
    0x22f9943: ret
    */
    throw "TODO: reconstruct 0x22f9940";
}
// XP2 pending 0x2245e60
void GameCore::Definition::RandomEvent_Frequency::SetOccurrencesPerGame(float occurrencesPerGame) {
    /* XP2 assembly
    0x2245e60: movss  DWORD PTR [rdi+0x20],xmm0
    0x2245e65: ret
    */
    throw "TODO: reconstruct 0x2245e60";
}
// XP2 pending 0x2209230
void GameCore::Definition::RandomEvent_Frequency::SetRandomEventType(const char * randomEventType) {
    /* XP2 assembly
    0x2209230: push   r14
    0x2209232: push   rbx
    0x2209233: push   rax
    0x2209234: mov    rbx,rsi
    0x2209237: mov    r14,rdi
    0x220923a: lea    rdi,[r14+0x28]
    0x220923e: test   rbx,rbx
    0x2209241: je     2209255
    0x2209243: mov    rsi,rbx
    0x2209246: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220924b: mov    rdi,rbx
    0x220924e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2209253: jmp    220925c
    0x2209255: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220925a: xor    eax,eax
    0x220925c: mov    DWORD PTR [r14+0x18],eax
    0x2209260: add    rsp,0x8
    0x2209264: pop    rbx
    0x2209265: pop    r14
    0x2209267: ret
    */
    throw "TODO: reconstruct 0x2209230";
}
// XP2 pending 0x2209270
void GameCore::Definition::RandomEvent_Frequency::SetRealismSettingType(const char * realismSettingType) {
    /* XP2 assembly
    0x2209270: push   r14
    0x2209272: push   rbx
    0x2209273: push   rax
    0x2209274: mov    rbx,rsi
    0x2209277: mov    r14,rdi
    0x220927a: lea    rdi,[r14+0x30]
    0x220927e: test   rbx,rbx
    0x2209281: je     2209295
    0x2209283: mov    rsi,rbx
    0x2209286: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220928b: mov    rdi,rbx
    0x220928e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2209293: jmp    220929c
    0x2209295: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220929a: xor    eax,eax
    0x220929c: mov    DWORD PTR [r14+0x1c],eax
    0x22092a0: add    rsp,0x8
    0x22092a4: pop    rbx
    0x22092a5: pop    r14
    0x22092a7: ret
    */
    throw "TODO: reconstruct 0x2209270";
}
// XP2 pending 0x231dab0
void GameCore::Definition::RandomEvent_Frequency::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231dab0: ret
    */
    throw "TODO: reconstruct 0x231dab0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_FrequencyCollectionBuilder
// XP2 pending 0x22092b0
GameCore::Definition::RandomEvent_Frequency * GameCore::Definition::RandomEvent_FrequencyCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22092b0: push   r14
    0x22092b2: push   rbx
    0x22092b3: push   rax
    0x22092b4: mov    r14,rdi
    0x22092b7: mov    edi,0x38
    0x22092bc: call   1e72570 <operator new(unsigned long)@plt>
    0x22092c1: mov    rbx,rax
    0x22092c4: xorps  xmm0,xmm0
    0x22092c7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22092cb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22092cf: movaps XMMWORD PTR [rbx],xmm0
    0x22092d2: mov    QWORD PTR [rbx+0x30],0x0
    0x22092da: mov    rdi,rbx
    0x22092dd: call   1eb6120 <GameCore::Definition::RandomEvent_Frequency::RandomEvent_Frequency()@plt>
    0x22092e2: mov    rax,QWORD PTR [r14]
    0x22092e5: xor    esi,esi
    0x22092e7: mov    rdi,r14
    0x22092ea: call   QWORD PTR [rax+0xf8]
    0x22092f0: mov    rdi,rbx
    0x22092f3: mov    esi,eax
    0x22092f5: call   1f20ae0 <GameCore::Definition::RandomEvent_Frequency::SetDatabaseRowId(int)@plt>
    0x22092fa: mov    rax,QWORD PTR [r14]
    0x22092fd: mov    esi,0x1
    0x2209302: mov    rdi,r14
    0x2209305: call   QWORD PTR [rax+0x118]
    0x220930b: mov    rdi,rbx
    0x220930e: call   1e418e0 <GameCore::Definition::RandomEvent_Frequency::SetOccurrencesPerGame(float)@plt>
    0x2209313: mov    rax,QWORD PTR [r14]
    0x2209316: mov    esi,0x2
    0x220931b: mov    rdi,r14
    0x220931e: call   QWORD PTR [rax+0xe8]
    0x2209324: mov    rdi,rbx
    0x2209327: mov    rsi,rax
    0x220932a: call   1f8c8c0 <GameCore::Definition::RandomEvent_Frequency::SetRandomEventType(char const*)@plt>
    0x220932f: mov    rax,QWORD PTR [r14]
    0x2209332: mov    esi,0x3
    0x2209337: mov    rdi,r14
    0x220933a: call   QWORD PTR [rax+0xe8]
    0x2209340: mov    rdi,rbx
    0x2209343: mov    rsi,rax
    0x2209346: call   1e4bdc0 <GameCore::Definition::RandomEvent_Frequency::SetRealismSettingType(char const*)@plt>
    0x220934b: mov    rax,rbx
    0x220934e: add    rsp,0x8
    0x2209352: pop    rbx
    0x2209353: pop    r14
    0x2209355: ret
    0x2209356: mov    r14,rax
    0x2209359: mov    rdi,rbx
    0x220935c: call   1e79f60 <operator delete(void*)@plt>
    0x2209361: mov    rdi,r14
    0x2209364: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22092b0";
}
// XP2 pending 0x2209370
const char * GameCore::Definition::RandomEvent_FrequencyCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2209370: lea    rax,[rip+0xc36cce]        # 2e40045 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa425>
    0x2209377: ret
    */
    throw "TODO: reconstruct 0x2209370";
}
// XP2 pending 0x2209380
const char * GameCore::Definition::RandomEvent_FrequencyCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2209380: lea    rax,[rip+0xc36ceb]        # 2e40072 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa452>
    0x2209387: ret
    */
    throw "TODO: reconstruct 0x2209380";
}
#endif // XP2 scaffold
