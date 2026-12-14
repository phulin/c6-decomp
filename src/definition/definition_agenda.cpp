
#if 0 // XP2 scaffold
// GameCore::Definition::Agenda
// XP2 pending 0x2220790
GameCore::Definition::Agenda::Agenda() {
    /* XP2 assembly
    0x2220790: push   r15
    0x2220792: push   r14
    0x2220794: push   r13
    0x2220796: push   r12
    0x2220798: push   rbx
    0x2220799: mov    rbx,rdi
    0x222079c: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22207a1: mov    rax,QWORD PTR [rip+0x18f7400]        # 3b17ba8 <vtable for GameCore::Definition::Agenda+0xf4780>
    0x22207a8: add    rax,0x10
    0x22207ac: mov    QWORD PTR [rbx],rax
    0x22207af: lea    r14,[rbx+0x20]
    0x22207b3: mov    rdi,r14
    0x22207b6: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22207bb: lea    r15,[rbx+0x28]
    0x22207bf: mov    rdi,r15
    0x22207c2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22207c7: lea    r13,[rbx+0x30]
    0x22207cb: mov    rdi,r13
    0x22207ce: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22207d3: lea    rdi,[rbx+0x38]
    0x22207d7: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22207dc: lea    rdi,[rbx+0x48]
    0x22207e0: call   1f2ca00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>::DefinitionReferenceCollection()@plt>
    0x22207e5: lea    rdi,[rbx+0x60]
    0x22207e9: call   1f32610 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>::DefinitionReferenceCollection()@plt>
    0x22207ee: lea    rdi,[rbx+0x78]
    0x22207f2: call   1f2ca00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>::DefinitionReferenceCollection()@plt>
    0x22207f7: add    rbx,0x90
    0x22207fe: mov    rdi,rbx
    0x2220801: pop    rbx
    0x2220802: pop    r12
    0x2220804: pop    r13
    0x2220806: pop    r14
    0x2220808: pop    r15
    0x222080a: jmp    1e1f280 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::DefinitionReferenceCollection()@plt>
    0x222080f: mov    r12,rax
    0x2220812: mov    rdi,r13
    0x2220815: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222081a: jmp    222081f
    0x222081c: mov    r12,rax
    0x222081f: mov    rdi,r15
    0x2220822: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2220827: jmp    222082c
    0x2220829: mov    r12,rax
    0x222082c: mov    rdi,r14
    0x222082f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2220834: jmp    2220839
    0x2220836: mov    r12,rax
    0x2220839: mov    rdi,rbx
    0x222083c: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2220841: mov    rdi,r12
    0x2220844: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2220790";
}
// XP2 pending 0x2278180
GameCore::Definition::Agenda::~Agenda() {
    /* XP2 assembly
    0x2278180: push   rbx
    0x2278181: mov    rbx,rdi
    0x2278184: mov    rax,QWORD PTR [rip+0x189fa1d]        # 3b17ba8 <vtable for GameCore::Definition::Agenda+0xf4780>
    0x227818b: add    rax,0x10
    0x227818f: mov    QWORD PTR [rbx],rax
    0x2278192: lea    rdi,[rbx+0x90]
    0x2278199: call   1f6a3a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::~DefinitionReferenceCollection()@plt>
    0x227819e: lea    rdi,[rbx+0x78]
    0x22781a2: call   1fa2530 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>::~DefinitionReferenceCollection()@plt>
    0x22781a7: lea    rdi,[rbx+0x60]
    0x22781ab: call   1ef9460 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>::~DefinitionReferenceCollection()@plt>
    0x22781b0: lea    rdi,[rbx+0x48]
    0x22781b4: call   1fa2530 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>::~DefinitionReferenceCollection()@plt>
    0x22781b9: lea    rdi,[rbx+0x38]
    0x22781bd: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22781c2: lea    rdi,[rbx+0x30]
    0x22781c6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22781cb: lea    rdi,[rbx+0x28]
    0x22781cf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22781d4: lea    rdi,[rbx+0x20]
    0x22781d8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22781dd: mov    rdi,rbx
    0x22781e0: pop    rbx
    0x22781e1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2278180";
}
// XP2 pending 0x22781f0
GameCore::Definition::Agenda::~Agenda() {
    /* XP2 assembly
    0x22781f0: push   rbx
    0x22781f1: mov    rbx,rdi
    0x22781f4: call   1f5a3e0 <GameCore::Definition::Agenda::~Agenda()@plt>
    0x22781f9: mov    rdi,rbx
    0x22781fc: pop    rbx
    0x22781fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x22781f0";
}
// XP2 pending 0x210b400
int32 GameCore::Definition::Agenda::GetDatabaseRowId() const {
    /* XP2 assembly
    0x210b400: mov    eax,DWORD PTR [rdi+0x10]
    0x210b403: ret
    */
    throw "TODO: reconstruct 0x210b400";
}
// XP2 pending 0x2220850
void GameCore::Definition::Agenda::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2220850: mov    DWORD PTR [rdi+0x10],esi
    0x2220853: ret
    */
    throw "TODO: reconstruct 0x2220850";
}
// XP2 pending 0x22a6e30
void GameCore::Definition::Agenda::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22a6e30: mov    DWORD PTR [rdi+0x14],esi
    0x22a6e33: ret
    */
    throw "TODO: reconstruct 0x22a6e30";
}
// XP2 pending 0x231a9c0
const char * GameCore::Definition::Agenda::GetTypeName() const {
    /* XP2 assembly
    0x231a9c0: add    rdi,0x20
    0x231a9c4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231a9c0";
}
// XP2 pending 0x21e7f80
void GameCore::Definition::Agenda::SetAgendaType(const char * agendaType) {
    /* XP2 assembly
    0x21e7f80: push   r14
    0x21e7f82: push   rbx
    0x21e7f83: push   rax
    0x21e7f84: mov    rbx,rsi
    0x21e7f87: mov    r14,rdi
    0x21e7f8a: lea    rdi,[r14+0x20]
    0x21e7f8e: test   rbx,rbx
    0x21e7f91: je     21e7fa5
    0x21e7f93: mov    rsi,rbx
    0x21e7f96: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e7f9b: mov    rdi,rbx
    0x21e7f9e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21e7fa3: jmp    21e7fac
    0x21e7fa5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21e7faa: xor    eax,eax
    0x21e7fac: mov    DWORD PTR [r14+0x18],eax
    0x21e7fb0: add    rsp,0x8
    0x21e7fb4: pop    rbx
    0x21e7fb5: pop    r14
    0x21e7fb7: ret
    */
    throw "TODO: reconstruct 0x21e7f80";
}
// XP2 pending 0x21e7fc0
void GameCore::Definition::Agenda::SetDescription(const char * description) {
    /* XP2 assembly
    0x21e7fc0: add    rdi,0x28
    0x21e7fc4: test   rsi,rsi
    0x21e7fc7: je     21e7fce
    0x21e7fc9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e7fce: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21e7fc0";
}
// XP2 pending 0x26ae8e0
const char * GameCore::Definition::Agenda::GetName() const {
    /* XP2 assembly
    0x26ae8e0: add    rdi,0x30
    0x26ae8e4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26ae8e0";
}
// XP2 pending 0x21e7fe0
void GameCore::Definition::Agenda::SetName(const char * name) {
    /* XP2 assembly
    0x21e7fe0: add    rdi,0x30
    0x21e7fe4: test   rsi,rsi
    0x21e7fe7: je     21e7fee
    0x21e7fe9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e7fee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21e7fe0";
}
// XP2 pending 0x214f8a0
const char * GameCore::Definition::Agenda::GetOperationList() const {
    /* XP2 assembly
    0x214f8a0: push   rbx
    0x214f8a1: mov    rbx,rdi
    0x214f8a4: add    rbx,0x38
    0x214f8a8: mov    rdi,rbx
    0x214f8ab: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x214f8b0: test   al,al
    0x214f8b2: je     214f8c5
    0x214f8b4: mov    rdi,rbx
    0x214f8b7: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x214f8bc: mov    rdi,rax
    0x214f8bf: pop    rbx
    0x214f8c0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x214f8c5: xor    eax,eax
    0x214f8c7: pop    rbx
    0x214f8c8: ret
    */
    throw "TODO: reconstruct 0x214f8a0";
}
// XP2 pending 0x21e8000
void GameCore::Definition::Agenda::SetOperationList(const char * operationList) {
    /* XP2 assembly
    0x21e8000: push   r14
    0x21e8002: push   rbx
    0x21e8003: push   rax
    0x21e8004: mov    rbx,rdi
    0x21e8007: test   rsi,rsi
    0x21e800a: je     21e8036
    0x21e800c: mov    r14,rsp
    0x21e800f: mov    rdi,r14
    0x21e8012: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e8017: add    rbx,0x38
    0x21e801b: mov    rdi,rbx
    0x21e801e: mov    rsi,r14
    0x21e8021: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e8026: mov    rdi,rsp
    0x21e8029: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e802e: add    rsp,0x8
    0x21e8032: pop    rbx
    0x21e8033: pop    r14
    0x21e8035: ret
    0x21e8036: add    rbx,0x38
    0x21e803a: mov    rdi,rbx
    0x21e803d: add    rsp,0x8
    0x21e8041: pop    rbx
    0x21e8042: pop    r14
    0x21e8044: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e8049: mov    rbx,rax
    0x21e804c: mov    rdi,rsp
    0x21e804f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e8054: mov    rdi,rbx
    0x21e8057: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e8000";
}
// XP2 pending 0x2282510
void GameCore::Definition::Agenda::SetFirstExclusions(GameCore::Definition::AgendaReferenceCollection && firstExclusions) {
    /* XP2 assembly
    0x2282510: add    rdi,0x48
    0x2282514: jmp    1f7fbc0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>&&)@plt>
    */
    throw "TODO: reconstruct 0x2282510";
}
// XP2 pending 0x2282890
void GameCore::Definition::Agenda::SetRandomAgendaCollection(GameCore::Definition::RandomAgendaReferenceCollection && randomAgendaCollection) {
    /* XP2 assembly
    0x2282890: add    rdi,0x60
    0x2282894: jmp    1e59c60 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>&&)@plt>
    */
    throw "TODO: reconstruct 0x2282890";
}
// XP2 pending 0x2282950
void GameCore::Definition::Agenda::SetSecondExclusions(GameCore::Definition::AgendaReferenceCollection && secondExclusions) {
    /* XP2 assembly
    0x2282950: add    rdi,0x78
    0x2282954: jmp    1f7fbc0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>&&)@plt>
    */
    throw "TODO: reconstruct 0x2282950";
}
// XP2 pending 0x2915650
const GameCore::Definition::TraitReferenceCollection & GameCore::Definition::Agenda::GetTraitCollection() const {
    /* XP2 assembly
    0x2915650: lea    rax,[rdi+0x90]
    0x2915657: ret
    */
    throw "TODO: reconstruct 0x2915650";
}
// XP2 pending 0x2282c40
void GameCore::Definition::Agenda::SetTraitCollection(GameCore::Definition::TraitReferenceCollection && traitCollection) {
    /* XP2 assembly
    0x2282c40: add    rdi,0x90
    0x2282c47: jmp    1f4deb0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>&&)@plt>
    */
    throw "TODO: reconstruct 0x2282c40";
}
// XP2 pending 0x231a990
void GameCore::Definition::Agenda::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231a990: push   r14
    0x231a992: push   rbx
    0x231a993: push   rax
    0x231a994: mov    r14,rsi
    0x231a997: mov    rbx,rdi
    0x231a99a: call   1fa0130 <GameCore::Definition::Agenda::GetTypeName() const@plt>
    0x231a99f: mov    rdi,rbx
    0x231a9a2: mov    rsi,r14
    0x231a9a5: mov    rdx,rax
    0x231a9a8: add    rsp,0x8
    0x231a9ac: pop    rbx
    0x231a9ad: pop    r14
    0x231a9af: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231a990";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AgendaCollectionBuilder
// XP2 pending 0x21e8060
GameCore::Definition::Agenda * GameCore::Definition::AgendaCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21e8060: push   r14
    0x21e8062: push   rbx
    0x21e8063: push   rax
    0x21e8064: mov    r14,rdi
    0x21e8067: mov    edi,0xa8
    0x21e806c: call   1e72570 <operator new(unsigned long)@plt>
    0x21e8071: mov    rbx,rax
    0x21e8074: xorps  xmm0,xmm0
    0x21e8077: movaps XMMWORD PTR [rbx+0x90],xmm0
    0x21e807e: movaps XMMWORD PTR [rbx+0x80],xmm0
    0x21e8085: movaps XMMWORD PTR [rbx+0x70],xmm0
    0x21e8089: movaps XMMWORD PTR [rbx+0x60],xmm0
    0x21e808d: movaps XMMWORD PTR [rbx+0x50],xmm0
    0x21e8091: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x21e8095: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21e8099: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21e809d: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21e80a1: movaps XMMWORD PTR [rbx],xmm0
    0x21e80a4: mov    QWORD PTR [rbx+0xa0],0x0
    0x21e80af: mov    rdi,rbx
    0x21e80b2: call   1dff850 <GameCore::Definition::Agenda::Agenda()@plt>
    0x21e80b7: mov    rax,QWORD PTR [r14]
    0x21e80ba: xor    esi,esi
    0x21e80bc: mov    rdi,r14
    0x21e80bf: call   QWORD PTR [rax+0xf8]
    0x21e80c5: mov    rdi,rbx
    0x21e80c8: mov    esi,eax
    0x21e80ca: call   1ecf3a0 <GameCore::Definition::Agenda::SetDatabaseRowId(int)@plt>
    0x21e80cf: mov    rax,QWORD PTR [r14]
    0x21e80d2: mov    esi,0x1
    0x21e80d7: mov    rdi,r14
    0x21e80da: call   QWORD PTR [rax+0xe8]
    0x21e80e0: mov    rdi,rbx
    0x21e80e3: mov    rsi,rax
    0x21e80e6: call   1e66e80 <GameCore::Definition::Agenda::SetAgendaType(char const*)@plt>
    0x21e80eb: mov    rax,QWORD PTR [r14]
    0x21e80ee: mov    esi,0x2
    0x21e80f3: mov    rdi,r14
    0x21e80f6: call   QWORD PTR [rax+0xe8]
    0x21e80fc: mov    rdi,rbx
    0x21e80ff: mov    rsi,rax
    0x21e8102: call   1e99740 <GameCore::Definition::Agenda::SetDescription(char const*)@plt>
    0x21e8107: mov    rax,QWORD PTR [r14]
    0x21e810a: mov    esi,0x3
    0x21e810f: mov    rdi,r14
    0x21e8112: call   QWORD PTR [rax+0xe8]
    0x21e8118: mov    rdi,rbx
    0x21e811b: mov    rsi,rax
    0x21e811e: call   1e45630 <GameCore::Definition::Agenda::SetName(char const*)@plt>
    0x21e8123: mov    rax,QWORD PTR [r14]
    0x21e8126: mov    esi,0x4
    0x21e812b: mov    rdi,r14
    0x21e812e: call   QWORD PTR [rax+0xd0]
    0x21e8134: cmp    eax,0x5
    0x21e8137: jne    21e8140
    0x21e8139: xor    esi,esi
    0x21e813b: mov    rdi,rbx
    0x21e813e: jmp    21e8157
    0x21e8140: mov    rax,QWORD PTR [r14]
    0x21e8143: mov    esi,0x4
    0x21e8148: mov    rdi,r14
    0x21e814b: call   QWORD PTR [rax+0xe8]
    0x21e8151: mov    rdi,rbx
    0x21e8154: mov    rsi,rax
    0x21e8157: call   1f598f0 <GameCore::Definition::Agenda::SetOperationList(char const*)@plt>
    0x21e815c: mov    rax,rbx
    0x21e815f: add    rsp,0x8
    0x21e8163: pop    rbx
    0x21e8164: pop    r14
    0x21e8166: ret
    0x21e8167: mov    r14,rax
    0x21e816a: mov    rdi,rbx
    0x21e816d: call   1e79f60 <operator delete(void*)@plt>
    0x21e8172: mov    rdi,r14
    0x21e8175: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e8060";
}
// XP2 pending 0x21e8180
const char * GameCore::Definition::AgendaCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21e8180: lea    rax,[rip+0xc4dd78]        # 2e35eff <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2df>
    0x21e8187: ret
    */
    throw "TODO: reconstruct 0x21e8180";
}
// XP2 pending 0x21e8190
const char * GameCore::Definition::AgendaCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21e8190: lea    rax,[rip+0xc4dd85]        # 2e35f1c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2fc>
    0x21e8197: ret
    */
    throw "TODO: reconstruct 0x21e8190";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AgendaFirstExclusionsPropertyBuilder
// XP2 pending 0x2282270
const char * GameCore::Definition::AgendaFirstExclusionsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2282270: lea    rax,[rip+0xbc1fd0]        # 2e44247 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xe627>
    0x2282277: ret
    */
    throw "TODO: reconstruct 0x2282270";
}
// XP2 pending 0x22822d0
void GameCore::Definition::AgendaFirstExclusionsPropertyBuilder::AssignProperty(GameCore::Definition::Agenda * agenda, GameCore::Definition::AgendaReferenceCollection && firstExclusions) {
    /* XP2 assembly
    0x22822d0: jmp    1f194d0 <GameCore::Definition::Agenda::SetFirstExclusions(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>&&)@plt>
    */
    throw "TODO: reconstruct 0x22822d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AgendaRandomAgendaCollectionPropertyBuilder
// XP2 pending 0x22825b0
const char * GameCore::Definition::AgendaRandomAgendaCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22825b0: lea    rax,[rip+0xbc1d57]        # 2e4430e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xe6ee>
    0x22825b7: ret
    */
    throw "TODO: reconstruct 0x22825b0";
}
// XP2 pending 0x2282640
void GameCore::Definition::AgendaRandomAgendaCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Agenda * agenda, GameCore::Definition::RandomAgendaReferenceCollection && randomAgendaCollection) {
    /* XP2 assembly
    0x2282640: jmp    1f6ffa0 <GameCore::Definition::Agenda::SetRandomAgendaCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>&&)@plt>
    */
    throw "TODO: reconstruct 0x2282640";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AgendaSecondExclusionsPropertyBuilder
// XP2 pending 0x2282930
const char * GameCore::Definition::AgendaSecondExclusionsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2282930: lea    rax,[rip+0xbc1a63]        # 2e4439a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xe77a>
    0x2282937: ret
    */
    throw "TODO: reconstruct 0x2282930";
}
// XP2 pending 0x2282940
void GameCore::Definition::AgendaSecondExclusionsPropertyBuilder::AssignProperty(GameCore::Definition::Agenda * agenda, GameCore::Definition::AgendaReferenceCollection && secondExclusions) {
    /* XP2 assembly
    0x2282940: jmp    1f7ef20 <GameCore::Definition::Agenda::SetSecondExclusions(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>&&)@plt>
    */
    throw "TODO: reconstruct 0x2282940";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AgendaTraitCollectionPropertyBuilder
// XP2 pending 0x2282960
const char * GameCore::Definition::AgendaTraitCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2282960: lea    rax,[rip+0xbc1afa]        # 2e44461 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xe841>
    0x2282967: ret
    */
    throw "TODO: reconstruct 0x2282960";
}
// XP2 pending 0x22829f0
void GameCore::Definition::AgendaTraitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Agenda * agenda, GameCore::Definition::TraitReferenceCollection && traitCollection) {
    /* XP2 assembly
    0x22829f0: jmp    1f1cef0 <GameCore::Definition::Agenda::SetTraitCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>&&)@plt>
    */
    throw "TODO: reconstruct 0x22829f0";
}
#endif // XP2 scaffold
