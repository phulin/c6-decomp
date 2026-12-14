
#if 0 // XP2 scaffold
// GameCore::Definition::NamedVolcano
// XP2 pending 0x2240c90
GameCore::Definition::NamedVolcano::NamedVolcano() {
    /* XP2 assembly
    0x2240c90: push   r15
    0x2240c92: push   r14
    0x2240c94: push   rbx
    0x2240c95: mov    rbx,rdi
    0x2240c98: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2240c9d: mov    rax,QWORD PTR [rip+0x18cc204]        # 3b0cea8 <vtable for GameCore::Definition::NamedVolcano+0xe6980>
    0x2240ca4: add    rax,0x10
    0x2240ca8: mov    QWORD PTR [rbx],rax
    0x2240cab: lea    r14,[rbx+0x20]
    0x2240caf: mov    rdi,r14
    0x2240cb2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240cb7: lea    rdi,[rbx+0x28]
    0x2240cbb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240cc0: add    rbx,0x30
    0x2240cc4: mov    rdi,rbx
    0x2240cc7: pop    rbx
    0x2240cc8: pop    r14
    0x2240cca: pop    r15
    0x2240ccc: jmp    1e71a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::DefinitionReferenceCollection()@plt>
    0x2240cd1: mov    r15,rax
    0x2240cd4: mov    rdi,r14
    0x2240cd7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2240cdc: jmp    2240ce1
    0x2240cde: mov    r15,rax
    0x2240ce1: mov    rdi,rbx
    0x2240ce4: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2240ce9: mov    rdi,r15
    0x2240cec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2240c90";
}
// XP2 pending 0x227e640
GameCore::Definition::NamedVolcano::~NamedVolcano() {
    /* XP2 assembly
    0x227e640: push   rbx
    0x227e641: mov    rbx,rdi
    0x227e644: mov    rax,QWORD PTR [rip+0x188e85d]        # 3b0cea8 <vtable for GameCore::Definition::NamedVolcano+0xe6980>
    0x227e64b: add    rax,0x10
    0x227e64f: mov    QWORD PTR [rbx],rax
    0x227e652: lea    rdi,[rbx+0x30]
    0x227e656: call   1eb4a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::~DefinitionReferenceCollection()@plt>
    0x227e65b: lea    rdi,[rbx+0x28]
    0x227e65f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e664: lea    rdi,[rbx+0x20]
    0x227e668: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e66d: mov    rdi,rbx
    0x227e670: pop    rbx
    0x227e671: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227e640";
}
// XP2 pending 0x227e680
GameCore::Definition::NamedVolcano::~NamedVolcano() {
    /* XP2 assembly
    0x227e680: push   rbx
    0x227e681: mov    rbx,rdi
    0x227e684: call   1f1a2c0 <GameCore::Definition::NamedVolcano::~NamedVolcano()@plt>
    0x227e689: mov    rdi,rbx
    0x227e68c: pop    rbx
    0x227e68d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227e680";
}
// XP2 pending 0x229a580
int32 GameCore::Definition::NamedVolcano::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229a580: mov    eax,DWORD PTR [rdi+0x10]
    0x229a583: ret
    */
    throw "TODO: reconstruct 0x229a580";
}
// XP2 pending 0x2240d00
void GameCore::Definition::NamedVolcano::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2240d00: mov    DWORD PTR [rdi+0x10],esi
    0x2240d03: ret
    */
    throw "TODO: reconstruct 0x2240d00";
}
// XP2 pending 0x22ed170
void GameCore::Definition::NamedVolcano::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22ed170: mov    DWORD PTR [rdi+0x14],esi
    0x22ed173: ret
    */
    throw "TODO: reconstruct 0x22ed170";
}
// XP2 pending 0x231d300
const char * GameCore::Definition::NamedVolcano::GetTypeName() const {
    /* XP2 assembly
    0x231d300: add    rdi,0x28
    0x231d304: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231d300";
}
// XP2 pending 0x2204520
void GameCore::Definition::NamedVolcano::SetName(const char * name) {
    /* XP2 assembly
    0x2204520: add    rdi,0x20
    0x2204524: test   rsi,rsi
    0x2204527: je     220452e
    0x2204529: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220452e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2204520";
}
// XP2 pending 0x2204540
void GameCore::Definition::NamedVolcano::SetNamedVolcanoType(const char * namedVolcanoType) {
    /* XP2 assembly
    0x2204540: push   r14
    0x2204542: push   rbx
    0x2204543: push   rax
    0x2204544: mov    rbx,rsi
    0x2204547: mov    r14,rdi
    0x220454a: lea    rdi,[r14+0x28]
    0x220454e: test   rbx,rbx
    0x2204551: je     2204565
    0x2204553: mov    rsi,rbx
    0x2204556: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220455b: mov    rdi,rbx
    0x220455e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2204563: jmp    220456c
    0x2204565: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220456a: xor    eax,eax
    0x220456c: mov    DWORD PTR [r14+0x18],eax
    0x2204570: add    rsp,0x8
    0x2204574: pop    rbx
    0x2204575: pop    r14
    0x2204577: ret
    */
    throw "TODO: reconstruct 0x2204540";
}
// XP2 pending 0x229a5a0
void GameCore::Definition::NamedVolcano::SetVolcanoCivilizations(GameCore::Definition::CivilizationReferenceCollection && volcanoCivilizations) {
    /* XP2 assembly
    0x229a5a0: add    rdi,0x30
    0x229a5a4: jmp    1ee3520 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&&)@plt>
    */
    throw "TODO: reconstruct 0x229a5a0";
}
// XP2 pending 0x231d2d0
void GameCore::Definition::NamedVolcano::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d2d0: push   r14
    0x231d2d2: push   rbx
    0x231d2d3: push   rax
    0x231d2d4: mov    r14,rsi
    0x231d2d7: mov    rbx,rdi
    0x231d2da: call   1e4d600 <GameCore::Definition::NamedVolcano::GetTypeName() const@plt>
    0x231d2df: mov    rdi,rbx
    0x231d2e2: mov    rsi,r14
    0x231d2e5: mov    rdx,rax
    0x231d2e8: add    rsp,0x8
    0x231d2ec: pop    rbx
    0x231d2ed: pop    r14
    0x231d2ef: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231d2d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedVolcanoCollectionBuilder
// XP2 pending 0x2204580
GameCore::Definition::NamedVolcano * GameCore::Definition::NamedVolcanoCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2204580: push   r14
    0x2204582: push   rbx
    0x2204583: push   rax
    0x2204584: mov    r14,rdi
    0x2204587: mov    edi,0x48
    0x220458c: call   1e72570 <operator new(unsigned long)@plt>
    0x2204591: mov    rbx,rax
    0x2204594: xorps  xmm0,xmm0
    0x2204597: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x220459b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220459f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22045a3: movaps XMMWORD PTR [rbx],xmm0
    0x22045a6: mov    QWORD PTR [rbx+0x40],0x0
    0x22045ae: mov    rdi,rbx
    0x22045b1: call   1f58e40 <GameCore::Definition::NamedVolcano::NamedVolcano()@plt>
    0x22045b6: mov    rax,QWORD PTR [r14]
    0x22045b9: xor    esi,esi
    0x22045bb: mov    rdi,r14
    0x22045be: call   QWORD PTR [rax+0xf8]
    0x22045c4: mov    rdi,rbx
    0x22045c7: mov    esi,eax
    0x22045c9: call   1fb6300 <GameCore::Definition::NamedVolcano::SetDatabaseRowId(int)@plt>
    0x22045ce: mov    rax,QWORD PTR [r14]
    0x22045d1: mov    esi,0x1
    0x22045d6: mov    rdi,r14
    0x22045d9: call   QWORD PTR [rax+0xe8]
    0x22045df: mov    rdi,rbx
    0x22045e2: mov    rsi,rax
    0x22045e5: call   1f274a0 <GameCore::Definition::NamedVolcano::SetName(char const*)@plt>
    0x22045ea: mov    rax,QWORD PTR [r14]
    0x22045ed: mov    esi,0x2
    0x22045f2: mov    rdi,r14
    0x22045f5: call   QWORD PTR [rax+0xe8]
    0x22045fb: mov    rdi,rbx
    0x22045fe: mov    rsi,rax
    0x2204601: call   1edaec0 <GameCore::Definition::NamedVolcano::SetNamedVolcanoType(char const*)@plt>
    0x2204606: mov    rax,rbx
    0x2204609: add    rsp,0x8
    0x220460d: pop    rbx
    0x220460e: pop    r14
    0x2204610: ret
    0x2204611: mov    r14,rax
    0x2204614: mov    rdi,rbx
    0x2204617: call   1e79f60 <operator delete(void*)@plt>
    0x220461c: mov    rdi,r14
    0x220461f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2204580";
}
// XP2 pending 0x2204630
const char * GameCore::Definition::NamedVolcanoCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2204630: lea    rax,[rip+0xc3a429]        # 2e3ea60 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8e40>
    0x2204637: ret
    */
    throw "TODO: reconstruct 0x2204630";
}
// XP2 pending 0x2204640
const char * GameCore::Definition::NamedVolcanoCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2204640: lea    rax,[rip+0xc3a43d]        # 2e3ea84 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8e64>
    0x2204647: ret
    */
    throw "TODO: reconstruct 0x2204640";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedVolcanoVolcanoCivilizationsPropertyBuilder
// XP2 pending 0x229a550
const char * GameCore::Definition::NamedVolcanoVolcanoCivilizationsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229a550: lea    rax,[rip+0xbb799f]        # 2e51ef6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1c2d6>
    0x229a557: ret
    */
    throw "TODO: reconstruct 0x229a550";
}
// XP2 pending 0x229a590
void GameCore::Definition::NamedVolcanoVolcanoCivilizationsPropertyBuilder::AssignProperty(GameCore::Definition::NamedVolcano * namedVolcano, GameCore::Definition::CivilizationReferenceCollection && volcanoCivilizations) {
    /* XP2 assembly
    0x229a590: jmp    1e07a80 <GameCore::Definition::NamedVolcano::SetVolcanoCivilizations(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&&)@plt>
    */
    throw "TODO: reconstruct 0x229a590";
}
#endif // XP2 scaffold
