
#if 0 // XP2 scaffold
// GameCore::Definition::CorporationName
// XP2 pending 0x222b4a0
GameCore::Definition::CorporationName::CorporationName() {
    /* XP2 assembly
    0x222b4a0: push   r15
    0x222b4a2: push   r14
    0x222b4a4: push   rbx
    0x222b4a5: mov    rbx,rdi
    0x222b4a8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222b4ad: mov    rax,QWORD PTR [rip+0x18ecc24]        # 3b180d8 <vtable for GameCore::Definition::CorporationName+0xf3d70>
    0x222b4b4: add    rax,0x10
    0x222b4b8: mov    QWORD PTR [rbx],rax
    0x222b4bb: lea    r14,[rbx+0x20]
    0x222b4bf: mov    rdi,r14
    0x222b4c2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222b4c7: lea    rdi,[rbx+0x28]
    0x222b4cb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222b4d0: pop    rbx
    0x222b4d1: pop    r14
    0x222b4d3: pop    r15
    0x222b4d5: ret
    0x222b4d6: mov    r15,rax
    0x222b4d9: mov    rdi,r14
    0x222b4dc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222b4e1: jmp    222b4e6
    0x222b4e3: mov    r15,rax
    0x222b4e6: mov    rdi,rbx
    0x222b4e9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222b4ee: mov    rdi,r15
    0x222b4f1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222b4a0";
}
// XP2 pending 0x227a420
GameCore::Definition::CorporationName::~CorporationName() {
    /* XP2 assembly
    0x227a420: push   rbx
    0x227a421: mov    rbx,rdi
    0x227a424: mov    rax,QWORD PTR [rip+0x189dcad]        # 3b180d8 <vtable for GameCore::Definition::CorporationName+0xf3d70>
    0x227a42b: add    rax,0x10
    0x227a42f: mov    QWORD PTR [rbx],rax
    0x227a432: lea    rdi,[rbx+0x28]
    0x227a436: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a43b: lea    rdi,[rbx+0x20]
    0x227a43f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a444: mov    rdi,rbx
    0x227a447: pop    rbx
    0x227a448: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227a420";
}
// XP2 pending 0x227a450
GameCore::Definition::CorporationName::~CorporationName() {
    /* XP2 assembly
    0x227a450: push   rbx
    0x227a451: mov    rbx,rdi
    0x227a454: call   1ed24c0 <GameCore::Definition::CorporationName::~CorporationName()@plt>
    0x227a459: mov    rdi,rbx
    0x227a45c: pop    rbx
    0x227a45d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227a450";
}
// XP2 pending 0x222b500
void GameCore::Definition::CorporationName::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x222b500: mov    DWORD PTR [rdi+0x10],esi
    0x222b503: ret
    */
    throw "TODO: reconstruct 0x222b500";
}
// XP2 pending 0x22bafa0
void GameCore::Definition::CorporationName::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22bafa0: mov    DWORD PTR [rdi+0x14],esi
    0x22bafa3: ret
    */
    throw "TODO: reconstruct 0x22bafa0";
}
// XP2 pending 0x222b510
void GameCore::Definition::CorporationName::SetID(int32 iD) {
    /* XP2 assembly
    0x222b510: mov    DWORD PTR [rdi+0x18],esi
    0x222b513: ret
    */
    throw "TODO: reconstruct 0x222b510";
}
// XP2 pending 0x21f1a30
void GameCore::Definition::CorporationName::SetNameType(const char * nameType) {
    /* XP2 assembly
    0x21f1a30: add    rdi,0x20
    0x21f1a34: test   rsi,rsi
    0x21f1a37: je     21f1a3e
    0x21f1a39: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f1a3e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f1a30";
}
// XP2 pending 0x21f1a50
void GameCore::Definition::CorporationName::SetTextKey(const char * textKey) {
    /* XP2 assembly
    0x21f1a50: add    rdi,0x28
    0x21f1a54: test   rsi,rsi
    0x21f1a57: je     21f1a5e
    0x21f1a59: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f1a5e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f1a50";
}
// XP2 pending 0x231b5d0
void GameCore::Definition::CorporationName::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b5d0: ret
    */
    throw "TODO: reconstruct 0x231b5d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CorporationNameCollectionBuilder
// XP2 pending 0x21f1a70
GameCore::Definition::CorporationName * GameCore::Definition::CorporationNameCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f1a70: push   r14
    0x21f1a72: push   rbx
    0x21f1a73: push   rax
    0x21f1a74: mov    r14,rdi
    0x21f1a77: mov    edi,0x30
    0x21f1a7c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f1a81: mov    rbx,rax
    0x21f1a84: xorps  xmm0,xmm0
    0x21f1a87: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f1a8b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f1a8f: movaps XMMWORD PTR [rbx],xmm0
    0x21f1a92: mov    rdi,rbx
    0x21f1a95: call   1e102f0 <GameCore::Definition::CorporationName::CorporationName()@plt>
    0x21f1a9a: mov    rax,QWORD PTR [r14]
    0x21f1a9d: xor    esi,esi
    0x21f1a9f: mov    rdi,r14
    0x21f1aa2: call   QWORD PTR [rax+0xf8]
    0x21f1aa8: mov    rdi,rbx
    0x21f1aab: mov    esi,eax
    0x21f1aad: call   1f38470 <GameCore::Definition::CorporationName::SetDatabaseRowId(int)@plt>
    0x21f1ab2: mov    rax,QWORD PTR [r14]
    0x21f1ab5: mov    esi,0x1
    0x21f1aba: mov    rdi,r14
    0x21f1abd: call   QWORD PTR [rax+0xf8]
    0x21f1ac3: mov    rdi,rbx
    0x21f1ac6: mov    esi,eax
    0x21f1ac8: call   1efb7f0 <GameCore::Definition::CorporationName::SetID(int)@plt>
    0x21f1acd: mov    rax,QWORD PTR [r14]
    0x21f1ad0: mov    esi,0x2
    0x21f1ad5: mov    rdi,r14
    0x21f1ad8: call   QWORD PTR [rax+0xe8]
    0x21f1ade: mov    rdi,rbx
    0x21f1ae1: mov    rsi,rax
    0x21f1ae4: call   1ee4320 <GameCore::Definition::CorporationName::SetNameType(char const*)@plt>
    0x21f1ae9: mov    rax,QWORD PTR [r14]
    0x21f1aec: mov    esi,0x3
    0x21f1af1: mov    rdi,r14
    0x21f1af4: call   QWORD PTR [rax+0xe8]
    0x21f1afa: mov    rdi,rbx
    0x21f1afd: mov    rsi,rax
    0x21f1b00: call   1f95ce0 <GameCore::Definition::CorporationName::SetTextKey(char const*)@plt>
    0x21f1b05: mov    rax,rbx
    0x21f1b08: add    rsp,0x8
    0x21f1b0c: pop    rbx
    0x21f1b0d: pop    r14
    0x21f1b0f: ret
    0x21f1b10: mov    r14,rax
    0x21f1b13: mov    rdi,rbx
    0x21f1b16: call   1e79f60 <operator delete(void*)@plt>
    0x21f1b1b: mov    rdi,r14
    0x21f1b1e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f1a70";
}
// XP2 pending 0x21f1b30
const char * GameCore::Definition::CorporationNameCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f1b30: lea    rax,[rip+0xc46e46]        # 2e3897d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2d5d>
    0x21f1b37: ret
    */
    throw "TODO: reconstruct 0x21f1b30";
}
// XP2 pending 0x21f1b40
const char * GameCore::Definition::CorporationNameCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f1b40: lea    rax,[rip+0xc46e5c]        # 2e389a3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2d83>
    0x21f1b47: ret
    */
    throw "TODO: reconstruct 0x21f1b40";
}
#endif // XP2 scaffold
