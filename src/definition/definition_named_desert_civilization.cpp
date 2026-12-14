
#if 0 // XP2 scaffold
// GameCore::Definition::NamedDesertCivilization
// XP2 pending 0x223fb80
GameCore::Definition::NamedDesertCivilization::NamedDesertCivilization() {
    /* XP2 assembly
    0x223fb80: push   r15
    0x223fb82: push   r14
    0x223fb84: push   rbx
    0x223fb85: mov    rbx,rdi
    0x223fb88: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223fb8d: mov    rax,QWORD PTR [rip+0x18cc544]        # 3b0c0d8 <vtable for GameCore::Definition::NamedDesertCivilization+0xe5e70>
    0x223fb94: add    rax,0x10
    0x223fb98: mov    QWORD PTR [rbx],rax
    0x223fb9b: lea    r14,[rbx+0x18]
    0x223fb9f: mov    rdi,r14
    0x223fba2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223fba7: lea    rdi,[rbx+0x20]
    0x223fbab: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223fbb0: pop    rbx
    0x223fbb1: pop    r14
    0x223fbb3: pop    r15
    0x223fbb5: ret
    0x223fbb6: mov    r15,rax
    0x223fbb9: mov    rdi,r14
    0x223fbbc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223fbc1: jmp    223fbc6
    0x223fbc3: mov    r15,rax
    0x223fbc6: mov    rdi,rbx
    0x223fbc9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223fbce: mov    rdi,r15
    0x223fbd1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223fb80";
}
// XP2 pending 0x227e280
GameCore::Definition::NamedDesertCivilization::~NamedDesertCivilization() {
    /* XP2 assembly
    0x227e280: push   rbx
    0x227e281: mov    rbx,rdi
    0x227e284: mov    rax,QWORD PTR [rip+0x188de4d]        # 3b0c0d8 <vtable for GameCore::Definition::NamedDesertCivilization+0xe5e70>
    0x227e28b: add    rax,0x10
    0x227e28f: mov    QWORD PTR [rbx],rax
    0x227e292: lea    rdi,[rbx+0x20]
    0x227e296: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e29b: lea    rdi,[rbx+0x18]
    0x227e29f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e2a4: mov    rdi,rbx
    0x227e2a7: pop    rbx
    0x227e2a8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227e280";
}
// XP2 pending 0x227e2b0
GameCore::Definition::NamedDesertCivilization::~NamedDesertCivilization() {
    /* XP2 assembly
    0x227e2b0: push   rbx
    0x227e2b1: mov    rbx,rdi
    0x227e2b4: call   1f99240 <GameCore::Definition::NamedDesertCivilization::~NamedDesertCivilization()@plt>
    0x227e2b9: mov    rdi,rbx
    0x227e2bc: pop    rbx
    0x227e2bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227e2b0";
}
// XP2 pending 0x2299f80
int32 GameCore::Definition::NamedDesertCivilization::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2299f80: mov    eax,DWORD PTR [rdi+0x10]
    0x2299f83: ret
    */
    throw "TODO: reconstruct 0x2299f80";
}
// XP2 pending 0x223fbe0
void GameCore::Definition::NamedDesertCivilization::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x223fbe0: mov    DWORD PTR [rdi+0x10],esi
    0x223fbe3: ret
    */
    throw "TODO: reconstruct 0x223fbe0";
}
// XP2 pending 0x22e9660
void GameCore::Definition::NamedDesertCivilization::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22e9660: mov    DWORD PTR [rdi+0x14],esi
    0x22e9663: ret
    */
    throw "TODO: reconstruct 0x22e9660";
}
// XP2 pending 0x2203880
void GameCore::Definition::NamedDesertCivilization::SetCivilizationType(const char * civilizationType) {
    /* XP2 assembly
    0x2203880: add    rdi,0x18
    0x2203884: test   rsi,rsi
    0x2203887: je     220388e
    0x2203889: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220388e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2203880";
}
// XP2 pending 0x22038a0
void GameCore::Definition::NamedDesertCivilization::SetNamedDesertType(const char * namedDesertType) {
    /* XP2 assembly
    0x22038a0: add    rdi,0x20
    0x22038a4: test   rsi,rsi
    0x22038a7: je     22038ae
    0x22038a9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22038ae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x22038a0";
}
// XP2 pending 0x2299ff0
void GameCore::Definition::NamedDesertCivilization::SetNamedDesertReference(const GameCore::Definition::NamedDesert * namedDesertReference) {
    /* XP2 assembly
    0x2299ff0: mov    QWORD PTR [rdi+0x28],rsi
    0x2299ff4: ret
    */
    throw "TODO: reconstruct 0x2299ff0";
}
// XP2 pending 0x231d130
void GameCore::Definition::NamedDesertCivilization::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d130: ret
    */
    throw "TODO: reconstruct 0x231d130";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedDesertCivilizationCollectionBuilder
// XP2 pending 0x22038c0
GameCore::Definition::NamedDesertCivilization * GameCore::Definition::NamedDesertCivilizationCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22038c0: push   r14
    0x22038c2: push   rbx
    0x22038c3: push   rax
    0x22038c4: mov    r14,rdi
    0x22038c7: mov    edi,0x30
    0x22038cc: call   1e72570 <operator new(unsigned long)@plt>
    0x22038d1: mov    rbx,rax
    0x22038d4: xorps  xmm0,xmm0
    0x22038d7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22038db: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22038df: movaps XMMWORD PTR [rbx],xmm0
    0x22038e2: mov    rdi,rbx
    0x22038e5: call   1e63050 <GameCore::Definition::NamedDesertCivilization::NamedDesertCivilization()@plt>
    0x22038ea: mov    rax,QWORD PTR [r14]
    0x22038ed: xor    esi,esi
    0x22038ef: mov    rdi,r14
    0x22038f2: call   QWORD PTR [rax+0xf8]
    0x22038f8: mov    rdi,rbx
    0x22038fb: mov    esi,eax
    0x22038fd: call   1f8b5a0 <GameCore::Definition::NamedDesertCivilization::SetDatabaseRowId(int)@plt>
    0x2203902: mov    rax,QWORD PTR [r14]
    0x2203905: mov    esi,0x1
    0x220390a: mov    rdi,r14
    0x220390d: call   QWORD PTR [rax+0xe8]
    0x2203913: mov    rdi,rbx
    0x2203916: mov    rsi,rax
    0x2203919: call   1f1f310 <GameCore::Definition::NamedDesertCivilization::SetCivilizationType(char const*)@plt>
    0x220391e: mov    rax,QWORD PTR [r14]
    0x2203921: mov    esi,0x2
    0x2203926: mov    rdi,r14
    0x2203929: call   QWORD PTR [rax+0xe8]
    0x220392f: mov    rdi,rbx
    0x2203932: mov    rsi,rax
    0x2203935: call   1f36cb0 <GameCore::Definition::NamedDesertCivilization::SetNamedDesertType(char const*)@plt>
    0x220393a: mov    rax,rbx
    0x220393d: add    rsp,0x8
    0x2203941: pop    rbx
    0x2203942: pop    r14
    0x2203944: ret
    0x2203945: mov    r14,rax
    0x2203948: mov    rdi,rbx
    0x220394b: call   1e79f60 <operator delete(void*)@plt>
    0x2203950: mov    rdi,r14
    0x2203953: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22038c0";
}
// XP2 pending 0x2203960
const char * GameCore::Definition::NamedDesertCivilizationCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2203960: lea    rax,[rip+0xc3abd2]        # 2e3e539 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8919>
    0x2203967: ret
    */
    throw "TODO: reconstruct 0x2203960";
}
// XP2 pending 0x2203970
const char * GameCore::Definition::NamedDesertCivilizationCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2203970: lea    rax,[rip+0xc3abf0]        # 2e3e567 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8947>
    0x2203977: ret
    */
    throw "TODO: reconstruct 0x2203970";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedDesertCivilizationNamedDesertReferencePropertyBuilder
// XP2 pending 0x2299f50
const char * GameCore::Definition::NamedDesertCivilizationNamedDesertReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2299f50: lea    rax,[rip+0xbb76f9]        # 2e51650 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ba30>
    0x2299f57: ret
    */
    throw "TODO: reconstruct 0x2299f50";
}
// XP2 pending 0x2299fe0
void GameCore::Definition::NamedDesertCivilizationNamedDesertReferencePropertyBuilder::AssignProperty(GameCore::Definition::NamedDesertCivilization * namedDesertCivilization, const GameCore::Definition::NamedDesert * namedDesertReference) {
    /* XP2 assembly
    0x2299fe0: jmp    1f14e00 <GameCore::Definition::NamedDesertCivilization::SetNamedDesertReference(GameCore::Definition::NamedDesert const*)@plt>
    */
    throw "TODO: reconstruct 0x2299fe0";
}
#endif // XP2 scaffold
