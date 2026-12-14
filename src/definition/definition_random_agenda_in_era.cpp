
#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgendaInEra
// XP2 pending 0x2244a80
GameCore::Definition::RandomAgendaInEra::RandomAgendaInEra() {
    /* XP2 assembly
    0x2244a80: push   r15
    0x2244a82: push   r14
    0x2244a84: push   rbx
    0x2244a85: mov    rbx,rdi
    0x2244a88: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2244a8d: mov    rax,QWORD PTR [rip+0x18cc91c]        # 3b113b0 <vtable for GameCore::Definition::RandomAgendaInEra+0xea788>
    0x2244a94: add    rax,0x10
    0x2244a98: mov    QWORD PTR [rbx],rax
    0x2244a9b: lea    r14,[rbx+0x20]
    0x2244a9f: mov    rdi,r14
    0x2244aa2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2244aa7: lea    rdi,[rbx+0x28]
    0x2244aab: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2244ab0: add    rbx,0x30
    0x2244ab4: mov    rdi,rbx
    0x2244ab7: pop    rbx
    0x2244ab8: pop    r14
    0x2244aba: pop    r15
    0x2244abc: jmp    1f4a0d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>::DefinitionReferenceCollection()@plt>
    0x2244ac1: mov    r15,rax
    0x2244ac4: mov    rdi,r14
    0x2244ac7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2244acc: jmp    2244ad1
    0x2244ace: mov    r15,rax
    0x2244ad1: mov    rdi,rbx
    0x2244ad4: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2244ad9: mov    rdi,r15
    0x2244adc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2244a80";
}
// XP2 pending 0x227f2b0
GameCore::Definition::RandomAgendaInEra::~RandomAgendaInEra() {
    /* XP2 assembly
    0x227f2b0: push   rbx
    0x227f2b1: mov    rbx,rdi
    0x227f2b4: mov    rax,QWORD PTR [rip+0x18920f5]        # 3b113b0 <vtable for GameCore::Definition::RandomAgendaInEra+0xea788>
    0x227f2bb: add    rax,0x10
    0x227f2bf: mov    QWORD PTR [rbx],rax
    0x227f2c2: lea    rdi,[rbx+0x30]
    0x227f2c6: call   1f11930 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>::~DefinitionReferenceCollection()@plt>
    0x227f2cb: lea    rdi,[rbx+0x28]
    0x227f2cf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f2d4: lea    rdi,[rbx+0x20]
    0x227f2d8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f2dd: mov    rdi,rbx
    0x227f2e0: pop    rbx
    0x227f2e1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227f2b0";
}
// XP2 pending 0x227f2f0
GameCore::Definition::RandomAgendaInEra::~RandomAgendaInEra() {
    /* XP2 assembly
    0x227f2f0: push   rbx
    0x227f2f1: mov    rbx,rdi
    0x227f2f4: call   1e0b380 <GameCore::Definition::RandomAgendaInEra::~RandomAgendaInEra()@plt>
    0x227f2f9: mov    rdi,rbx
    0x227f2fc: pop    rbx
    0x227f2fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227f2f0";
}
// XP2 pending 0x229c6a0
int32 GameCore::Definition::RandomAgendaInEra::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229c6a0: mov    eax,DWORD PTR [rdi+0x10]
    0x229c6a3: ret
    */
    throw "TODO: reconstruct 0x229c6a0";
}
// XP2 pending 0x2244af0
void GameCore::Definition::RandomAgendaInEra::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2244af0: mov    DWORD PTR [rdi+0x10],esi
    0x2244af3: ret
    */
    throw "TODO: reconstruct 0x2244af0";
}
// XP2 pending 0x22f8000
void GameCore::Definition::RandomAgendaInEra::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22f8000: mov    DWORD PTR [rdi+0x14],esi
    0x22f8003: ret
    */
    throw "TODO: reconstruct 0x22f8000";
}
// XP2 pending 0x22f8530
uint32 GameCore::Definition::RandomAgendaInEra::GetTypeHash() const {
    /* XP2 assembly
    0x22f8530: mov    eax,DWORD PTR [rdi+0x18]
    0x22f8533: ret
    */
    throw "TODO: reconstruct 0x22f8530";
}
// XP2 pending 0x231d9d0
const char * GameCore::Definition::RandomAgendaInEra::GetTypeName() const {
    /* XP2 assembly
    0x231d9d0: add    rdi,0x20
    0x231d9d4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231d9d0";
}
// XP2 pending 0x2208230
void GameCore::Definition::RandomAgendaInEra::SetEraType(const char * eraType) {
    /* XP2 assembly
    0x2208230: push   r14
    0x2208232: push   rbx
    0x2208233: push   rax
    0x2208234: mov    rbx,rsi
    0x2208237: mov    r14,rdi
    0x220823a: lea    rdi,[r14+0x20]
    0x220823e: test   rbx,rbx
    0x2208241: je     2208255
    0x2208243: mov    rsi,rbx
    0x2208246: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220824b: mov    rdi,rbx
    0x220824e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2208253: jmp    220825c
    0x2208255: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220825a: xor    eax,eax
    0x220825c: mov    DWORD PTR [r14+0x18],eax
    0x2208260: add    rsp,0x8
    0x2208264: pop    rbx
    0x2208265: pop    r14
    0x2208267: ret
    */
    throw "TODO: reconstruct 0x2208230";
}
// XP2 pending 0x2244b00
void GameCore::Definition::RandomAgendaInEra::SetNumAgendas(int32 numAgendas) {
    /* XP2 assembly
    0x2244b00: mov    DWORD PTR [rdi+0x1c],esi
    0x2244b03: ret
    */
    throw "TODO: reconstruct 0x2244b00";
}
// XP2 pending 0x2208270
void GameCore::Definition::RandomAgendaInEra::SetVisibilityType(const char * visibilityType) {
    /* XP2 assembly
    0x2208270: add    rdi,0x28
    0x2208274: test   rsi,rsi
    0x2208277: je     220827e
    0x2208279: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220827e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2208270";
}
// XP2 pending 0x229c6c0
void GameCore::Definition::RandomAgendaInEra::SetAgendaTagCollection(GameCore::Definition::AgendaTagReferenceCollection && agendaTagCollection) {
    /* XP2 assembly
    0x229c6c0: add    rdi,0x30
    0x229c6c4: jmp    1f79970 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>&&)@plt>
    */
    throw "TODO: reconstruct 0x229c6c0";
}
// XP2 pending 0x229c6f0
void GameCore::Definition::RandomAgendaInEra::SetEraReference(const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x229c6f0: mov    QWORD PTR [rdi+0x48],rsi
    0x229c6f4: ret
    */
    throw "TODO: reconstruct 0x229c6f0";
}
// XP2 pending 0x229c720
void GameCore::Definition::RandomAgendaInEra::SetVisibilityReference(const GameCore::Definition::Visibility * visibilityReference) {
    /* XP2 assembly
    0x229c720: mov    QWORD PTR [rdi+0x50],rsi
    0x229c724: ret
    */
    throw "TODO: reconstruct 0x229c720";
}
// XP2 pending 0x231d9a0
void GameCore::Definition::RandomAgendaInEra::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d9a0: push   r14
    0x231d9a2: push   rbx
    0x231d9a3: push   rax
    0x231d9a4: mov    r14,rsi
    0x231d9a7: mov    rbx,rdi
    0x231d9aa: call   1f64e30 <GameCore::Definition::RandomAgendaInEra::GetTypeName() const@plt>
    0x231d9af: mov    rdi,rbx
    0x231d9b2: mov    rsi,r14
    0x231d9b5: mov    rdx,rax
    0x231d9b8: add    rsp,0x8
    0x231d9bc: pop    rbx
    0x231d9bd: pop    r14
    0x231d9bf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231d9a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgendaInEraAgendaTagCollectionPropertyBuilder
// XP2 pending 0x229c670
const char * GameCore::Definition::RandomAgendaInEraAgendaTagCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229c670: lea    rax,[rip+0xbb7210]        # 2e53887 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1dc67>
    0x229c677: ret
    */
    throw "TODO: reconstruct 0x229c670";
}
// XP2 pending 0x229c6b0
void GameCore::Definition::RandomAgendaInEraAgendaTagCollectionPropertyBuilder::AssignProperty(GameCore::Definition::RandomAgendaInEra * randomAgendaInEra, GameCore::Definition::AgendaTagReferenceCollection && agendaTagCollection) {
    /* XP2 assembly
    0x229c6b0: jmp    1f06910 <GameCore::Definition::RandomAgendaInEra::SetAgendaTagCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>&&)@plt>
    */
    throw "TODO: reconstruct 0x229c6b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgendaInEraCollectionBuilder
// XP2 pending 0x2208290
GameCore::Definition::RandomAgendaInEra * GameCore::Definition::RandomAgendaInEraCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2208290: push   r14
    0x2208292: push   rbx
    0x2208293: push   rax
    0x2208294: mov    r14,rdi
    0x2208297: mov    edi,0x58
    0x220829c: call   1e72570 <operator new(unsigned long)@plt>
    0x22082a1: mov    rbx,rax
    0x22082a4: xorps  xmm0,xmm0
    0x22082a7: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x22082ab: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x22082af: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22082b3: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22082b7: movaps XMMWORD PTR [rbx],xmm0
    0x22082ba: mov    QWORD PTR [rbx+0x50],0x0
    0x22082c2: mov    rdi,rbx
    0x22082c5: call   1f5c180 <GameCore::Definition::RandomAgendaInEra::RandomAgendaInEra()@plt>
    0x22082ca: mov    rax,QWORD PTR [r14]
    0x22082cd: xor    esi,esi
    0x22082cf: mov    rdi,r14
    0x22082d2: call   QWORD PTR [rax+0xf8]
    0x22082d8: mov    rdi,rbx
    0x22082db: mov    esi,eax
    0x22082dd: call   1e4cd70 <GameCore::Definition::RandomAgendaInEra::SetDatabaseRowId(int)@plt>
    0x22082e2: mov    rax,QWORD PTR [r14]
    0x22082e5: mov    esi,0x1
    0x22082ea: mov    rdi,r14
    0x22082ed: call   QWORD PTR [rax+0xe8]
    0x22082f3: mov    rdi,rbx
    0x22082f6: mov    rsi,rax
    0x22082f9: call   1eed2a0 <GameCore::Definition::RandomAgendaInEra::SetEraType(char const*)@plt>
    0x22082fe: mov    rax,QWORD PTR [r14]
    0x2208301: mov    esi,0x2
    0x2208306: mov    rdi,r14
    0x2208309: call   QWORD PTR [rax+0xf8]
    0x220830f: mov    rdi,rbx
    0x2208312: mov    esi,eax
    0x2208314: call   1f45320 <GameCore::Definition::RandomAgendaInEra::SetNumAgendas(int)@plt>
    0x2208319: mov    rax,QWORD PTR [r14]
    0x220831c: mov    esi,0x3
    0x2208321: mov    rdi,r14
    0x2208324: call   QWORD PTR [rax+0xe8]
    0x220832a: mov    rdi,rbx
    0x220832d: mov    rsi,rax
    0x2208330: call   1f2f330 <GameCore::Definition::RandomAgendaInEra::SetVisibilityType(char const*)@plt>
    0x2208335: mov    rax,rbx
    0x2208338: add    rsp,0x8
    0x220833c: pop    rbx
    0x220833d: pop    r14
    0x220833f: ret
    0x2208340: mov    r14,rax
    0x2208343: mov    rdi,rbx
    0x2208346: call   1e79f60 <operator delete(void*)@plt>
    0x220834b: mov    rdi,r14
    0x220834e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2208290";
}
// XP2 pending 0x2208360
const char * GameCore::Definition::RandomAgendaInEraCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2208360: lea    rax,[rip+0xc37821]        # 2e3fb88 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9f68>
    0x2208367: ret
    */
    throw "TODO: reconstruct 0x2208360";
}
// XP2 pending 0x2208370
const char * GameCore::Definition::RandomAgendaInEraCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2208370: lea    rax,[rip+0xc37839]        # 2e3fbb0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9f90>
    0x2208377: ret
    */
    throw "TODO: reconstruct 0x2208370";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgendaInEraEraReferencePropertyBuilder
// XP2 pending 0x229c6d0
const char * GameCore::Definition::RandomAgendaInEraEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229c6d0: lea    rax,[rip+0xbb72b7]        # 2e5398e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1dd6e>
    0x229c6d7: ret
    */
    throw "TODO: reconstruct 0x229c6d0";
}
// XP2 pending 0x229c6e0
void GameCore::Definition::RandomAgendaInEraEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomAgendaInEra * randomAgendaInEra, const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x229c6e0: jmp    1eeb1c0 <GameCore::Definition::RandomAgendaInEra::SetEraReference(GameCore::Definition::Era const*)@plt>
    */
    throw "TODO: reconstruct 0x229c6e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgendaInEraVisibilityReferencePropertyBuilder
// XP2 pending 0x229c700
const char * GameCore::Definition::RandomAgendaInEraVisibilityReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229c700: lea    rax,[rip+0xbb7317]        # 2e53a1e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ddfe>
    0x229c707: ret
    */
    throw "TODO: reconstruct 0x229c700";
}
// XP2 pending 0x229c710
void GameCore::Definition::RandomAgendaInEraVisibilityReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomAgendaInEra * randomAgendaInEra, const GameCore::Definition::Visibility * visibilityReference) {
    /* XP2 assembly
    0x229c710: jmp    1f382f0 <GameCore::Definition::RandomAgendaInEra::SetVisibilityReference(GameCore::Definition::Visibility const*)@plt>
    */
    throw "TODO: reconstruct 0x229c710";
}
#endif // XP2 scaffold
