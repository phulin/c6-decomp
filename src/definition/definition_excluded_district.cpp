
#if 0 // XP2 scaffold
// GameCore::Definition::ExcludedDistrict
// XP2 pending 0x2233120
GameCore::Definition::ExcludedDistrict::ExcludedDistrict() {
    /* XP2 assembly
    0x2233120: push   r15
    0x2233122: push   r14
    0x2233124: push   rbx
    0x2233125: mov    rbx,rdi
    0x2233128: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223312d: mov    rax,QWORD PTR [rip+0x18e1dac]        # 3b14ee0 <vtable for GameCore::Definition::ExcludedDistrict+0xf01b8>
    0x2233134: add    rax,0x10
    0x2233138: mov    QWORD PTR [rbx],rax
    0x223313b: lea    r14,[rbx+0x18]
    0x223313f: mov    rdi,r14
    0x2233142: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2233147: lea    rdi,[rbx+0x20]
    0x223314b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2233150: pop    rbx
    0x2233151: pop    r14
    0x2233153: pop    r15
    0x2233155: ret
    0x2233156: mov    r15,rax
    0x2233159: mov    rdi,r14
    0x223315c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2233161: jmp    2233166
    0x2233163: mov    r15,rax
    0x2233166: mov    rdi,rbx
    0x2233169: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223316e: mov    rdi,r15
    0x2233171: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2233120";
}
// XP2 pending 0x227bb50
GameCore::Definition::ExcludedDistrict::~ExcludedDistrict() {
    /* XP2 assembly
    0x227bb50: push   rbx
    0x227bb51: mov    rbx,rdi
    0x227bb54: mov    rax,QWORD PTR [rip+0x1899385]        # 3b14ee0 <vtable for GameCore::Definition::ExcludedDistrict+0xf01b8>
    0x227bb5b: add    rax,0x10
    0x227bb5f: mov    QWORD PTR [rbx],rax
    0x227bb62: lea    rdi,[rbx+0x20]
    0x227bb66: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227bb6b: lea    rdi,[rbx+0x18]
    0x227bb6f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227bb74: mov    rdi,rbx
    0x227bb77: pop    rbx
    0x227bb78: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227bb50";
}
// XP2 pending 0x227bb80
GameCore::Definition::ExcludedDistrict::~ExcludedDistrict() {
    /* XP2 assembly
    0x227bb80: push   rbx
    0x227bb81: mov    rbx,rdi
    0x227bb84: call   1f3d540 <GameCore::Definition::ExcludedDistrict::~ExcludedDistrict()@plt>
    0x227bb89: mov    rdi,rbx
    0x227bb8c: pop    rbx
    0x227bb8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227bb80";
}
// XP2 pending 0x228e440
int32 GameCore::Definition::ExcludedDistrict::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228e440: mov    eax,DWORD PTR [rdi+0x10]
    0x228e443: ret
    */
    throw "TODO: reconstruct 0x228e440";
}
// XP2 pending 0x2233180
void GameCore::Definition::ExcludedDistrict::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2233180: mov    DWORD PTR [rdi+0x10],esi
    0x2233183: ret
    */
    throw "TODO: reconstruct 0x2233180";
}
// XP2 pending 0x22c9fe0
void GameCore::Definition::ExcludedDistrict::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22c9fe0: mov    DWORD PTR [rdi+0x14],esi
    0x22c9fe3: ret
    */
    throw "TODO: reconstruct 0x22c9fe0";
}
// XP2 pending 0x21f8400
void GameCore::Definition::ExcludedDistrict::SetDistrictType(const char * districtType) {
    /* XP2 assembly
    0x21f8400: add    rdi,0x18
    0x21f8404: test   rsi,rsi
    0x21f8407: je     21f840e
    0x21f8409: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f840e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f8400";
}
// XP2 pending 0x21f8420
void GameCore::Definition::ExcludedDistrict::SetTraitType(const char * traitType) {
    /* XP2 assembly
    0x21f8420: add    rdi,0x20
    0x21f8424: test   rsi,rsi
    0x21f8427: je     21f842e
    0x21f8429: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f842e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f8420";
}
// XP2 pending 0x2292890
void GameCore::Definition::ExcludedDistrict::SetTraitReference(const GameCore::Definition::Trait * traitReference) {
    /* XP2 assembly
    0x2292890: mov    QWORD PTR [rdi+0x28],rsi
    0x2292894: ret
    */
    throw "TODO: reconstruct 0x2292890";
}
// XP2 pending 0x231bea0
void GameCore::Definition::ExcludedDistrict::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231bea0: ret
    */
    throw "TODO: reconstruct 0x231bea0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ExcludedDistrictCollectionBuilder
// XP2 pending 0x21f8440
GameCore::Definition::ExcludedDistrict * GameCore::Definition::ExcludedDistrictCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f8440: push   r14
    0x21f8442: push   rbx
    0x21f8443: push   rax
    0x21f8444: mov    r14,rdi
    0x21f8447: mov    edi,0x30
    0x21f844c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f8451: mov    rbx,rax
    0x21f8454: xorps  xmm0,xmm0
    0x21f8457: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f845b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f845f: movaps XMMWORD PTR [rbx],xmm0
    0x21f8462: mov    rdi,rbx
    0x21f8465: call   1f793e0 <GameCore::Definition::ExcludedDistrict::ExcludedDistrict()@plt>
    0x21f846a: mov    rax,QWORD PTR [r14]
    0x21f846d: xor    esi,esi
    0x21f846f: mov    rdi,r14
    0x21f8472: call   QWORD PTR [rax+0xf8]
    0x21f8478: mov    rdi,rbx
    0x21f847b: mov    esi,eax
    0x21f847d: call   1e85700 <GameCore::Definition::ExcludedDistrict::SetDatabaseRowId(int)@plt>
    0x21f8482: mov    rax,QWORD PTR [r14]
    0x21f8485: mov    esi,0x1
    0x21f848a: mov    rdi,r14
    0x21f848d: call   QWORD PTR [rax+0xe8]
    0x21f8493: mov    rdi,rbx
    0x21f8496: mov    rsi,rax
    0x21f8499: call   1e96b30 <GameCore::Definition::ExcludedDistrict::SetDistrictType(char const*)@plt>
    0x21f849e: mov    rax,QWORD PTR [r14]
    0x21f84a1: mov    esi,0x2
    0x21f84a6: mov    rdi,r14
    0x21f84a9: call   QWORD PTR [rax+0xe8]
    0x21f84af: mov    rdi,rbx
    0x21f84b2: mov    rsi,rax
    0x21f84b5: call   1edc080 <GameCore::Definition::ExcludedDistrict::SetTraitType(char const*)@plt>
    0x21f84ba: mov    rax,rbx
    0x21f84bd: add    rsp,0x8
    0x21f84c1: pop    rbx
    0x21f84c2: pop    r14
    0x21f84c4: ret
    0x21f84c5: mov    r14,rax
    0x21f84c8: mov    rdi,rbx
    0x21f84cb: call   1e79f60 <operator delete(void*)@plt>
    0x21f84d0: mov    rdi,r14
    0x21f84d3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f8440";
}
// XP2 pending 0x21f84e0
const char * GameCore::Definition::ExcludedDistrictCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f84e0: lea    rax,[rip+0xc424de]        # 2e3a9c5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4da5>
    0x21f84e7: ret
    */
    throw "TODO: reconstruct 0x21f84e0";
}
// XP2 pending 0x21f84f0
const char * GameCore::Definition::ExcludedDistrictCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f84f0: lea    rax,[rip+0xc424f5]        # 2e3a9ec <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4dcc>
    0x21f84f7: ret
    */
    throw "TODO: reconstruct 0x21f84f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ExcludedDistrictTraitReferencePropertyBuilder
// XP2 pending 0x2292850
const char * GameCore::Definition::ExcludedDistrictTraitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2292850: lea    rax,[rip+0xbb96ec]        # 2e4bf43 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x16323>
    0x2292857: ret
    */
    throw "TODO: reconstruct 0x2292850";
}
// XP2 pending 0x2292880
void GameCore::Definition::ExcludedDistrictTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::ExcludedDistrict * excludedDistrict, const GameCore::Definition::Trait * traitReference) {
    /* XP2 assembly
    0x2292880: jmp    1f92420 <GameCore::Definition::ExcludedDistrict::SetTraitReference(GameCore::Definition::Trait const*)@plt>
    */
    throw "TODO: reconstruct 0x2292880";
}
#endif // XP2 scaffold
