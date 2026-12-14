
#if 0 // XP2 scaffold
// GameCore::Definition::Season
// XP2 pending 0x226e1e0
GameCore::Definition::Season::Season() {
    /* XP2 assembly
    0x226e1e0: push   r15
    0x226e1e2: push   r14
    0x226e1e4: push   rbx
    0x226e1e5: mov    rbx,rdi
    0x226e1e8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226e1ed: mov    rax,QWORD PTR [rip+0x1899fac]        # 3b081a0 <vtable for GameCore::Definition::Season+0xe0bf8>
    0x226e1f4: add    rax,0x10
    0x226e1f8: mov    QWORD PTR [rbx],rax
    0x226e1fb: lea    r14,[rbx+0x20]
    0x226e1ff: mov    rdi,r14
    0x226e202: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226e207: lea    rdi,[rbx+0x28]
    0x226e20b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226e210: pop    rbx
    0x226e211: pop    r14
    0x226e213: pop    r15
    0x226e215: ret
    0x226e216: mov    r15,rax
    0x226e219: mov    rdi,r14
    0x226e21c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226e221: jmp    226e226
    0x226e223: mov    r15,rax
    0x226e226: mov    rdi,rbx
    0x226e229: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226e22e: mov    rdi,r15
    0x226e231: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226e1e0";
}
// XP2 pending 0x2280320
GameCore::Definition::Season::~Season() {
    /* XP2 assembly
    0x2280320: push   rbx
    0x2280321: mov    rbx,rdi
    0x2280324: mov    rax,QWORD PTR [rip+0x1887e75]        # 3b081a0 <vtable for GameCore::Definition::Season+0xe0bf8>
    0x228032b: add    rax,0x10
    0x228032f: mov    QWORD PTR [rbx],rax
    0x2280332: lea    rdi,[rbx+0x28]
    0x2280336: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228033b: lea    rdi,[rbx+0x20]
    0x228033f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280344: mov    rdi,rbx
    0x2280347: pop    rbx
    0x2280348: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2280320";
}
// XP2 pending 0x2280350
GameCore::Definition::Season::~Season() {
    /* XP2 assembly
    0x2280350: push   rbx
    0x2280351: mov    rbx,rdi
    0x2280354: call   1f423e0 <GameCore::Definition::Season::~Season()@plt>
    0x2280359: mov    rdi,rbx
    0x228035c: pop    rbx
    0x228035d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2280350";
}
// XP2 pending 0x226e240
void GameCore::Definition::Season::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x226e240: mov    DWORD PTR [rdi+0x10],esi
    0x226e243: ret
    */
    throw "TODO: reconstruct 0x226e240";
}
// XP2 pending 0x2303c50
void GameCore::Definition::Season::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x2303c50: mov    DWORD PTR [rdi+0x14],esi
    0x2303c53: ret
    */
    throw "TODO: reconstruct 0x2303c50";
}
// XP2 pending 0x2304180
uint32 GameCore::Definition::Season::GetTypeHash() const {
    /* XP2 assembly
    0x2304180: mov    eax,DWORD PTR [rdi+0x18]
    0x2304183: ret
    */
    throw "TODO: reconstruct 0x2304180";
}
// XP2 pending 0x231e340
const char * GameCore::Definition::Season::GetTypeName() const {
    /* XP2 assembly
    0x231e340: add    rdi,0x28
    0x231e344: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231e340";
}
// XP2 pending 0x29651f0
const char * GameCore::Definition::Season::GetDescription() const {
    /* XP2 assembly
    0x29651f0: add    rdi,0x20
    0x29651f4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x29651f0";
}
// XP2 pending 0x2217630
void GameCore::Definition::Season::SetDescription(const char * description) {
    /* XP2 assembly
    0x2217630: add    rdi,0x20
    0x2217634: test   rsi,rsi
    0x2217637: je     221763e
    0x2217639: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221763e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2217630";
}
// XP2 pending 0x2217650
void GameCore::Definition::Season::SetSeasonType(const char * seasonType) {
    /* XP2 assembly
    0x2217650: push   r14
    0x2217652: push   rbx
    0x2217653: push   rax
    0x2217654: mov    rbx,rsi
    0x2217657: mov    r14,rdi
    0x221765a: lea    rdi,[r14+0x28]
    0x221765e: test   rbx,rbx
    0x2217661: je     2217675
    0x2217663: mov    rsi,rbx
    0x2217666: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221766b: mov    rdi,rbx
    0x221766e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2217673: jmp    221767c
    0x2217675: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221767a: xor    eax,eax
    0x221767c: mov    DWORD PTR [r14+0x18],eax
    0x2217680: add    rsp,0x8
    0x2217684: pop    rbx
    0x2217685: pop    r14
    0x2217687: ret
    */
    throw "TODO: reconstruct 0x2217650";
}
// XP2 pending 0x231e310
void GameCore::Definition::Season::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231e310: push   r14
    0x231e312: push   rbx
    0x231e313: push   rax
    0x231e314: mov    r14,rsi
    0x231e317: mov    rbx,rdi
    0x231e31a: call   1e5b410 <GameCore::Definition::Season::GetTypeName() const@plt>
    0x231e31f: mov    rdi,rbx
    0x231e322: mov    rsi,r14
    0x231e325: mov    rdx,rax
    0x231e328: add    rsp,0x8
    0x231e32c: pop    rbx
    0x231e32d: pop    r14
    0x231e32f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231e310";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::SeasonCollectionBuilder
// XP2 pending 0x2217690
GameCore::Definition::Season * GameCore::Definition::SeasonCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2217690: push   r14
    0x2217692: push   rbx
    0x2217693: push   rax
    0x2217694: mov    r14,rdi
    0x2217697: mov    edi,0x30
    0x221769c: call   1e72570 <operator new(unsigned long)@plt>
    0x22176a1: mov    rbx,rax
    0x22176a4: xorps  xmm0,xmm0
    0x22176a7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22176ab: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22176af: movaps XMMWORD PTR [rbx],xmm0
    0x22176b2: mov    rdi,rbx
    0x22176b5: call   1f2ee60 <GameCore::Definition::Season::Season()@plt>
    0x22176ba: mov    rax,QWORD PTR [r14]
    0x22176bd: xor    esi,esi
    0x22176bf: mov    rdi,r14
    0x22176c2: call   QWORD PTR [rax+0xf8]
    0x22176c8: mov    rdi,rbx
    0x22176cb: mov    esi,eax
    0x22176cd: call   1ef4c50 <GameCore::Definition::Season::SetDatabaseRowId(int)@plt>
    0x22176d2: mov    rax,QWORD PTR [r14]
    0x22176d5: mov    esi,0x1
    0x22176da: mov    rdi,r14
    0x22176dd: call   QWORD PTR [rax+0xe8]
    0x22176e3: mov    rdi,rbx
    0x22176e6: mov    rsi,rax
    0x22176e9: call   1f42df0 <GameCore::Definition::Season::SetDescription(char const*)@plt>
    0x22176ee: mov    rax,QWORD PTR [r14]
    0x22176f1: mov    esi,0x2
    0x22176f6: mov    rdi,r14
    0x22176f9: call   QWORD PTR [rax+0xe8]
    0x22176ff: mov    rdi,rbx
    0x2217702: mov    rsi,rax
    0x2217705: call   1f7f3f0 <GameCore::Definition::Season::SetSeasonType(char const*)@plt>
    0x221770a: mov    rax,rbx
    0x221770d: add    rsp,0x8
    0x2217711: pop    rbx
    0x2217712: pop    r14
    0x2217714: ret
    0x2217715: mov    r14,rax
    0x2217718: mov    rdi,rbx
    0x221771b: call   1e79f60 <operator delete(void*)@plt>
    0x2217720: mov    rdi,r14
    0x2217723: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2217690";
}
// XP2 pending 0x2217730
const char * GameCore::Definition::SeasonCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2217730: lea    rax,[rip+0xc29d4f]        # 2e41486 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb866>
    0x2217737: ret
    */
    throw "TODO: reconstruct 0x2217730";
}
// XP2 pending 0x2217740
const char * GameCore::Definition::SeasonCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2217740: lea    rax,[rip+0xc29d5c]        # 2e414a3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb883>
    0x2217747: ret
    */
    throw "TODO: reconstruct 0x2217740";
}
#endif // XP2 scaffold
