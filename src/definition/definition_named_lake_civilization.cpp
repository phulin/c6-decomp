
#if 0 // XP2 scaffold
// GameCore::Definition::NamedLakeCivilization
// XP2 pending 0x223fea0
GameCore::Definition::NamedLakeCivilization::NamedLakeCivilization() {
    /* XP2 assembly
    0x223fea0: push   r15
    0x223fea2: push   r14
    0x223fea4: push   rbx
    0x223fea5: mov    rbx,rdi
    0x223fea8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223fead: mov    rax,QWORD PTR [rip+0x18d7fbc]        # 3b17e70 <vtable for GameCore::Definition::NamedLakeCivilization+0xf1b88>
    0x223feb4: add    rax,0x10
    0x223feb8: mov    QWORD PTR [rbx],rax
    0x223febb: lea    r14,[rbx+0x18]
    0x223febf: mov    rdi,r14
    0x223fec2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223fec7: lea    rdi,[rbx+0x20]
    0x223fecb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223fed0: pop    rbx
    0x223fed1: pop    r14
    0x223fed3: pop    r15
    0x223fed5: ret
    0x223fed6: mov    r15,rax
    0x223fed9: mov    rdi,r14
    0x223fedc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223fee1: jmp    223fee6
    0x223fee3: mov    r15,rax
    0x223fee6: mov    rdi,rbx
    0x223fee9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223feee: mov    rdi,r15
    0x223fef1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223fea0";
}
// XP2 pending 0x227e330
GameCore::Definition::NamedLakeCivilization::~NamedLakeCivilization() {
    /* XP2 assembly
    0x227e330: push   rbx
    0x227e331: mov    rbx,rdi
    0x227e334: mov    rax,QWORD PTR [rip+0x1899b35]        # 3b17e70 <vtable for GameCore::Definition::NamedLakeCivilization+0xf1b88>
    0x227e33b: add    rax,0x10
    0x227e33f: mov    QWORD PTR [rbx],rax
    0x227e342: lea    rdi,[rbx+0x20]
    0x227e346: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e34b: lea    rdi,[rbx+0x18]
    0x227e34f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e354: mov    rdi,rbx
    0x227e357: pop    rbx
    0x227e358: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227e330";
}
// XP2 pending 0x227e360
GameCore::Definition::NamedLakeCivilization::~NamedLakeCivilization() {
    /* XP2 assembly
    0x227e360: push   rbx
    0x227e361: mov    rbx,rdi
    0x227e364: call   1e563a0 <GameCore::Definition::NamedLakeCivilization::~NamedLakeCivilization()@plt>
    0x227e369: mov    rdi,rbx
    0x227e36c: pop    rbx
    0x227e36d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227e360";
}
// XP2 pending 0x229a090
int32 GameCore::Definition::NamedLakeCivilization::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229a090: mov    eax,DWORD PTR [rdi+0x10]
    0x229a093: ret
    */
    throw "TODO: reconstruct 0x229a090";
}
// XP2 pending 0x223ff00
void GameCore::Definition::NamedLakeCivilization::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x223ff00: mov    DWORD PTR [rdi+0x10],esi
    0x223ff03: ret
    */
    throw "TODO: reconstruct 0x223ff00";
}
// XP2 pending 0x22ea190
void GameCore::Definition::NamedLakeCivilization::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22ea190: mov    DWORD PTR [rdi+0x14],esi
    0x22ea193: ret
    */
    throw "TODO: reconstruct 0x22ea190";
}
// XP2 pending 0x2203ad0
void GameCore::Definition::NamedLakeCivilization::SetCivilizationType(const char * civilizationType) {
    /* XP2 assembly
    0x2203ad0: add    rdi,0x18
    0x2203ad4: test   rsi,rsi
    0x2203ad7: je     2203ade
    0x2203ad9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2203ade: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2203ad0";
}
// XP2 pending 0x2203af0
void GameCore::Definition::NamedLakeCivilization::SetNamedLakeType(const char * namedLakeType) {
    /* XP2 assembly
    0x2203af0: add    rdi,0x20
    0x2203af4: test   rsi,rsi
    0x2203af7: je     2203afe
    0x2203af9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2203afe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2203af0";
}
// XP2 pending 0x229a100
void GameCore::Definition::NamedLakeCivilization::SetNamedLakeReference(const GameCore::Definition::NamedLake * namedLakeReference) {
    /* XP2 assembly
    0x229a100: mov    QWORD PTR [rdi+0x28],rsi
    0x229a104: ret
    */
    throw "TODO: reconstruct 0x229a100";
}
// XP2 pending 0x231d180
void GameCore::Definition::NamedLakeCivilization::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d180: ret
    */
    throw "TODO: reconstruct 0x231d180";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedLakeCivilizationCollectionBuilder
// XP2 pending 0x2203b10
GameCore::Definition::NamedLakeCivilization * GameCore::Definition::NamedLakeCivilizationCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2203b10: push   r14
    0x2203b12: push   rbx
    0x2203b13: push   rax
    0x2203b14: mov    r14,rdi
    0x2203b17: mov    edi,0x30
    0x2203b1c: call   1e72570 <operator new(unsigned long)@plt>
    0x2203b21: mov    rbx,rax
    0x2203b24: xorps  xmm0,xmm0
    0x2203b27: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2203b2b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2203b2f: movaps XMMWORD PTR [rbx],xmm0
    0x2203b32: mov    rdi,rbx
    0x2203b35: call   1f8a4d0 <GameCore::Definition::NamedLakeCivilization::NamedLakeCivilization()@plt>
    0x2203b3a: mov    rax,QWORD PTR [r14]
    0x2203b3d: xor    esi,esi
    0x2203b3f: mov    rdi,r14
    0x2203b42: call   QWORD PTR [rax+0xf8]
    0x2203b48: mov    rdi,rbx
    0x2203b4b: mov    esi,eax
    0x2203b4d: call   1e52150 <GameCore::Definition::NamedLakeCivilization::SetDatabaseRowId(int)@plt>
    0x2203b52: mov    rax,QWORD PTR [r14]
    0x2203b55: mov    esi,0x1
    0x2203b5a: mov    rdi,r14
    0x2203b5d: call   QWORD PTR [rax+0xe8]
    0x2203b63: mov    rdi,rbx
    0x2203b66: mov    rsi,rax
    0x2203b69: call   1f20750 <GameCore::Definition::NamedLakeCivilization::SetCivilizationType(char const*)@plt>
    0x2203b6e: mov    rax,QWORD PTR [r14]
    0x2203b71: mov    esi,0x2
    0x2203b76: mov    rdi,r14
    0x2203b79: call   QWORD PTR [rax+0xe8]
    0x2203b7f: mov    rdi,rbx
    0x2203b82: mov    rsi,rax
    0x2203b85: call   1e5ae50 <GameCore::Definition::NamedLakeCivilization::SetNamedLakeType(char const*)@plt>
    0x2203b8a: mov    rax,rbx
    0x2203b8d: add    rsp,0x8
    0x2203b91: pop    rbx
    0x2203b92: pop    r14
    0x2203b94: ret
    0x2203b95: mov    r14,rax
    0x2203b98: mov    rdi,rbx
    0x2203b9b: call   1e79f60 <operator delete(void*)@plt>
    0x2203ba0: mov    rdi,r14
    0x2203ba3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2203b10";
}
// XP2 pending 0x2203bb0
const char * GameCore::Definition::NamedLakeCivilizationCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2203bb0: lea    rax,[rip+0xc3aa6e]        # 2e3e625 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8a05>
    0x2203bb7: ret
    */
    throw "TODO: reconstruct 0x2203bb0";
}
// XP2 pending 0x2203bc0
const char * GameCore::Definition::NamedLakeCivilizationCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2203bc0: lea    rax,[rip+0xc3aa8a]        # 2e3e651 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8a31>
    0x2203bc7: ret
    */
    throw "TODO: reconstruct 0x2203bc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedLakeCivilizationNamedLakeReferencePropertyBuilder
// XP2 pending 0x229a060
const char * GameCore::Definition::NamedLakeCivilizationNamedLakeReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229a060: lea    rax,[rip+0xbb7781]        # 2e517e8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1bbc8>
    0x229a067: ret
    */
    throw "TODO: reconstruct 0x229a060";
}
// XP2 pending 0x229a0f0
void GameCore::Definition::NamedLakeCivilizationNamedLakeReferencePropertyBuilder::AssignProperty(GameCore::Definition::NamedLakeCivilization * namedLakeCivilization, const GameCore::Definition::NamedLake * namedLakeReference) {
    /* XP2 assembly
    0x229a0f0: jmp    1e51300 <GameCore::Definition::NamedLakeCivilization::SetNamedLakeReference(GameCore::Definition::NamedLake const*)@plt>
    */
    throw "TODO: reconstruct 0x229a0f0";
}
#endif // XP2 scaffold
