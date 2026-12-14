
#if 0 // XP2 scaffold
// GameCore::Definition::Governor_XP2
// XP2 pending 0x2237640
GameCore::Definition::Governor_XP2::Governor_XP2() {
    /* XP2 assembly
    0x2237640: push   r14
    0x2237642: push   rbx
    0x2237643: push   rax
    0x2237644: mov    rbx,rdi
    0x2237647: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223764c: mov    rax,QWORD PTR [rip+0x18e7c2d]        # 3b1f280 <vtable for GameCore::Definition::Governor_XP2+0xf9c98>
    0x2237653: add    rax,0x10
    0x2237657: mov    QWORD PTR [rbx],rax
    0x223765a: lea    rdi,[rbx+0x20]
    0x223765e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237663: add    rsp,0x8
    0x2237667: pop    rbx
    0x2237668: pop    r14
    0x223766a: ret
    0x223766b: mov    r14,rax
    0x223766e: mov    rdi,rbx
    0x2237671: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2237676: mov    rdi,r14
    0x2237679: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2237640";
}
// XP2 pending 0x227cb30
GameCore::Definition::Governor_XP2::~Governor_XP2() {
    /* XP2 assembly
    0x227cb30: push   rbx
    0x227cb31: mov    rbx,rdi
    0x227cb34: mov    rax,QWORD PTR [rip+0x18a2745]        # 3b1f280 <vtable for GameCore::Definition::Governor_XP2+0xf9c98>
    0x227cb3b: add    rax,0x10
    0x227cb3f: mov    QWORD PTR [rbx],rax
    0x227cb42: lea    rdi,[rbx+0x20]
    0x227cb46: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cb4b: mov    rdi,rbx
    0x227cb4e: pop    rbx
    0x227cb4f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227cb30";
}
// XP2 pending 0x227cb60
GameCore::Definition::Governor_XP2::~Governor_XP2() {
    /* XP2 assembly
    0x227cb60: push   rbx
    0x227cb61: mov    rbx,rdi
    0x227cb64: call   1ed9e80 <GameCore::Definition::Governor_XP2::~Governor_XP2()@plt>
    0x227cb69: mov    rdi,rbx
    0x227cb6c: pop    rbx
    0x227cb6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227cb60";
}
// XP2 pending 0x2237680
void GameCore::Definition::Governor_XP2::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2237680: mov    DWORD PTR [rdi+0x10],esi
    0x2237683: ret
    */
    throw "TODO: reconstruct 0x2237680";
}
// XP2 pending 0x22d4880
void GameCore::Definition::Governor_XP2::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22d4880: mov    DWORD PTR [rdi+0x14],esi
    0x22d4883: ret
    */
    throw "TODO: reconstruct 0x22d4880";
}
// XP2 pending 0x231c530
const char * GameCore::Definition::Governor_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231c530: add    rdi,0x20
    0x231c534: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231c530";
}
// XP2 pending 0x2237690
void GameCore::Definition::Governor_XP2::SetIsAssignToMajor(bool assignToMajor) {
    /* XP2 assembly
    0x2237690: mov    al,BYTE PTR [rdi+0x28]
    0x2237693: and    al,0xfe
    0x2237695: or     al,sil
    0x2237698: mov    BYTE PTR [rdi+0x28],al
    0x223769b: ret
    */
    throw "TODO: reconstruct 0x2237690";
}
// XP2 pending 0x21fc100
void GameCore::Definition::Governor_XP2::SetGovernorType(const char * governorType) {
    /* XP2 assembly
    0x21fc100: push   r14
    0x21fc102: push   rbx
    0x21fc103: push   rax
    0x21fc104: mov    rbx,rsi
    0x21fc107: mov    r14,rdi
    0x21fc10a: lea    rdi,[r14+0x20]
    0x21fc10e: test   rbx,rbx
    0x21fc111: je     21fc125
    0x21fc113: mov    rsi,rbx
    0x21fc116: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fc11b: mov    rdi,rbx
    0x21fc11e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fc123: jmp    21fc12c
    0x21fc125: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fc12a: xor    eax,eax
    0x21fc12c: mov    DWORD PTR [r14+0x18],eax
    0x21fc130: add    rsp,0x8
    0x21fc134: pop    rbx
    0x21fc135: pop    r14
    0x21fc137: ret
    */
    throw "TODO: reconstruct 0x21fc100";
}
// XP2 pending 0x231c500
void GameCore::Definition::Governor_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c500: push   r14
    0x231c502: push   rbx
    0x231c503: push   rax
    0x231c504: mov    r14,rsi
    0x231c507: mov    rbx,rdi
    0x231c50a: call   1f10080 <GameCore::Definition::Governor_XP2::GetTypeName() const@plt>
    0x231c50f: mov    rdi,rbx
    0x231c512: mov    rsi,r14
    0x231c515: mov    rdx,rax
    0x231c518: add    rsp,0x8
    0x231c51c: pop    rbx
    0x231c51d: pop    r14
    0x231c51f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231c500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Governor_XP2CollectionBuilder
// XP2 pending 0x21fc140
GameCore::Definition::Governor_XP2 * GameCore::Definition::Governor_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fc140: push   r14
    0x21fc142: push   rbx
    0x21fc143: push   rax
    0x21fc144: mov    r14,rdi
    0x21fc147: mov    edi,0x30
    0x21fc14c: call   1e72570 <operator new(unsigned long)@plt>
    0x21fc151: mov    rbx,rax
    0x21fc154: xorps  xmm0,xmm0
    0x21fc157: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21fc15b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fc15f: movaps XMMWORD PTR [rbx],xmm0
    0x21fc162: mov    rdi,rbx
    0x21fc165: call   1e53dc0 <GameCore::Definition::Governor_XP2::Governor_XP2()@plt>
    0x21fc16a: mov    rax,QWORD PTR [r14]
    0x21fc16d: xor    esi,esi
    0x21fc16f: mov    rdi,r14
    0x21fc172: call   QWORD PTR [rax+0xf8]
    0x21fc178: mov    rdi,rbx
    0x21fc17b: mov    esi,eax
    0x21fc17d: call   1f1dc20 <GameCore::Definition::Governor_XP2::SetDatabaseRowId(int)@plt>
    0x21fc182: mov    rax,QWORD PTR [r14]
    0x21fc185: mov    esi,0x1
    0x21fc18a: mov    rdi,r14
    0x21fc18d: call   QWORD PTR [rax+0xf0]
    0x21fc193: movzx  esi,al
    0x21fc196: mov    rdi,rbx
    0x21fc199: call   1e8dcc0 <GameCore::Definition::Governor_XP2::SetIsAssignToMajor(bool)@plt>
    0x21fc19e: mov    rax,QWORD PTR [r14]
    0x21fc1a1: mov    esi,0x2
    0x21fc1a6: mov    rdi,r14
    0x21fc1a9: call   QWORD PTR [rax+0xe8]
    0x21fc1af: mov    rdi,rbx
    0x21fc1b2: mov    rsi,rax
    0x21fc1b5: call   1eb8dd0 <GameCore::Definition::Governor_XP2::SetGovernorType(char const*)@plt>
    0x21fc1ba: mov    rax,rbx
    0x21fc1bd: add    rsp,0x8
    0x21fc1c1: pop    rbx
    0x21fc1c2: pop    r14
    0x21fc1c4: ret
    0x21fc1c5: mov    r14,rax
    0x21fc1c8: mov    rdi,rbx
    0x21fc1cb: call   1e79f60 <operator delete(void*)@plt>
    0x21fc1d0: mov    rdi,r14
    0x21fc1d3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fc140";
}
// XP2 pending 0x21fc1e0
const char * GameCore::Definition::Governor_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fc1e0: lea    rax,[rip+0xc3fd73]        # 2e3bf5a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x633a>
    0x21fc1e7: ret
    */
    throw "TODO: reconstruct 0x21fc1e0";
}
// XP2 pending 0x21fc1f0
const char * GameCore::Definition::Governor_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fc1f0: lea    rax,[rip+0xc3fd86]        # 2e3bf7d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x635d>
    0x21fc1f7: ret
    */
    throw "TODO: reconstruct 0x21fc1f0";
}
#endif // XP2 scaffold
