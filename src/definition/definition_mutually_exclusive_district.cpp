
#if 0 // XP2 scaffold
// GameCore::Definition::MutuallyExclusiveDistrict
// XP2 pending 0x223f760
GameCore::Definition::MutuallyExclusiveDistrict::MutuallyExclusiveDistrict() {
    /* XP2 assembly
    0x223f760: push   r15
    0x223f762: push   r14
    0x223f764: push   rbx
    0x223f765: mov    rbx,rdi
    0x223f768: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223f76d: mov    rax,QWORD PTR [rip+0x18d5cdc]        # 3b15450 <vtable for GameCore::Definition::MutuallyExclusiveDistrict+0xef268>
    0x223f774: add    rax,0x10
    0x223f778: mov    QWORD PTR [rbx],rax
    0x223f77b: lea    r14,[rbx+0x18]
    0x223f77f: mov    rdi,r14
    0x223f782: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223f787: lea    rdi,[rbx+0x20]
    0x223f78b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223f790: pop    rbx
    0x223f791: pop    r14
    0x223f793: pop    r15
    0x223f795: ret
    0x223f796: mov    r15,rax
    0x223f799: mov    rdi,r14
    0x223f79c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223f7a1: jmp    223f7a6
    0x223f7a3: mov    r15,rax
    0x223f7a6: mov    rdi,rbx
    0x223f7a9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223f7ae: mov    rdi,r15
    0x223f7b1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223f760";
}
// XP2 pending 0x227e1d0
GameCore::Definition::MutuallyExclusiveDistrict::~MutuallyExclusiveDistrict() {
    /* XP2 assembly
    0x227e1d0: push   rbx
    0x227e1d1: mov    rbx,rdi
    0x227e1d4: mov    rax,QWORD PTR [rip+0x1897275]        # 3b15450 <vtable for GameCore::Definition::MutuallyExclusiveDistrict+0xef268>
    0x227e1db: add    rax,0x10
    0x227e1df: mov    QWORD PTR [rbx],rax
    0x227e1e2: lea    rdi,[rbx+0x20]
    0x227e1e6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e1eb: lea    rdi,[rbx+0x18]
    0x227e1ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e1f4: mov    rdi,rbx
    0x227e1f7: pop    rbx
    0x227e1f8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227e1d0";
}
// XP2 pending 0x227e200
GameCore::Definition::MutuallyExclusiveDistrict::~MutuallyExclusiveDistrict() {
    /* XP2 assembly
    0x227e200: push   rbx
    0x227e201: mov    rbx,rdi
    0x227e204: call   1eb8a30 <GameCore::Definition::MutuallyExclusiveDistrict::~MutuallyExclusiveDistrict()@plt>
    0x227e209: mov    rdi,rbx
    0x227e20c: pop    rbx
    0x227e20d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227e200";
}
// XP2 pending 0x228eb40
int32 GameCore::Definition::MutuallyExclusiveDistrict::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228eb40: mov    eax,DWORD PTR [rdi+0x10]
    0x228eb43: ret
    */
    throw "TODO: reconstruct 0x228eb40";
}
// XP2 pending 0x223f7c0
void GameCore::Definition::MutuallyExclusiveDistrict::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x223f7c0: mov    DWORD PTR [rdi+0x10],esi
    0x223f7c3: ret
    */
    throw "TODO: reconstruct 0x223f7c0";
}
// XP2 pending 0x22e8b30
void GameCore::Definition::MutuallyExclusiveDistrict::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22e8b30: mov    DWORD PTR [rdi+0x14],esi
    0x22e8b33: ret
    */
    throw "TODO: reconstruct 0x22e8b30";
}
// XP2 pending 0x2203620
void GameCore::Definition::MutuallyExclusiveDistrict::SetDistrict(const char * district) {
    /* XP2 assembly
    0x2203620: add    rdi,0x18
    0x2203624: test   rsi,rsi
    0x2203627: je     220362e
    0x2203629: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220362e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2203620";
}
// XP2 pending 0x2203640
void GameCore::Definition::MutuallyExclusiveDistrict::SetMutuallyExclusiveDistrict(const char * mutuallyExclusiveDistrict) {
    /* XP2 assembly
    0x2203640: add    rdi,0x20
    0x2203644: test   rsi,rsi
    0x2203647: je     220364e
    0x2203649: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220364e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2203640";
}
// XP2 pending 0x2299eb0
void GameCore::Definition::MutuallyExclusiveDistrict::SetDistrictReference(const GameCore::Definition::District * districtReference) {
    /* XP2 assembly
    0x2299eb0: mov    QWORD PTR [rdi+0x28],rsi
    0x2299eb4: ret
    */
    throw "TODO: reconstruct 0x2299eb0";
}
// XP2 pending 0x2299ee0
void GameCore::Definition::MutuallyExclusiveDistrict::SetMutuallyExclusiveDistrictReference(const GameCore::Definition::District * mutuallyExclusiveDistrictReference) {
    /* XP2 assembly
    0x2299ee0: mov    QWORD PTR [rdi+0x30],rsi
    0x2299ee4: ret
    */
    throw "TODO: reconstruct 0x2299ee0";
}
// XP2 pending 0x231d0e0
void GameCore::Definition::MutuallyExclusiveDistrict::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d0e0: ret
    */
    throw "TODO: reconstruct 0x231d0e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MutuallyExclusiveDistrictCollectionBuilder
// XP2 pending 0x2203660
GameCore::Definition::MutuallyExclusiveDistrict * GameCore::Definition::MutuallyExclusiveDistrictCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2203660: push   r14
    0x2203662: push   rbx
    0x2203663: push   rax
    0x2203664: mov    r14,rdi
    0x2203667: mov    edi,0x38
    0x220366c: call   1e72570 <operator new(unsigned long)@plt>
    0x2203671: mov    rbx,rax
    0x2203674: xorps  xmm0,xmm0
    0x2203677: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220367b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220367f: movaps XMMWORD PTR [rbx],xmm0
    0x2203682: mov    QWORD PTR [rbx+0x30],0x0
    0x220368a: mov    rdi,rbx
    0x220368d: call   1f8bf60 <GameCore::Definition::MutuallyExclusiveDistrict::MutuallyExclusiveDistrict()@plt>
    0x2203692: mov    rax,QWORD PTR [r14]
    0x2203695: xor    esi,esi
    0x2203697: mov    rdi,r14
    0x220369a: call   QWORD PTR [rax+0xf8]
    0x22036a0: mov    rdi,rbx
    0x22036a3: mov    esi,eax
    0x22036a5: call   1e93840 <GameCore::Definition::MutuallyExclusiveDistrict::SetDatabaseRowId(int)@plt>
    0x22036aa: mov    rax,QWORD PTR [r14]
    0x22036ad: mov    esi,0x1
    0x22036b2: mov    rdi,r14
    0x22036b5: call   QWORD PTR [rax+0xe8]
    0x22036bb: mov    rdi,rbx
    0x22036be: mov    rsi,rax
    0x22036c1: call   1f456b0 <GameCore::Definition::MutuallyExclusiveDistrict::SetDistrict(char const*)@plt>
    0x22036c6: mov    rax,QWORD PTR [r14]
    0x22036c9: mov    esi,0x2
    0x22036ce: mov    rdi,r14
    0x22036d1: call   QWORD PTR [rax+0xe8]
    0x22036d7: mov    rdi,rbx
    0x22036da: mov    rsi,rax
    0x22036dd: call   1f65e90 <GameCore::Definition::MutuallyExclusiveDistrict::SetMutuallyExclusiveDistrict(char const*)@plt>
    0x22036e2: mov    rax,rbx
    0x22036e5: add    rsp,0x8
    0x22036e9: pop    rbx
    0x22036ea: pop    r14
    0x22036ec: ret
    0x22036ed: mov    r14,rax
    0x22036f0: mov    rdi,rbx
    0x22036f3: call   1e79f60 <operator delete(void*)@plt>
    0x22036f8: mov    rdi,r14
    0x22036fb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2203660";
}
// XP2 pending 0x2203700
const char * GameCore::Definition::MutuallyExclusiveDistrictCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2203700: lea    rax,[rip+0xc3ad3a]        # 2e3e441 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8821>
    0x2203707: ret
    */
    throw "TODO: reconstruct 0x2203700";
}
// XP2 pending 0x2203710
const char * GameCore::Definition::MutuallyExclusiveDistrictCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2203710: lea    rax,[rip+0xc3ad5a]        # 2e3e471 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8851>
    0x2203717: ret
    */
    throw "TODO: reconstruct 0x2203710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MutuallyExclusiveDistrictDistrictReferencePropertyBuilder
// XP2 pending 0x2299e70
const char * GameCore::Definition::MutuallyExclusiveDistrictDistrictReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2299e70: lea    rax,[rip+0xbb7590]        # 2e51407 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1b7e7>
    0x2299e77: ret
    */
    throw "TODO: reconstruct 0x2299e70";
}
// XP2 pending 0x2299ea0
void GameCore::Definition::MutuallyExclusiveDistrictDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::MutuallyExclusiveDistrict * mutuallyExclusiveDistrict, const GameCore::Definition::District * districtReference) {
    /* XP2 assembly
    0x2299ea0: jmp    1f2fe60 <GameCore::Definition::MutuallyExclusiveDistrict::SetDistrictReference(GameCore::Definition::District const*)@plt>
    */
    throw "TODO: reconstruct 0x2299ea0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder
// XP2 pending 0x2299ec0
const char * GameCore::Definition::MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2299ec0: lea    rax,[rip+0xbb75e3]        # 2e514aa <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1b88a>
    0x2299ec7: ret
    */
    throw "TODO: reconstruct 0x2299ec0";
}
// XP2 pending 0x2299ed0
void GameCore::Definition::MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::MutuallyExclusiveDistrict * mutuallyExclusiveDistrict, const GameCore::Definition::District * mutuallyExclusiveDistrictReference) {
    /* XP2 assembly
    0x2299ed0: jmp    1e3d1e0 <GameCore::Definition::MutuallyExclusiveDistrict::SetMutuallyExclusiveDistrictReference(GameCore::Definition::District const*)@plt>
    */
    throw "TODO: reconstruct 0x2299ed0";
}
#endif // XP2 scaffold
