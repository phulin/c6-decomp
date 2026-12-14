
#if 0 // XP2 scaffold
// GameCore::Definition::NamedRiverCivilization
// XP2 pending 0x2240800
GameCore::Definition::NamedRiverCivilization::NamedRiverCivilization() {
    /* XP2 assembly
    0x2240800: push   r15
    0x2240802: push   r14
    0x2240804: push   rbx
    0x2240805: mov    rbx,rdi
    0x2240808: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x224080d: mov    rax,QWORD PTR [rip+0x18d0314]        # 3b10b28 <vtable for GameCore::Definition::NamedRiverCivilization+0xea6c0>
    0x2240814: add    rax,0x10
    0x2240818: mov    QWORD PTR [rbx],rax
    0x224081b: lea    r14,[rbx+0x18]
    0x224081f: mov    rdi,r14
    0x2240822: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240827: lea    rdi,[rbx+0x20]
    0x224082b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240830: pop    rbx
    0x2240831: pop    r14
    0x2240833: pop    r15
    0x2240835: ret
    0x2240836: mov    r15,rax
    0x2240839: mov    rdi,r14
    0x224083c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2240841: jmp    2240846
    0x2240843: mov    r15,rax
    0x2240846: mov    rdi,rbx
    0x2240849: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x224084e: mov    rdi,r15
    0x2240851: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2240800";
}
// XP2 pending 0x227e540
GameCore::Definition::NamedRiverCivilization::~NamedRiverCivilization() {
    /* XP2 assembly
    0x227e540: push   rbx
    0x227e541: mov    rbx,rdi
    0x227e544: mov    rax,QWORD PTR [rip+0x18925dd]        # 3b10b28 <vtable for GameCore::Definition::NamedRiverCivilization+0xea6c0>
    0x227e54b: add    rax,0x10
    0x227e54f: mov    QWORD PTR [rbx],rax
    0x227e552: lea    rdi,[rbx+0x20]
    0x227e556: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e55b: lea    rdi,[rbx+0x18]
    0x227e55f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e564: mov    rdi,rbx
    0x227e567: pop    rbx
    0x227e568: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227e540";
}
// XP2 pending 0x227e570
GameCore::Definition::NamedRiverCivilization::~NamedRiverCivilization() {
    /* XP2 assembly
    0x227e570: push   rbx
    0x227e571: mov    rbx,rdi
    0x227e574: call   1ea26e0 <GameCore::Definition::NamedRiverCivilization::~NamedRiverCivilization()@plt>
    0x227e579: mov    rdi,rbx
    0x227e57c: pop    rbx
    0x227e57d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227e570";
}
// XP2 pending 0x229a3c0
int32 GameCore::Definition::NamedRiverCivilization::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229a3c0: mov    eax,DWORD PTR [rdi+0x10]
    0x229a3c3: ret
    */
    throw "TODO: reconstruct 0x229a3c0";
}
// XP2 pending 0x2240860
void GameCore::Definition::NamedRiverCivilization::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2240860: mov    DWORD PTR [rdi+0x10],esi
    0x2240863: ret
    */
    throw "TODO: reconstruct 0x2240860";
}
// XP2 pending 0x22ec320
void GameCore::Definition::NamedRiverCivilization::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22ec320: mov    DWORD PTR [rdi+0x14],esi
    0x22ec323: ret
    */
    throw "TODO: reconstruct 0x22ec320";
}
// XP2 pending 0x22041c0
void GameCore::Definition::NamedRiverCivilization::SetCivilizationType(const char * civilizationType) {
    /* XP2 assembly
    0x22041c0: add    rdi,0x18
    0x22041c4: test   rsi,rsi
    0x22041c7: je     22041ce
    0x22041c9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22041ce: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x22041c0";
}
// XP2 pending 0x22041e0
void GameCore::Definition::NamedRiverCivilization::SetNamedRiverType(const char * namedRiverType) {
    /* XP2 assembly
    0x22041e0: add    rdi,0x20
    0x22041e4: test   rsi,rsi
    0x22041e7: je     22041ee
    0x22041e9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22041ee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x22041e0";
}
// XP2 pending 0x229a430
void GameCore::Definition::NamedRiverCivilization::SetNamedRiverReference(const GameCore::Definition::NamedRiver * namedRiverReference) {
    /* XP2 assembly
    0x229a430: mov    QWORD PTR [rdi+0x28],rsi
    0x229a434: ret
    */
    throw "TODO: reconstruct 0x229a430";
}
// XP2 pending 0x231d270
void GameCore::Definition::NamedRiverCivilization::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d270: ret
    */
    throw "TODO: reconstruct 0x231d270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedRiverCivilizationCollectionBuilder
// XP2 pending 0x2204200
GameCore::Definition::NamedRiverCivilization * GameCore::Definition::NamedRiverCivilizationCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2204200: push   r14
    0x2204202: push   rbx
    0x2204203: push   rax
    0x2204204: mov    r14,rdi
    0x2204207: mov    edi,0x30
    0x220420c: call   1e72570 <operator new(unsigned long)@plt>
    0x2204211: mov    rbx,rax
    0x2204214: xorps  xmm0,xmm0
    0x2204217: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220421b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220421f: movaps XMMWORD PTR [rbx],xmm0
    0x2204222: mov    rdi,rbx
    0x2204225: call   1ed1d00 <GameCore::Definition::NamedRiverCivilization::NamedRiverCivilization()@plt>
    0x220422a: mov    rax,QWORD PTR [r14]
    0x220422d: xor    esi,esi
    0x220422f: mov    rdi,r14
    0x2204232: call   QWORD PTR [rax+0xf8]
    0x2204238: mov    rdi,rbx
    0x220423b: mov    esi,eax
    0x220423d: call   1e4d2f0 <GameCore::Definition::NamedRiverCivilization::SetDatabaseRowId(int)@plt>
    0x2204242: mov    rax,QWORD PTR [r14]
    0x2204245: mov    esi,0x1
    0x220424a: mov    rdi,r14
    0x220424d: call   QWORD PTR [rax+0xe8]
    0x2204253: mov    rdi,rbx
    0x2204256: mov    rsi,rax
    0x2204259: call   1e00e20 <GameCore::Definition::NamedRiverCivilization::SetCivilizationType(char const*)@plt>
    0x220425e: mov    rax,QWORD PTR [r14]
    0x2204261: mov    esi,0x2
    0x2204266: mov    rdi,r14
    0x2204269: call   QWORD PTR [rax+0xe8]
    0x220426f: mov    rdi,rbx
    0x2204272: mov    rsi,rax
    0x2204275: call   1e38b10 <GameCore::Definition::NamedRiverCivilization::SetNamedRiverType(char const*)@plt>
    0x220427a: mov    rax,rbx
    0x220427d: add    rsp,0x8
    0x2204281: pop    rbx
    0x2204282: pop    r14
    0x2204284: ret
    0x2204285: mov    r14,rax
    0x2204288: mov    rdi,rbx
    0x220428b: call   1e79f60 <operator delete(void*)@plt>
    0x2204290: mov    rdi,r14
    0x2204293: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2204200";
}
// XP2 pending 0x22042a0
const char * GameCore::Definition::NamedRiverCivilizationCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22042a0: lea    rax,[rip+0xc3a651]        # 2e3e8f8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8cd8>
    0x22042a7: ret
    */
    throw "TODO: reconstruct 0x22042a0";
}
// XP2 pending 0x22042b0
const char * GameCore::Definition::NamedRiverCivilizationCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22042b0: lea    rax,[rip+0xc3a66e]        # 2e3e925 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8d05>
    0x22042b7: ret
    */
    throw "TODO: reconstruct 0x22042b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedRiverCivilizationNamedRiverReferencePropertyBuilder
// XP2 pending 0x229a390
const char * GameCore::Definition::NamedRiverCivilizationNamedRiverReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229a390: lea    rax,[rip+0xbb792d]        # 2e51cc4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1c0a4>
    0x229a397: ret
    */
    throw "TODO: reconstruct 0x229a390";
}
// XP2 pending 0x229a420
void GameCore::Definition::NamedRiverCivilizationNamedRiverReferencePropertyBuilder::AssignProperty(GameCore::Definition::NamedRiverCivilization * namedRiverCivilization, const GameCore::Definition::NamedRiver * namedRiverReference) {
    /* XP2 assembly
    0x229a420: jmp    1e99340 <GameCore::Definition::NamedRiverCivilization::SetNamedRiverReference(GameCore::Definition::NamedRiver const*)@plt>
    */
    throw "TODO: reconstruct 0x229a420";
}
#endif // XP2 scaffold
