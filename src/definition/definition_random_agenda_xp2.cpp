
#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgenda_XP2
// XP2 pending 0x2244e40
GameCore::Definition::RandomAgenda_XP2::RandomAgenda_XP2() {
    /* XP2 assembly
    0x2244e40: push   r15
    0x2244e42: push   r14
    0x2244e44: push   rbx
    0x2244e45: mov    rbx,rdi
    0x2244e48: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2244e4d: mov    rax,QWORD PTR [rip+0x18cc4dc]        # 3b11330 <vtable for GameCore::Definition::RandomAgenda_XP2+0xea6c8>
    0x2244e54: add    rax,0x10
    0x2244e58: mov    QWORD PTR [rbx],rax
    0x2244e5b: lea    r14,[rbx+0x20]
    0x2244e5f: mov    rdi,r14
    0x2244e62: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2244e67: lea    rdi,[rbx+0x28]
    0x2244e6b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2244e70: add    rbx,0x40
    0x2244e74: mov    rdi,rbx
    0x2244e77: pop    rbx
    0x2244e78: pop    r14
    0x2244e7a: pop    r15
    0x2244e7c: jmp    1f32610 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>::DefinitionReferenceCollection()@plt>
    0x2244e81: mov    r15,rax
    0x2244e84: mov    rdi,r14
    0x2244e87: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2244e8c: jmp    2244e91
    0x2244e8e: mov    r15,rax
    0x2244e91: mov    rdi,rbx
    0x2244e94: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2244e99: mov    rdi,r15
    0x2244e9c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2244e40";
}
// XP2 pending 0x227f310
GameCore::Definition::RandomAgenda_XP2::~RandomAgenda_XP2() {
    /* XP2 assembly
    0x227f310: push   rbx
    0x227f311: mov    rbx,rdi
    0x227f314: mov    rax,QWORD PTR [rip+0x1892015]        # 3b11330 <vtable for GameCore::Definition::RandomAgenda_XP2+0xea6c8>
    0x227f31b: add    rax,0x10
    0x227f31f: mov    QWORD PTR [rbx],rax
    0x227f322: lea    rdi,[rbx+0x40]
    0x227f326: call   1ef9460 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>::~DefinitionReferenceCollection()@plt>
    0x227f32b: lea    rdi,[rbx+0x28]
    0x227f32f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f334: lea    rdi,[rbx+0x20]
    0x227f338: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f33d: mov    rdi,rbx
    0x227f340: pop    rbx
    0x227f341: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227f310";
}
// XP2 pending 0x227f350
GameCore::Definition::RandomAgenda_XP2::~RandomAgenda_XP2() {
    /* XP2 assembly
    0x227f350: push   rbx
    0x227f351: mov    rbx,rdi
    0x227f354: call   1dff4e0 <GameCore::Definition::RandomAgenda_XP2::~RandomAgenda_XP2()@plt>
    0x227f359: mov    rdi,rbx
    0x227f35c: pop    rbx
    0x227f35d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227f350";
}
// XP2 pending 0x229c760
int32 GameCore::Definition::RandomAgenda_XP2::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229c760: mov    eax,DWORD PTR [rdi+0x10]
    0x229c763: ret
    */
    throw "TODO: reconstruct 0x229c760";
}
// XP2 pending 0x2244eb0
void GameCore::Definition::RandomAgenda_XP2::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2244eb0: mov    DWORD PTR [rdi+0x10],esi
    0x2244eb3: ret
    */
    throw "TODO: reconstruct 0x2244eb0";
}
// XP2 pending 0x22f69a0
void GameCore::Definition::RandomAgenda_XP2::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22f69a0: mov    DWORD PTR [rdi+0x14],esi
    0x22f69a3: ret
    */
    throw "TODO: reconstruct 0x22f69a0";
}
// XP2 pending 0x231d8f0
const char * GameCore::Definition::RandomAgenda_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231d8f0: add    rdi,0x28
    0x231d8f4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231d8f0";
}
// XP2 pending 0x22083b0
void GameCore::Definition::RandomAgenda_XP2::SetAgendaTag(const char * agendaTag) {
    /* XP2 assembly
    0x22083b0: add    rdi,0x20
    0x22083b4: test   rsi,rsi
    0x22083b7: je     22083be
    0x22083b9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22083be: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x22083b0";
}
// XP2 pending 0x22083d0
void GameCore::Definition::RandomAgenda_XP2::SetAgendaType(const char * agendaType) {
    /* XP2 assembly
    0x22083d0: push   r14
    0x22083d2: push   rbx
    0x22083d3: push   rax
    0x22083d4: mov    rbx,rsi
    0x22083d7: mov    r14,rdi
    0x22083da: lea    rdi,[r14+0x28]
    0x22083de: test   rbx,rbx
    0x22083e1: je     22083f5
    0x22083e3: mov    rsi,rbx
    0x22083e6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22083eb: mov    rdi,rbx
    0x22083ee: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22083f3: jmp    22083fc
    0x22083f5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22083fa: xor    eax,eax
    0x22083fc: mov    DWORD PTR [r14+0x18],eax
    0x2208400: add    rsp,0x8
    0x2208404: pop    rbx
    0x2208405: pop    r14
    0x2208407: ret
    */
    throw "TODO: reconstruct 0x22083d0";
}
// XP2 pending 0x2244ec0
void GameCore::Definition::RandomAgenda_XP2::SetIsRequiresReligion(bool requiresReligion) {
    /* XP2 assembly
    0x2244ec0: mov    al,BYTE PTR [rdi+0x30]
    0x2244ec3: and    al,0xfe
    0x2244ec5: or     al,sil
    0x2244ec8: mov    BYTE PTR [rdi+0x30],al
    0x2244ecb: ret
    */
    throw "TODO: reconstruct 0x2244ec0";
}
// XP2 pending 0x229c780
void GameCore::Definition::RandomAgenda_XP2::SetAgendaReference(const GameCore::Definition::Agenda * agendaReference) {
    /* XP2 assembly
    0x229c780: mov    QWORD PTR [rdi+0x38],rsi
    0x229c784: ret
    */
    throw "TODO: reconstruct 0x229c780";
}
// XP2 pending 0x229c7b0
void GameCore::Definition::RandomAgenda_XP2::SetRandomAgendaCollection(GameCore::Definition::RandomAgendaReferenceCollection && randomAgendaCollection) {
    /* XP2 assembly
    0x229c7b0: add    rdi,0x40
    0x229c7b4: jmp    1e59c60 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>&&)@plt>
    */
    throw "TODO: reconstruct 0x229c7b0";
}
// XP2 pending 0x231d8c0
void GameCore::Definition::RandomAgenda_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d8c0: push   r14
    0x231d8c2: push   rbx
    0x231d8c3: push   rax
    0x231d8c4: mov    r14,rsi
    0x231d8c7: mov    rbx,rdi
    0x231d8ca: call   1e49ce0 <GameCore::Definition::RandomAgenda_XP2::GetTypeName() const@plt>
    0x231d8cf: mov    rdi,rbx
    0x231d8d2: mov    rsi,r14
    0x231d8d5: mov    rdx,rax
    0x231d8d8: add    rsp,0x8
    0x231d8dc: pop    rbx
    0x231d8dd: pop    r14
    0x231d8df: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231d8c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgenda_XP2AgendaReferencePropertyBuilder
// XP2 pending 0x229c730
const char * GameCore::Definition::RandomAgenda_XP2AgendaReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229c730: lea    rax,[rip+0xbb738d]        # 2e53ac4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1dea4>
    0x229c737: ret
    */
    throw "TODO: reconstruct 0x229c730";
}
// XP2 pending 0x229c770
void GameCore::Definition::RandomAgenda_XP2AgendaReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomAgenda_XP2 * randomAgenda_XP2, const GameCore::Definition::Agenda * agendaReference) {
    /* XP2 assembly
    0x229c770: jmp    1e12b00 <GameCore::Definition::RandomAgenda_XP2::SetAgendaReference(GameCore::Definition::Agenda const*)@plt>
    */
    throw "TODO: reconstruct 0x229c770";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgenda_XP2CollectionBuilder
// XP2 pending 0x2208410
GameCore::Definition::RandomAgenda_XP2 * GameCore::Definition::RandomAgenda_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2208410: push   r14
    0x2208412: push   rbx
    0x2208413: push   rax
    0x2208414: mov    r14,rdi
    0x2208417: mov    edi,0x58
    0x220841c: call   1e72570 <operator new(unsigned long)@plt>
    0x2208421: mov    rbx,rax
    0x2208424: xorps  xmm0,xmm0
    0x2208427: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x220842b: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x220842f: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2208433: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2208437: movaps XMMWORD PTR [rbx],xmm0
    0x220843a: mov    QWORD PTR [rbx+0x50],0x0
    0x2208442: mov    rdi,rbx
    0x2208445: call   1f98270 <GameCore::Definition::RandomAgenda_XP2::RandomAgenda_XP2()@plt>
    0x220844a: mov    rax,QWORD PTR [r14]
    0x220844d: xor    esi,esi
    0x220844f: mov    rdi,r14
    0x2208452: call   QWORD PTR [rax+0xf8]
    0x2208458: mov    rdi,rbx
    0x220845b: mov    esi,eax
    0x220845d: call   1e29930 <GameCore::Definition::RandomAgenda_XP2::SetDatabaseRowId(int)@plt>
    0x2208462: mov    rax,QWORD PTR [r14]
    0x2208465: mov    esi,0x1
    0x220846a: mov    rdi,r14
    0x220846d: call   QWORD PTR [rax+0xe8]
    0x2208473: mov    rdi,rbx
    0x2208476: mov    rsi,rax
    0x2208479: call   1ebe080 <GameCore::Definition::RandomAgenda_XP2::SetAgendaTag(char const*)@plt>
    0x220847e: mov    rax,QWORD PTR [r14]
    0x2208481: mov    esi,0x2
    0x2208486: mov    rdi,r14
    0x2208489: call   QWORD PTR [rax+0xe8]
    0x220848f: mov    rdi,rbx
    0x2208492: mov    rsi,rax
    0x2208495: call   1fad860 <GameCore::Definition::RandomAgenda_XP2::SetAgendaType(char const*)@plt>
    0x220849a: mov    rax,QWORD PTR [r14]
    0x220849d: mov    esi,0x3
    0x22084a2: mov    rdi,r14
    0x22084a5: call   QWORD PTR [rax+0xf0]
    0x22084ab: movzx  esi,al
    0x22084ae: mov    rdi,rbx
    0x22084b1: call   1f222c0 <GameCore::Definition::RandomAgenda_XP2::SetIsRequiresReligion(bool)@plt>
    0x22084b6: mov    rax,rbx
    0x22084b9: add    rsp,0x8
    0x22084bd: pop    rbx
    0x22084be: pop    r14
    0x22084c0: ret
    0x22084c1: mov    r14,rax
    0x22084c4: mov    rdi,rbx
    0x22084c7: call   1e79f60 <operator delete(void*)@plt>
    0x22084cc: mov    rdi,r14
    0x22084cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2208410";
}
// XP2 pending 0x22084e0
const char * GameCore::Definition::RandomAgenda_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22084e0: lea    rax,[rip+0xc37722]        # 2e3fc09 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9fe9>
    0x22084e7: ret
    */
    throw "TODO: reconstruct 0x22084e0";
}
// XP2 pending 0x22084f0
const char * GameCore::Definition::RandomAgenda_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22084f0: lea    rax,[rip+0xc37739]        # 2e3fc30 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa010>
    0x22084f7: ret
    */
    throw "TODO: reconstruct 0x22084f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder
// XP2 pending 0x229c790
const char * GameCore::Definition::RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229c790: lea    rax,[rip+0xbb73c5]        # 2e53b5c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1df3c>
    0x229c797: ret
    */
    throw "TODO: reconstruct 0x229c790";
}
// XP2 pending 0x229c7a0
void GameCore::Definition::RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder::AssignProperty(GameCore::Definition::RandomAgenda_XP2 * randomAgenda_XP2, GameCore::Definition::RandomAgendaReferenceCollection && randomAgendaCollection) {
    /* XP2 assembly
    0x229c7a0: jmp    1f1fc10 <GameCore::Definition::RandomAgenda_XP2::SetRandomAgendaCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>&&)@plt>
    */
    throw "TODO: reconstruct 0x229c7a0";
}
#endif // XP2 scaffold
