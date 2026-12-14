
#if 0 // XP2 scaffold
// GameCore::Definition::NamedVolcanoCivilization
// XP2 pending 0x2240e40
GameCore::Definition::NamedVolcanoCivilization::NamedVolcanoCivilization() {
    /* XP2 assembly
    0x2240e40: push   r15
    0x2240e42: push   r14
    0x2240e44: push   rbx
    0x2240e45: mov    rbx,rdi
    0x2240e48: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2240e4d: mov    rax,QWORD PTR [rip+0x18e0e5c]        # 3b21cb0 <vtable for GameCore::Definition::NamedVolcanoCivilization+0xfb748>
    0x2240e54: add    rax,0x10
    0x2240e58: mov    QWORD PTR [rbx],rax
    0x2240e5b: lea    r14,[rbx+0x18]
    0x2240e5f: mov    rdi,r14
    0x2240e62: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240e67: lea    rdi,[rbx+0x20]
    0x2240e6b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240e70: pop    rbx
    0x2240e71: pop    r14
    0x2240e73: pop    r15
    0x2240e75: ret
    0x2240e76: mov    r15,rax
    0x2240e79: mov    rdi,r14
    0x2240e7c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2240e81: jmp    2240e86
    0x2240e83: mov    r15,rax
    0x2240e86: mov    rdi,rbx
    0x2240e89: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2240e8e: mov    rdi,r15
    0x2240e91: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2240e40";
}
// XP2 pending 0x227e6a0
GameCore::Definition::NamedVolcanoCivilization::~NamedVolcanoCivilization() {
    /* XP2 assembly
    0x227e6a0: push   rbx
    0x227e6a1: mov    rbx,rdi
    0x227e6a4: mov    rax,QWORD PTR [rip+0x18a3605]        # 3b21cb0 <vtable for GameCore::Definition::NamedVolcanoCivilization+0xfb748>
    0x227e6ab: add    rax,0x10
    0x227e6af: mov    QWORD PTR [rbx],rax
    0x227e6b2: lea    rdi,[rbx+0x20]
    0x227e6b6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e6bb: lea    rdi,[rbx+0x18]
    0x227e6bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e6c4: mov    rdi,rbx
    0x227e6c7: pop    rbx
    0x227e6c8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227e6a0";
}
// XP2 pending 0x227e6d0
GameCore::Definition::NamedVolcanoCivilization::~NamedVolcanoCivilization() {
    /* XP2 assembly
    0x227e6d0: push   rbx
    0x227e6d1: mov    rbx,rdi
    0x227e6d4: call   1ee7c30 <GameCore::Definition::NamedVolcanoCivilization::~NamedVolcanoCivilization()@plt>
    0x227e6d9: mov    rdi,rbx
    0x227e6dc: pop    rbx
    0x227e6dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227e6d0";
}
// XP2 pending 0x229a5e0
int32 GameCore::Definition::NamedVolcanoCivilization::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229a5e0: mov    eax,DWORD PTR [rdi+0x10]
    0x229a5e3: ret
    */
    throw "TODO: reconstruct 0x229a5e0";
}
// XP2 pending 0x2240ea0
void GameCore::Definition::NamedVolcanoCivilization::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2240ea0: mov    DWORD PTR [rdi+0x10],esi
    0x2240ea3: ret
    */
    throw "TODO: reconstruct 0x2240ea0";
}
// XP2 pending 0x22ed980
void GameCore::Definition::NamedVolcanoCivilization::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22ed980: mov    DWORD PTR [rdi+0x14],esi
    0x22ed983: ret
    */
    throw "TODO: reconstruct 0x22ed980";
}
// XP2 pending 0x2204660
void GameCore::Definition::NamedVolcanoCivilization::SetCivilizationType(const char * civilizationType) {
    /* XP2 assembly
    0x2204660: add    rdi,0x18
    0x2204664: test   rsi,rsi
    0x2204667: je     220466e
    0x2204669: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220466e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2204660";
}
// XP2 pending 0x2204680
void GameCore::Definition::NamedVolcanoCivilization::SetNamedVolcanoType(const char * namedVolcanoType) {
    /* XP2 assembly
    0x2204680: add    rdi,0x20
    0x2204684: test   rsi,rsi
    0x2204687: je     220468e
    0x2204689: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220468e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2204680";
}
// XP2 pending 0x229a650
void GameCore::Definition::NamedVolcanoCivilization::SetNamedVolcanoReference(const GameCore::Definition::NamedVolcano * namedVolcanoReference) {
    /* XP2 assembly
    0x229a650: mov    QWORD PTR [rdi+0x28],rsi
    0x229a654: ret
    */
    throw "TODO: reconstruct 0x229a650";
}
// XP2 pending 0x231d310
void GameCore::Definition::NamedVolcanoCivilization::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d310: ret
    */
    throw "TODO: reconstruct 0x231d310";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedVolcanoCivilizationCollectionBuilder
// XP2 pending 0x22046a0
GameCore::Definition::NamedVolcanoCivilization * GameCore::Definition::NamedVolcanoCivilizationCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22046a0: push   r14
    0x22046a2: push   rbx
    0x22046a3: push   rax
    0x22046a4: mov    r14,rdi
    0x22046a7: mov    edi,0x30
    0x22046ac: call   1e72570 <operator new(unsigned long)@plt>
    0x22046b1: mov    rbx,rax
    0x22046b4: xorps  xmm0,xmm0
    0x22046b7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22046bb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22046bf: movaps XMMWORD PTR [rbx],xmm0
    0x22046c2: mov    rdi,rbx
    0x22046c5: call   1eb9a40 <GameCore::Definition::NamedVolcanoCivilization::NamedVolcanoCivilization()@plt>
    0x22046ca: mov    rax,QWORD PTR [r14]
    0x22046cd: xor    esi,esi
    0x22046cf: mov    rdi,r14
    0x22046d2: call   QWORD PTR [rax+0xf8]
    0x22046d8: mov    rdi,rbx
    0x22046db: mov    esi,eax
    0x22046dd: call   1e22e20 <GameCore::Definition::NamedVolcanoCivilization::SetDatabaseRowId(int)@plt>
    0x22046e2: mov    rax,QWORD PTR [r14]
    0x22046e5: mov    esi,0x1
    0x22046ea: mov    rdi,r14
    0x22046ed: call   QWORD PTR [rax+0xe8]
    0x22046f3: mov    rdi,rbx
    0x22046f6: mov    rsi,rax
    0x22046f9: call   1e52a20 <GameCore::Definition::NamedVolcanoCivilization::SetCivilizationType(char const*)@plt>
    0x22046fe: mov    rax,QWORD PTR [r14]
    0x2204701: mov    esi,0x2
    0x2204706: mov    rdi,r14
    0x2204709: call   QWORD PTR [rax+0xe8]
    0x220470f: mov    rdi,rbx
    0x2204712: mov    rsi,rax
    0x2204715: call   1e03ac0 <GameCore::Definition::NamedVolcanoCivilization::SetNamedVolcanoType(char const*)@plt>
    0x220471a: mov    rax,rbx
    0x220471d: add    rsp,0x8
    0x2204721: pop    rbx
    0x2204722: pop    r14
    0x2204724: ret
    0x2204725: mov    r14,rax
    0x2204728: mov    rdi,rbx
    0x220472b: call   1e79f60 <operator delete(void*)@plt>
    0x2204730: mov    rdi,r14
    0x2204733: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22046a0";
}
// XP2 pending 0x2204740
const char * GameCore::Definition::NamedVolcanoCivilizationCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2204740: lea    rax,[rip+0xc3a385]        # 2e3eacc <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8eac>
    0x2204747: ret
    */
    throw "TODO: reconstruct 0x2204740";
}
// XP2 pending 0x2204750
const char * GameCore::Definition::NamedVolcanoCivilizationCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2204750: lea    rax,[rip+0xc3a3a4]        # 2e3eafb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8edb>
    0x2204757: ret
    */
    throw "TODO: reconstruct 0x2204750";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder
// XP2 pending 0x229a5b0
const char * GameCore::Definition::NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229a5b0: lea    rax,[rip+0xbb7a36]        # 2e51fed <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1c3cd>
    0x229a5b7: ret
    */
    throw "TODO: reconstruct 0x229a5b0";
}
// XP2 pending 0x229a640
void GameCore::Definition::NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder::AssignProperty(GameCore::Definition::NamedVolcanoCivilization * namedVolcanoCivilization, const GameCore::Definition::NamedVolcano * namedVolcanoReference) {
    /* XP2 assembly
    0x229a640: jmp    1f40170 <GameCore::Definition::NamedVolcanoCivilization::SetNamedVolcanoReference(GameCore::Definition::NamedVolcano const*)@plt>
    */
    throw "TODO: reconstruct 0x229a640";
}
#endif // XP2 scaffold
