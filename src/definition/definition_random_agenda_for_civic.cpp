
#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgendaForCivic
// XP2 pending 0x22446c0
GameCore::Definition::RandomAgendaForCivic::RandomAgendaForCivic() {
    /* XP2 assembly
    0x22446c0: push   r15
    0x22446c2: push   r14
    0x22446c4: push   rbx
    0x22446c5: mov    rbx,rdi
    0x22446c8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22446cd: mov    rax,QWORD PTR [rip+0x18d69cc]        # 3b1b0a0 <vtable for GameCore::Definition::RandomAgendaForCivic+0xf44b8>
    0x22446d4: add    rax,0x10
    0x22446d8: mov    QWORD PTR [rbx],rax
    0x22446db: lea    r14,[rbx+0x20]
    0x22446df: mov    rdi,r14
    0x22446e2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22446e7: lea    rdi,[rbx+0x28]
    0x22446eb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22446f0: add    rbx,0x30
    0x22446f4: mov    rdi,rbx
    0x22446f7: pop    rbx
    0x22446f8: pop    r14
    0x22446fa: pop    r15
    0x22446fc: jmp    1f4a0d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>::DefinitionReferenceCollection()@plt>
    0x2244701: mov    r15,rax
    0x2244704: mov    rdi,r14
    0x2244707: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x224470c: jmp    2244711
    0x224470e: mov    r15,rax
    0x2244711: mov    rdi,rbx
    0x2244714: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2244719: mov    rdi,r15
    0x224471c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22446c0";
}
// XP2 pending 0x227f220
GameCore::Definition::RandomAgendaForCivic::~RandomAgendaForCivic() {
    /* XP2 assembly
    0x227f220: push   rbx
    0x227f221: mov    rbx,rdi
    0x227f224: mov    rax,QWORD PTR [rip+0x189be75]        # 3b1b0a0 <vtable for GameCore::Definition::RandomAgendaForCivic+0xf44b8>
    0x227f22b: add    rax,0x10
    0x227f22f: mov    QWORD PTR [rbx],rax
    0x227f232: lea    rdi,[rbx+0x30]
    0x227f236: call   1f11930 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>::~DefinitionReferenceCollection()@plt>
    0x227f23b: lea    rdi,[rbx+0x28]
    0x227f23f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f244: lea    rdi,[rbx+0x20]
    0x227f248: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f24d: mov    rdi,rbx
    0x227f250: pop    rbx
    0x227f251: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227f220";
}
// XP2 pending 0x227f260
GameCore::Definition::RandomAgendaForCivic::~RandomAgendaForCivic() {
    /* XP2 assembly
    0x227f260: push   rbx
    0x227f261: mov    rbx,rdi
    0x227f264: call   1f49200 <GameCore::Definition::RandomAgendaForCivic::~RandomAgendaForCivic()@plt>
    0x227f269: mov    rdi,rbx
    0x227f26c: pop    rbx
    0x227f26d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227f260";
}
// XP2 pending 0x229c240
int32 GameCore::Definition::RandomAgendaForCivic::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229c240: mov    eax,DWORD PTR [rdi+0x10]
    0x229c243: ret
    */
    throw "TODO: reconstruct 0x229c240";
}
// XP2 pending 0x2244730
void GameCore::Definition::RandomAgendaForCivic::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2244730: mov    DWORD PTR [rdi+0x10],esi
    0x2244733: ret
    */
    throw "TODO: reconstruct 0x2244730";
}
// XP2 pending 0x22f77d0
void GameCore::Definition::RandomAgendaForCivic::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22f77d0: mov    DWORD PTR [rdi+0x14],esi
    0x22f77d3: ret
    */
    throw "TODO: reconstruct 0x22f77d0";
}
// XP2 pending 0x22f7d00
uint32 GameCore::Definition::RandomAgendaForCivic::GetTypeHash() const {
    /* XP2 assembly
    0x22f7d00: mov    eax,DWORD PTR [rdi+0x18]
    0x22f7d03: ret
    */
    throw "TODO: reconstruct 0x22f7d00";
}
// XP2 pending 0x231d990
const char * GameCore::Definition::RandomAgendaForCivic::GetTypeName() const {
    /* XP2 assembly
    0x231d990: add    rdi,0x20
    0x231d994: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231d990";
}
// XP2 pending 0x22080b0
void GameCore::Definition::RandomAgendaForCivic::SetCivicType(const char * civicType) {
    /* XP2 assembly
    0x22080b0: push   r14
    0x22080b2: push   rbx
    0x22080b3: push   rax
    0x22080b4: mov    rbx,rsi
    0x22080b7: mov    r14,rdi
    0x22080ba: lea    rdi,[r14+0x20]
    0x22080be: test   rbx,rbx
    0x22080c1: je     22080d5
    0x22080c3: mov    rsi,rbx
    0x22080c6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22080cb: mov    rdi,rbx
    0x22080ce: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22080d3: jmp    22080dc
    0x22080d5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22080da: xor    eax,eax
    0x22080dc: mov    DWORD PTR [r14+0x18],eax
    0x22080e0: add    rsp,0x8
    0x22080e4: pop    rbx
    0x22080e5: pop    r14
    0x22080e7: ret
    */
    throw "TODO: reconstruct 0x22080b0";
}
// XP2 pending 0x2244740
void GameCore::Definition::RandomAgendaForCivic::SetNumAgendas(int32 numAgendas) {
    /* XP2 assembly
    0x2244740: mov    DWORD PTR [rdi+0x1c],esi
    0x2244743: ret
    */
    throw "TODO: reconstruct 0x2244740";
}
// XP2 pending 0x22080f0
void GameCore::Definition::RandomAgendaForCivic::SetVisibilityType(const char * visibilityType) {
    /* XP2 assembly
    0x22080f0: add    rdi,0x28
    0x22080f4: test   rsi,rsi
    0x22080f7: je     22080fe
    0x22080f9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22080fe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x22080f0";
}
// XP2 pending 0x229c510
void GameCore::Definition::RandomAgendaForCivic::SetAgendaTagCollection(GameCore::Definition::AgendaTagReferenceCollection && agendaTagCollection) {
    /* XP2 assembly
    0x229c510: add    rdi,0x30
    0x229c514: jmp    1f79970 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>&&)@plt>
    */
    throw "TODO: reconstruct 0x229c510";
}
// XP2 pending 0x229c5d0
void GameCore::Definition::RandomAgendaForCivic::SetCivicReference(const GameCore::Definition::Civic * civicReference) {
    /* XP2 assembly
    0x229c5d0: mov    QWORD PTR [rdi+0x48],rsi
    0x229c5d4: ret
    */
    throw "TODO: reconstruct 0x229c5d0";
}
// XP2 pending 0x229c660
void GameCore::Definition::RandomAgendaForCivic::SetVisibilityReference(const GameCore::Definition::Visibility * visibilityReference) {
    /* XP2 assembly
    0x229c660: mov    QWORD PTR [rdi+0x50],rsi
    0x229c664: ret
    */
    throw "TODO: reconstruct 0x229c660";
}
// XP2 pending 0x231d960
void GameCore::Definition::RandomAgendaForCivic::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d960: push   r14
    0x231d962: push   rbx
    0x231d963: push   rax
    0x231d964: mov    r14,rsi
    0x231d967: mov    rbx,rdi
    0x231d96a: call   1ec06f0 <GameCore::Definition::RandomAgendaForCivic::GetTypeName() const@plt>
    0x231d96f: mov    rdi,rbx
    0x231d972: mov    rsi,r14
    0x231d975: mov    rdx,rax
    0x231d978: add    rsp,0x8
    0x231d97c: pop    rbx
    0x231d97d: pop    r14
    0x231d97f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231d960";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgendaForCivicAgendaTagCollectionPropertyBuilder
// XP2 pending 0x229c210
const char * GameCore::Definition::RandomAgendaForCivicAgendaTagCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229c210: lea    rax,[rip+0xbb7418]        # 2e5362f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1da0f>
    0x229c217: ret
    */
    throw "TODO: reconstruct 0x229c210";
}
// XP2 pending 0x229c2d0
void GameCore::Definition::RandomAgendaForCivicAgendaTagCollectionPropertyBuilder::AssignProperty(GameCore::Definition::RandomAgendaForCivic * randomAgendaForCivic, GameCore::Definition::AgendaTagReferenceCollection && agendaTagCollection) {
    /* XP2 assembly
    0x229c2d0: jmp    1fb4af0 <GameCore::Definition::RandomAgendaForCivic::SetAgendaTagCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>&&)@plt>
    */
    throw "TODO: reconstruct 0x229c2d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgendaForCivicCivicReferencePropertyBuilder
// XP2 pending 0x229c5b0
const char * GameCore::Definition::RandomAgendaForCivicCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229c5b0: lea    rax,[rip+0xbb718e]        # 2e53745 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1db25>
    0x229c5b7: ret
    */
    throw "TODO: reconstruct 0x229c5b0";
}
// XP2 pending 0x229c5c0
void GameCore::Definition::RandomAgendaForCivicCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomAgendaForCivic * randomAgendaForCivic, const GameCore::Definition::Civic * civicReference) {
    /* XP2 assembly
    0x229c5c0: jmp    1ed5600 <GameCore::Definition::RandomAgendaForCivic::SetCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    throw "TODO: reconstruct 0x229c5c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgendaForCivicCollectionBuilder
// XP2 pending 0x2208110
GameCore::Definition::RandomAgendaForCivic * GameCore::Definition::RandomAgendaForCivicCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2208110: push   r14
    0x2208112: push   rbx
    0x2208113: push   rax
    0x2208114: mov    r14,rdi
    0x2208117: mov    edi,0x58
    0x220811c: call   1e72570 <operator new(unsigned long)@plt>
    0x2208121: mov    rbx,rax
    0x2208124: xorps  xmm0,xmm0
    0x2208127: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x220812b: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x220812f: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2208133: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2208137: movaps XMMWORD PTR [rbx],xmm0
    0x220813a: mov    QWORD PTR [rbx+0x50],0x0
    0x2208142: mov    rdi,rbx
    0x2208145: call   1f38510 <GameCore::Definition::RandomAgendaForCivic::RandomAgendaForCivic()@plt>
    0x220814a: mov    rax,QWORD PTR [r14]
    0x220814d: xor    esi,esi
    0x220814f: mov    rdi,r14
    0x2208152: call   QWORD PTR [rax+0xf8]
    0x2208158: mov    rdi,rbx
    0x220815b: mov    esi,eax
    0x220815d: call   1e58cb0 <GameCore::Definition::RandomAgendaForCivic::SetDatabaseRowId(int)@plt>
    0x2208162: mov    rax,QWORD PTR [r14]
    0x2208165: mov    esi,0x1
    0x220816a: mov    rdi,r14
    0x220816d: call   QWORD PTR [rax+0xe8]
    0x2208173: mov    rdi,rbx
    0x2208176: mov    rsi,rax
    0x2208179: call   1ea6b00 <GameCore::Definition::RandomAgendaForCivic::SetCivicType(char const*)@plt>
    0x220817e: mov    rax,QWORD PTR [r14]
    0x2208181: mov    esi,0x2
    0x2208186: mov    rdi,r14
    0x2208189: call   QWORD PTR [rax+0xf8]
    0x220818f: mov    rdi,rbx
    0x2208192: mov    esi,eax
    0x2208194: call   1e8a230 <GameCore::Definition::RandomAgendaForCivic::SetNumAgendas(int)@plt>
    0x2208199: mov    rax,QWORD PTR [r14]
    0x220819c: mov    esi,0x3
    0x22081a1: mov    rdi,r14
    0x22081a4: call   QWORD PTR [rax+0xe8]
    0x22081aa: mov    rdi,rbx
    0x22081ad: mov    rsi,rax
    0x22081b0: call   1e30450 <GameCore::Definition::RandomAgendaForCivic::SetVisibilityType(char const*)@plt>
    0x22081b5: mov    rax,rbx
    0x22081b8: add    rsp,0x8
    0x22081bc: pop    rbx
    0x22081bd: pop    r14
    0x22081bf: ret
    0x22081c0: mov    r14,rax
    0x22081c3: mov    rdi,rbx
    0x22081c6: call   1e79f60 <operator delete(void*)@plt>
    0x22081cb: mov    rdi,r14
    0x22081ce: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2208110";
}
// XP2 pending 0x22081e0
const char * GameCore::Definition::RandomAgendaForCivicCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22081e0: lea    rax,[rip+0xc37918]        # 2e3faff <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9edf>
    0x22081e7: ret
    */
    throw "TODO: reconstruct 0x22081e0";
}
// XP2 pending 0x22081f0
const char * GameCore::Definition::RandomAgendaForCivicCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22081f0: lea    rax,[rip+0xc37933]        # 2e3fb2a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9f0a>
    0x22081f7: ret
    */
    throw "TODO: reconstruct 0x22081f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgendaForCivicVisibilityReferencePropertyBuilder
// XP2 pending 0x229c5e0
const char * GameCore::Definition::RandomAgendaForCivicVisibilityReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229c5e0: lea    rax,[rip+0xbb71f7]        # 2e537de <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1dbbe>
    0x229c5e7: ret
    */
    throw "TODO: reconstruct 0x229c5e0";
}
// XP2 pending 0x229c640
void GameCore::Definition::RandomAgendaForCivicVisibilityReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomAgendaForCivic * randomAgendaForCivic, const GameCore::Definition::Visibility * visibilityReference) {
    /* XP2 assembly
    0x229c640: jmp    1e999a0 <GameCore::Definition::RandomAgendaForCivic::SetVisibilityReference(GameCore::Definition::Visibility const*)@plt>
    */
    throw "TODO: reconstruct 0x229c640";
}
#endif // XP2 scaffold
