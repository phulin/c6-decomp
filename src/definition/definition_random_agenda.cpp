
#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgenda
// XP2 pending 0x2244340
GameCore::Definition::RandomAgenda::RandomAgenda() {
    /* XP2 assembly
    0x2244340: push   r14
    0x2244342: push   rbx
    0x2244343: push   rax
    0x2244344: mov    rbx,rdi
    0x2244347: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x224434c: mov    rax,QWORD PTR [rip+0x18ca71d]        # 3b0ea70 <vtable for GameCore::Definition::RandomAgenda+0xe7f48>
    0x2244353: add    rax,0x10
    0x2244357: mov    QWORD PTR [rbx],rax
    0x224435a: lea    rdi,[rbx+0x20]
    0x224435e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2244363: add    rbx,0x30
    0x2244367: mov    rdi,rbx
    0x224436a: add    rsp,0x8
    0x224436e: pop    rbx
    0x224436f: pop    r14
    0x2244371: jmp    1f16160 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Leader>::DefinitionReferenceCollection()@plt>
    0x2244376: mov    r14,rax
    0x2244379: mov    rdi,rbx
    0x224437c: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2244381: mov    rdi,r14
    0x2244384: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2244340";
}
// XP2 pending 0x227f0f0
GameCore::Definition::RandomAgenda::~RandomAgenda() {
    /* XP2 assembly
    0x227f0f0: push   rbx
    0x227f0f1: mov    rbx,rdi
    0x227f0f4: mov    rax,QWORD PTR [rip+0x188f975]        # 3b0ea70 <vtable for GameCore::Definition::RandomAgenda+0xe7f48>
    0x227f0fb: add    rax,0x10
    0x227f0ff: mov    QWORD PTR [rbx],rax
    0x227f102: lea    rdi,[rbx+0x30]
    0x227f106: call   1e06f80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Leader>::~DefinitionReferenceCollection()@plt>
    0x227f10b: lea    rdi,[rbx+0x20]
    0x227f10f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f114: mov    rdi,rbx
    0x227f117: pop    rbx
    0x227f118: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227f0f0";
}
// XP2 pending 0x227f120
GameCore::Definition::RandomAgenda::~RandomAgenda() {
    /* XP2 assembly
    0x227f120: push   rbx
    0x227f121: mov    rbx,rdi
    0x227f124: call   1f920d0 <GameCore::Definition::RandomAgenda::~RandomAgenda()@plt>
    0x227f129: mov    rdi,rbx
    0x227f12c: pop    rbx
    0x227f12d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227f120";
}
// XP2 pending 0x2282650
int32 GameCore::Definition::RandomAgenda::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2282650: mov    eax,DWORD PTR [rdi+0x10]
    0x2282653: ret
    */
    throw "TODO: reconstruct 0x2282650";
}
// XP2 pending 0x2244390
void GameCore::Definition::RandomAgenda::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2244390: mov    DWORD PTR [rdi+0x10],esi
    0x2244393: ret
    */
    throw "TODO: reconstruct 0x2244390";
}
// XP2 pending 0x22f6170
void GameCore::Definition::RandomAgenda::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22f6170: mov    DWORD PTR [rdi+0x14],esi
    0x22f6173: ret
    */
    throw "TODO: reconstruct 0x22f6170";
}
// XP2 pending 0x22f66a0
uint32 GameCore::Definition::RandomAgenda::GetTypeHash() const {
    /* XP2 assembly
    0x22f66a0: mov    eax,DWORD PTR [rdi+0x18]
    0x22f66a3: ret
    */
    throw "TODO: reconstruct 0x22f66a0";
}
// XP2 pending 0x231d8b0
const char * GameCore::Definition::RandomAgenda::GetTypeName() const {
    /* XP2 assembly
    0x231d8b0: add    rdi,0x20
    0x231d8b4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231d8b0";
}
// XP2 pending 0x2207d80
void GameCore::Definition::RandomAgenda::SetAgendaType(const char * agendaType) {
    /* XP2 assembly
    0x2207d80: push   r14
    0x2207d82: push   rbx
    0x2207d83: push   rax
    0x2207d84: mov    rbx,rsi
    0x2207d87: mov    r14,rdi
    0x2207d8a: lea    rdi,[r14+0x20]
    0x2207d8e: test   rbx,rbx
    0x2207d91: je     2207da5
    0x2207d93: mov    rsi,rbx
    0x2207d96: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2207d9b: mov    rdi,rbx
    0x2207d9e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2207da3: jmp    2207dac
    0x2207da5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2207daa: xor    eax,eax
    0x2207dac: mov    DWORD PTR [r14+0x18],eax
    0x2207db0: add    rsp,0x8
    0x2207db4: pop    rbx
    0x2207db5: pop    r14
    0x2207db7: ret
    */
    throw "TODO: reconstruct 0x2207d80";
}
// XP2 pending 0x22443a0
void GameCore::Definition::RandomAgenda::SetGameLimit(int32 gameLimit) {
    /* XP2 assembly
    0x22443a0: mov    DWORD PTR [rdi+0x1c],esi
    0x22443a3: ret
    */
    throw "TODO: reconstruct 0x22443a0";
}
// XP2 pending 0x229bee0
void GameCore::Definition::RandomAgenda::SetAgendaReference(const GameCore::Definition::Agenda * agendaReference) {
    /* XP2 assembly
    0x229bee0: mov    QWORD PTR [rdi+0x28],rsi
    0x229bee4: ret
    */
    throw "TODO: reconstruct 0x229bee0";
}
// XP2 pending 0x229c170
void GameCore::Definition::RandomAgenda::SetLeaderCollection(GameCore::Definition::LeaderReferenceCollection && leaderCollection) {
    /* XP2 assembly
    0x229c170: add    rdi,0x30
    0x229c174: jmp    1e086d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Leader>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Leader>&&)@plt>
    */
    throw "TODO: reconstruct 0x229c170";
}
// XP2 pending 0x231d880
void GameCore::Definition::RandomAgenda::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d880: push   r14
    0x231d882: push   rbx
    0x231d883: push   rax
    0x231d884: mov    r14,rsi
    0x231d887: mov    rbx,rdi
    0x231d88a: call   1e95ef0 <GameCore::Definition::RandomAgenda::GetTypeName() const@plt>
    0x231d88f: mov    rdi,rbx
    0x231d892: mov    rsi,r14
    0x231d895: mov    rdx,rax
    0x231d898: add    rsp,0x8
    0x231d89c: pop    rbx
    0x231d89d: pop    r14
    0x231d89f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231d880";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgendaAgendaReferencePropertyBuilder
// XP2 pending 0x229bea0
const char * GameCore::Definition::RandomAgendaAgendaReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229bea0: lea    rax,[rip+0xbb761f]        # 2e534c6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1d8a6>
    0x229bea7: ret
    */
    throw "TODO: reconstruct 0x229bea0";
}
// XP2 pending 0x229bed0
void GameCore::Definition::RandomAgendaAgendaReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomAgenda * randomAgenda, const GameCore::Definition::Agenda * agendaReference) {
    /* XP2 assembly
    0x229bed0: jmp    1f5e1b0 <GameCore::Definition::RandomAgenda::SetAgendaReference(GameCore::Definition::Agenda const*)@plt>
    */
    throw "TODO: reconstruct 0x229bed0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgendaCollectionBuilder
// XP2 pending 0x2207dc0
GameCore::Definition::RandomAgenda * GameCore::Definition::RandomAgendaCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2207dc0: push   r14
    0x2207dc2: push   rbx
    0x2207dc3: push   rax
    0x2207dc4: mov    r14,rdi
    0x2207dc7: mov    edi,0x48
    0x2207dcc: call   1e72570 <operator new(unsigned long)@plt>
    0x2207dd1: mov    rbx,rax
    0x2207dd4: xorps  xmm0,xmm0
    0x2207dd7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2207ddb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2207ddf: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2207de3: movaps XMMWORD PTR [rbx],xmm0
    0x2207de6: mov    QWORD PTR [rbx+0x40],0x0
    0x2207dee: mov    rdi,rbx
    0x2207df1: call   1f45440 <GameCore::Definition::RandomAgenda::RandomAgenda()@plt>
    0x2207df6: mov    rax,QWORD PTR [r14]
    0x2207df9: xor    esi,esi
    0x2207dfb: mov    rdi,r14
    0x2207dfe: call   QWORD PTR [rax+0xf8]
    0x2207e04: mov    rdi,rbx
    0x2207e07: mov    esi,eax
    0x2207e09: call   1e90c30 <GameCore::Definition::RandomAgenda::SetDatabaseRowId(int)@plt>
    0x2207e0e: mov    rax,QWORD PTR [r14]
    0x2207e11: mov    esi,0x1
    0x2207e16: mov    rdi,r14
    0x2207e19: call   QWORD PTR [rax+0xe8]
    0x2207e1f: mov    rdi,rbx
    0x2207e22: mov    rsi,rax
    0x2207e25: call   1fa6120 <GameCore::Definition::RandomAgenda::SetAgendaType(char const*)@plt>
    0x2207e2a: mov    rax,QWORD PTR [r14]
    0x2207e2d: mov    esi,0x2
    0x2207e32: mov    rdi,r14
    0x2207e35: call   QWORD PTR [rax+0xf8]
    0x2207e3b: mov    rdi,rbx
    0x2207e3e: mov    esi,eax
    0x2207e40: call   1e029e0 <GameCore::Definition::RandomAgenda::SetGameLimit(int)@plt>
    0x2207e45: mov    rax,rbx
    0x2207e48: add    rsp,0x8
    0x2207e4c: pop    rbx
    0x2207e4d: pop    r14
    0x2207e4f: ret
    0x2207e50: mov    r14,rax
    0x2207e53: mov    rdi,rbx
    0x2207e56: call   1e79f60 <operator delete(void*)@plt>
    0x2207e5b: mov    rdi,r14
    0x2207e5e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2207dc0";
}
// XP2 pending 0x2207e70
const char * GameCore::Definition::RandomAgendaCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2207e70: lea    rax,[rip+0xc37b35]        # 2e3f9ac <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9d8c>
    0x2207e77: ret
    */
    throw "TODO: reconstruct 0x2207e70";
}
// XP2 pending 0x2207e80
const char * GameCore::Definition::RandomAgendaCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2207e80: lea    rax,[rip+0xc37b48]        # 2e3f9cf <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9daf>
    0x2207e87: ret
    */
    throw "TODO: reconstruct 0x2207e80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgendaLeaderCollectionPropertyBuilder
// XP2 pending 0x229bef0
const char * GameCore::Definition::RandomAgendaLeaderCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229bef0: lea    rax,[rip+0xbb7663]        # 2e5355a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1d93a>
    0x229bef7: ret
    */
    throw "TODO: reconstruct 0x229bef0";
}
// XP2 pending 0x229bf30
void GameCore::Definition::RandomAgendaLeaderCollectionPropertyBuilder::AssignProperty(GameCore::Definition::RandomAgenda * randomAgenda, GameCore::Definition::LeaderReferenceCollection && leaderCollection) {
    /* XP2 assembly
    0x229bf30: jmp    1e4f8a0 <GameCore::Definition::RandomAgenda::SetLeaderCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Leader>&&)@plt>
    */
    throw "TODO: reconstruct 0x229bf30";
}
#endif // XP2 scaffold
