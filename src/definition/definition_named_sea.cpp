
#if 0 // XP2 scaffold
// GameCore::Definition::NamedSea
// XP2 pending 0x2240970
GameCore::Definition::NamedSea::NamedSea() {
    /* XP2 assembly
    0x2240970: push   r15
    0x2240972: push   r14
    0x2240974: push   rbx
    0x2240975: mov    rbx,rdi
    0x2240978: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x224097d: mov    rax,QWORD PTR [rip+0x18cd7ac]        # 3b0e130 <vtable for GameCore::Definition::NamedSea+0xe7c88>
    0x2240984: add    rax,0x10
    0x2240988: mov    QWORD PTR [rbx],rax
    0x224098b: lea    r14,[rbx+0x20]
    0x224098f: mov    rdi,r14
    0x2240992: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240997: lea    rdi,[rbx+0x28]
    0x224099b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22409a0: add    rbx,0x30
    0x22409a4: mov    rdi,rbx
    0x22409a7: pop    rbx
    0x22409a8: pop    r14
    0x22409aa: pop    r15
    0x22409ac: jmp    1e71a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::DefinitionReferenceCollection()@plt>
    0x22409b1: mov    r15,rax
    0x22409b4: mov    rdi,r14
    0x22409b7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22409bc: jmp    22409c1
    0x22409be: mov    r15,rax
    0x22409c1: mov    rdi,rbx
    0x22409c4: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22409c9: mov    rdi,r15
    0x22409cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2240970";
}
// XP2 pending 0x227e590
GameCore::Definition::NamedSea::~NamedSea() {
    /* XP2 assembly
    0x227e590: push   rbx
    0x227e591: mov    rbx,rdi
    0x227e594: mov    rax,QWORD PTR [rip+0x188fb95]        # 3b0e130 <vtable for GameCore::Definition::NamedSea+0xe7c88>
    0x227e59b: add    rax,0x10
    0x227e59f: mov    QWORD PTR [rbx],rax
    0x227e5a2: lea    rdi,[rbx+0x30]
    0x227e5a6: call   1eb4a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::~DefinitionReferenceCollection()@plt>
    0x227e5ab: lea    rdi,[rbx+0x28]
    0x227e5af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e5b4: lea    rdi,[rbx+0x20]
    0x227e5b8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e5bd: mov    rdi,rbx
    0x227e5c0: pop    rbx
    0x227e5c1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227e590";
}
// XP2 pending 0x227e5d0
GameCore::Definition::NamedSea::~NamedSea() {
    /* XP2 assembly
    0x227e5d0: push   rbx
    0x227e5d1: mov    rbx,rdi
    0x227e5d4: call   1e0a6c0 <GameCore::Definition::NamedSea::~NamedSea()@plt>
    0x227e5d9: mov    rdi,rbx
    0x227e5dc: pop    rbx
    0x227e5dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227e5d0";
}
// XP2 pending 0x229a470
int32 GameCore::Definition::NamedSea::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229a470: mov    eax,DWORD PTR [rdi+0x10]
    0x229a473: ret
    */
    throw "TODO: reconstruct 0x229a470";
}
// XP2 pending 0x22409e0
void GameCore::Definition::NamedSea::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22409e0: mov    DWORD PTR [rdi+0x10],esi
    0x22409e3: ret
    */
    throw "TODO: reconstruct 0x22409e0";
}
// XP2 pending 0x22ec640
void GameCore::Definition::NamedSea::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22ec640: mov    DWORD PTR [rdi+0x14],esi
    0x22ec643: ret
    */
    throw "TODO: reconstruct 0x22ec640";
}
// XP2 pending 0x231d2b0
const char * GameCore::Definition::NamedSea::GetTypeName() const {
    /* XP2 assembly
    0x231d2b0: add    rdi,0x28
    0x231d2b4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231d2b0";
}
// XP2 pending 0x22042d0
void GameCore::Definition::NamedSea::SetName(const char * name) {
    /* XP2 assembly
    0x22042d0: add    rdi,0x20
    0x22042d4: test   rsi,rsi
    0x22042d7: je     22042de
    0x22042d9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22042de: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x22042d0";
}
// XP2 pending 0x22042f0
void GameCore::Definition::NamedSea::SetNamedSeaType(const char * namedSeaType) {
    /* XP2 assembly
    0x22042f0: push   r14
    0x22042f2: push   rbx
    0x22042f3: push   rax
    0x22042f4: mov    rbx,rsi
    0x22042f7: mov    r14,rdi
    0x22042fa: lea    rdi,[r14+0x28]
    0x22042fe: test   rbx,rbx
    0x2204301: je     2204315
    0x2204303: mov    rsi,rbx
    0x2204306: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220430b: mov    rdi,rbx
    0x220430e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2204313: jmp    220431c
    0x2204315: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220431a: xor    eax,eax
    0x220431c: mov    DWORD PTR [r14+0x18],eax
    0x2204320: add    rsp,0x8
    0x2204324: pop    rbx
    0x2204325: pop    r14
    0x2204327: ret
    */
    throw "TODO: reconstruct 0x22042f0";
}
// XP2 pending 0x229a490
void GameCore::Definition::NamedSea::SetSeaCivilizations(GameCore::Definition::CivilizationReferenceCollection && seaCivilizations) {
    /* XP2 assembly
    0x229a490: add    rdi,0x30
    0x229a494: jmp    1ee3520 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&&)@plt>
    */
    throw "TODO: reconstruct 0x229a490";
}
// XP2 pending 0x231d280
void GameCore::Definition::NamedSea::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d280: push   r14
    0x231d282: push   rbx
    0x231d283: push   rax
    0x231d284: mov    r14,rsi
    0x231d287: mov    rbx,rdi
    0x231d28a: call   1faff70 <GameCore::Definition::NamedSea::GetTypeName() const@plt>
    0x231d28f: mov    rdi,rbx
    0x231d292: mov    rsi,r14
    0x231d295: mov    rdx,rax
    0x231d298: add    rsp,0x8
    0x231d29c: pop    rbx
    0x231d29d: pop    r14
    0x231d29f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231d280";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedSeaCollectionBuilder
// XP2 pending 0x2204330
GameCore::Definition::NamedSea * GameCore::Definition::NamedSeaCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2204330: push   r14
    0x2204332: push   rbx
    0x2204333: push   rax
    0x2204334: mov    r14,rdi
    0x2204337: mov    edi,0x48
    0x220433c: call   1e72570 <operator new(unsigned long)@plt>
    0x2204341: mov    rbx,rax
    0x2204344: xorps  xmm0,xmm0
    0x2204347: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x220434b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220434f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2204353: movaps XMMWORD PTR [rbx],xmm0
    0x2204356: mov    QWORD PTR [rbx+0x40],0x0
    0x220435e: mov    rdi,rbx
    0x2204361: call   1f35040 <GameCore::Definition::NamedSea::NamedSea()@plt>
    0x2204366: mov    rax,QWORD PTR [r14]
    0x2204369: xor    esi,esi
    0x220436b: mov    rdi,r14
    0x220436e: call   QWORD PTR [rax+0xf8]
    0x2204374: mov    rdi,rbx
    0x2204377: mov    esi,eax
    0x2204379: call   1f1b7c0 <GameCore::Definition::NamedSea::SetDatabaseRowId(int)@plt>
    0x220437e: mov    rax,QWORD PTR [r14]
    0x2204381: mov    esi,0x1
    0x2204386: mov    rdi,r14
    0x2204389: call   QWORD PTR [rax+0xe8]
    0x220438f: mov    rdi,rbx
    0x2204392: mov    rsi,rax
    0x2204395: call   1e5cd70 <GameCore::Definition::NamedSea::SetName(char const*)@plt>
    0x220439a: mov    rax,QWORD PTR [r14]
    0x220439d: mov    esi,0x2
    0x22043a2: mov    rdi,r14
    0x22043a5: call   QWORD PTR [rax+0xe8]
    0x22043ab: mov    rdi,rbx
    0x22043ae: mov    rsi,rax
    0x22043b1: call   1efef20 <GameCore::Definition::NamedSea::SetNamedSeaType(char const*)@plt>
    0x22043b6: mov    rax,rbx
    0x22043b9: add    rsp,0x8
    0x22043bd: pop    rbx
    0x22043be: pop    r14
    0x22043c0: ret
    0x22043c1: mov    r14,rax
    0x22043c4: mov    rdi,rbx
    0x22043c7: call   1e79f60 <operator delete(void*)@plt>
    0x22043cc: mov    rdi,r14
    0x22043cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2204330";
}
// XP2 pending 0x22043e0
const char * GameCore::Definition::NamedSeaCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22043e0: lea    rax,[rip+0xc3a599]        # 2e3e980 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8d60>
    0x22043e7: ret
    */
    throw "TODO: reconstruct 0x22043e0";
}
// XP2 pending 0x22043f0
const char * GameCore::Definition::NamedSeaCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22043f0: lea    rax,[rip+0xc3a5a8]        # 2e3e99f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8d7f>
    0x22043f7: ret
    */
    throw "TODO: reconstruct 0x22043f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedSeaSeaCivilizationsPropertyBuilder
// XP2 pending 0x229a440
const char * GameCore::Definition::NamedSeaSeaCivilizationsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229a440: lea    rax,[rip+0xbb7927]        # 2e51d6e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1c14e>
    0x229a447: ret
    */
    throw "TODO: reconstruct 0x229a440";
}
// XP2 pending 0x229a480
void GameCore::Definition::NamedSeaSeaCivilizationsPropertyBuilder::AssignProperty(GameCore::Definition::NamedSea * namedSea, GameCore::Definition::CivilizationReferenceCollection && seaCivilizations) {
    /* XP2 assembly
    0x229a480: jmp    1f59970 <GameCore::Definition::NamedSea::SetSeaCivilizations(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&&)@plt>
    */
    throw "TODO: reconstruct 0x229a480";
}
#endif // XP2 scaffold
