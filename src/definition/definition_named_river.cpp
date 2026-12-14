
#if 0 // XP2 scaffold
// GameCore::Definition::NamedRiver
// XP2 pending 0x2240650
GameCore::Definition::NamedRiver::NamedRiver() {
    /* XP2 assembly
    0x2240650: push   r15
    0x2240652: push   r14
    0x2240654: push   rbx
    0x2240655: mov    rbx,rdi
    0x2240658: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x224065d: mov    rax,QWORD PTR [rip+0x18dfdac]        # 3b20410 <vtable for GameCore::Definition::NamedRiver+0xf9fe8>
    0x2240664: add    rax,0x10
    0x2240668: mov    QWORD PTR [rbx],rax
    0x224066b: lea    r14,[rbx+0x20]
    0x224066f: mov    rdi,r14
    0x2240672: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240677: lea    rdi,[rbx+0x28]
    0x224067b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240680: add    rbx,0x30
    0x2240684: mov    rdi,rbx
    0x2240687: pop    rbx
    0x2240688: pop    r14
    0x224068a: pop    r15
    0x224068c: jmp    1e71a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::DefinitionReferenceCollection()@plt>
    0x2240691: mov    r15,rax
    0x2240694: mov    rdi,r14
    0x2240697: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x224069c: jmp    22406a1
    0x224069e: mov    r15,rax
    0x22406a1: mov    rdi,rbx
    0x22406a4: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22406a9: mov    rdi,r15
    0x22406ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2240650";
}
// XP2 pending 0x227e4e0
GameCore::Definition::NamedRiver::~NamedRiver() {
    /* XP2 assembly
    0x227e4e0: push   rbx
    0x227e4e1: mov    rbx,rdi
    0x227e4e4: mov    rax,QWORD PTR [rip+0x18a1f25]        # 3b20410 <vtable for GameCore::Definition::NamedRiver+0xf9fe8>
    0x227e4eb: add    rax,0x10
    0x227e4ef: mov    QWORD PTR [rbx],rax
    0x227e4f2: lea    rdi,[rbx+0x30]
    0x227e4f6: call   1eb4a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::~DefinitionReferenceCollection()@plt>
    0x227e4fb: lea    rdi,[rbx+0x28]
    0x227e4ff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e504: lea    rdi,[rbx+0x20]
    0x227e508: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e50d: mov    rdi,rbx
    0x227e510: pop    rbx
    0x227e511: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227e4e0";
}
// XP2 pending 0x227e520
GameCore::Definition::NamedRiver::~NamedRiver() {
    /* XP2 assembly
    0x227e520: push   rbx
    0x227e521: mov    rbx,rdi
    0x227e524: call   1fb2a60 <GameCore::Definition::NamedRiver::~NamedRiver()@plt>
    0x227e529: mov    rdi,rbx
    0x227e52c: pop    rbx
    0x227e52d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227e520";
}
// XP2 pending 0x229a360
int32 GameCore::Definition::NamedRiver::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229a360: mov    eax,DWORD PTR [rdi+0x10]
    0x229a363: ret
    */
    throw "TODO: reconstruct 0x229a360";
}
// XP2 pending 0x22406c0
void GameCore::Definition::NamedRiver::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22406c0: mov    DWORD PTR [rdi+0x10],esi
    0x22406c3: ret
    */
    throw "TODO: reconstruct 0x22406c0";
}
// XP2 pending 0x22ebb10
void GameCore::Definition::NamedRiver::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22ebb10: mov    DWORD PTR [rdi+0x14],esi
    0x22ebb13: ret
    */
    throw "TODO: reconstruct 0x22ebb10";
}
// XP2 pending 0x231d260
const char * GameCore::Definition::NamedRiver::GetTypeName() const {
    /* XP2 assembly
    0x231d260: add    rdi,0x28
    0x231d264: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231d260";
}
// XP2 pending 0x2204080
void GameCore::Definition::NamedRiver::SetName(const char * name) {
    /* XP2 assembly
    0x2204080: add    rdi,0x20
    0x2204084: test   rsi,rsi
    0x2204087: je     220408e
    0x2204089: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220408e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2204080";
}
// XP2 pending 0x22040a0
void GameCore::Definition::NamedRiver::SetNamedRiverType(const char * namedRiverType) {
    /* XP2 assembly
    0x22040a0: push   r14
    0x22040a2: push   rbx
    0x22040a3: push   rax
    0x22040a4: mov    rbx,rsi
    0x22040a7: mov    r14,rdi
    0x22040aa: lea    rdi,[r14+0x28]
    0x22040ae: test   rbx,rbx
    0x22040b1: je     22040c5
    0x22040b3: mov    rsi,rbx
    0x22040b6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22040bb: mov    rdi,rbx
    0x22040be: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22040c3: jmp    22040cc
    0x22040c5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22040ca: xor    eax,eax
    0x22040cc: mov    DWORD PTR [r14+0x18],eax
    0x22040d0: add    rsp,0x8
    0x22040d4: pop    rbx
    0x22040d5: pop    r14
    0x22040d7: ret
    */
    throw "TODO: reconstruct 0x22040a0";
}
// XP2 pending 0x229a380
void GameCore::Definition::NamedRiver::SetRiverCivilizations(GameCore::Definition::CivilizationReferenceCollection && riverCivilizations) {
    /* XP2 assembly
    0x229a380: add    rdi,0x30
    0x229a384: jmp    1ee3520 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&&)@plt>
    */
    throw "TODO: reconstruct 0x229a380";
}
// XP2 pending 0x231d230
void GameCore::Definition::NamedRiver::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d230: push   r14
    0x231d232: push   rbx
    0x231d233: push   rax
    0x231d234: mov    r14,rsi
    0x231d237: mov    rbx,rdi
    0x231d23a: call   1f6d8c0 <GameCore::Definition::NamedRiver::GetTypeName() const@plt>
    0x231d23f: mov    rdi,rbx
    0x231d242: mov    rsi,r14
    0x231d245: mov    rdx,rax
    0x231d248: add    rsp,0x8
    0x231d24c: pop    rbx
    0x231d24d: pop    r14
    0x231d24f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231d230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedRiverCollectionBuilder
// XP2 pending 0x22040e0
GameCore::Definition::NamedRiver * GameCore::Definition::NamedRiverCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22040e0: push   r14
    0x22040e2: push   rbx
    0x22040e3: push   rax
    0x22040e4: mov    r14,rdi
    0x22040e7: mov    edi,0x48
    0x22040ec: call   1e72570 <operator new(unsigned long)@plt>
    0x22040f1: mov    rbx,rax
    0x22040f4: xorps  xmm0,xmm0
    0x22040f7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x22040fb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22040ff: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2204103: movaps XMMWORD PTR [rbx],xmm0
    0x2204106: mov    QWORD PTR [rbx+0x40],0x0
    0x220410e: mov    rdi,rbx
    0x2204111: call   1e11400 <GameCore::Definition::NamedRiver::NamedRiver()@plt>
    0x2204116: mov    rax,QWORD PTR [r14]
    0x2204119: xor    esi,esi
    0x220411b: mov    rdi,r14
    0x220411e: call   QWORD PTR [rax+0xf8]
    0x2204124: mov    rdi,rbx
    0x2204127: mov    esi,eax
    0x2204129: call   1f793d0 <GameCore::Definition::NamedRiver::SetDatabaseRowId(int)@plt>
    0x220412e: mov    rax,QWORD PTR [r14]
    0x2204131: mov    esi,0x1
    0x2204136: mov    rdi,r14
    0x2204139: call   QWORD PTR [rax+0xe8]
    0x220413f: mov    rdi,rbx
    0x2204142: mov    rsi,rax
    0x2204145: call   1e7d1f0 <GameCore::Definition::NamedRiver::SetName(char const*)@plt>
    0x220414a: mov    rax,QWORD PTR [r14]
    0x220414d: mov    esi,0x2
    0x2204152: mov    rdi,r14
    0x2204155: call   QWORD PTR [rax+0xe8]
    0x220415b: mov    rdi,rbx
    0x220415e: mov    rsi,rax
    0x2204161: call   1e21520 <GameCore::Definition::NamedRiver::SetNamedRiverType(char const*)@plt>
    0x2204166: mov    rax,rbx
    0x2204169: add    rsp,0x8
    0x220416d: pop    rbx
    0x220416e: pop    r14
    0x2204170: ret
    0x2204171: mov    r14,rax
    0x2204174: mov    rdi,rbx
    0x2204177: call   1e79f60 <operator delete(void*)@plt>
    0x220417c: mov    rdi,r14
    0x220417f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22040e0";
}
// XP2 pending 0x2204190
const char * GameCore::Definition::NamedRiverCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2204190: lea    rax,[rip+0xc3a6fd]        # 2e3e894 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8c74>
    0x2204197: ret
    */
    throw "TODO: reconstruct 0x2204190";
}
// XP2 pending 0x22041a0
const char * GameCore::Definition::NamedRiverCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22041a0: lea    rax,[rip+0xc3a70e]        # 2e3e8b5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8c95>
    0x22041a7: ret
    */
    throw "TODO: reconstruct 0x22041a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedRiverRiverCivilizationsPropertyBuilder
// XP2 pending 0x229a330
const char * GameCore::Definition::NamedRiverRiverCivilizationsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229a330: lea    rax,[rip+0xbb789f]        # 2e51bd6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1bfb6>
    0x229a337: ret
    */
    throw "TODO: reconstruct 0x229a330";
}
// XP2 pending 0x229a370
void GameCore::Definition::NamedRiverRiverCivilizationsPropertyBuilder::AssignProperty(GameCore::Definition::NamedRiver * namedRiver, GameCore::Definition::CivilizationReferenceCollection && riverCivilizations) {
    /* XP2 assembly
    0x229a370: jmp    1eb5a30 <GameCore::Definition::NamedRiver::SetRiverCivilizations(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&&)@plt>
    */
    throw "TODO: reconstruct 0x229a370";
}
#endif // XP2 scaffold
