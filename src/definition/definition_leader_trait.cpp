
#if 0 // XP2 scaffold
// GameCore::Definition::LeaderTrait
// XP2 pending 0x223e040
GameCore::Definition::LeaderTrait::LeaderTrait() {
    /* XP2 assembly
    0x223e040: push   r15
    0x223e042: push   r14
    0x223e044: push   rbx
    0x223e045: mov    rbx,rdi
    0x223e048: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223e04d: mov    rax,QWORD PTR [rip+0x18ce06c]        # 3b0c0c0 <vtable for GameCore::Definition::LeaderTrait+0xe6298>
    0x223e054: add    rax,0x10
    0x223e058: mov    QWORD PTR [rbx],rax
    0x223e05b: lea    r14,[rbx+0x18]
    0x223e05f: mov    rdi,r14
    0x223e062: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223e067: lea    rdi,[rbx+0x20]
    0x223e06b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223e070: pop    rbx
    0x223e071: pop    r14
    0x223e073: pop    r15
    0x223e075: ret
    0x223e076: mov    r15,rax
    0x223e079: mov    rdi,r14
    0x223e07c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223e081: jmp    223e086
    0x223e083: mov    r15,rax
    0x223e086: mov    rdi,rbx
    0x223e089: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223e08e: mov    rdi,r15
    0x223e091: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223e040";
}
// XP2 pending 0x227dc30
GameCore::Definition::LeaderTrait::~LeaderTrait() {
    /* XP2 assembly
    0x227dc30: push   rbx
    0x227dc31: mov    rbx,rdi
    0x227dc34: mov    rax,QWORD PTR [rip+0x188e485]        # 3b0c0c0 <vtable for GameCore::Definition::LeaderTrait+0xe6298>
    0x227dc3b: add    rax,0x10
    0x227dc3f: mov    QWORD PTR [rbx],rax
    0x227dc42: lea    rdi,[rbx+0x20]
    0x227dc46: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227dc4b: lea    rdi,[rbx+0x18]
    0x227dc4f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227dc54: mov    rdi,rbx
    0x227dc57: pop    rbx
    0x227dc58: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227dc30";
}
// XP2 pending 0x227dc60
GameCore::Definition::LeaderTrait::~LeaderTrait() {
    /* XP2 assembly
    0x227dc60: push   rbx
    0x227dc61: mov    rbx,rdi
    0x227dc64: call   1faac80 <GameCore::Definition::LeaderTrait::~LeaderTrait()@plt>
    0x227dc69: mov    rdi,rbx
    0x227dc6c: pop    rbx
    0x227dc6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227dc60";
}
// XP2 pending 0x223e0a0
void GameCore::Definition::LeaderTrait::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x223e0a0: mov    DWORD PTR [rdi+0x10],esi
    0x223e0a3: ret
    */
    throw "TODO: reconstruct 0x223e0a0";
}
// XP2 pending 0x22e32a0
void GameCore::Definition::LeaderTrait::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22e32a0: mov    DWORD PTR [rdi+0x14],esi
    0x22e32a3: ret
    */
    throw "TODO: reconstruct 0x22e32a0";
}
// XP2 pending 0x22016b0
void GameCore::Definition::LeaderTrait::SetLeaderType(const char * leaderType) {
    /* XP2 assembly
    0x22016b0: add    rdi,0x18
    0x22016b4: test   rsi,rsi
    0x22016b7: je     22016be
    0x22016b9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22016be: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x22016b0";
}
// XP2 pending 0x22016d0
void GameCore::Definition::LeaderTrait::SetTraitType(const char * traitType) {
    /* XP2 assembly
    0x22016d0: add    rdi,0x20
    0x22016d4: test   rsi,rsi
    0x22016d7: je     22016de
    0x22016d9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22016de: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x22016d0";
}
// XP2 pending 0x231cd50
void GameCore::Definition::LeaderTrait::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231cd50: ret
    */
    throw "TODO: reconstruct 0x231cd50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::LeaderTraitCollectionBuilder
// XP2 pending 0x22016f0
GameCore::Definition::LeaderTrait * GameCore::Definition::LeaderTraitCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22016f0: push   r14
    0x22016f2: push   rbx
    0x22016f3: push   rax
    0x22016f4: mov    r14,rdi
    0x22016f7: mov    edi,0x28
    0x22016fc: call   1e72570 <operator new(unsigned long)@plt>
    0x2201701: mov    rbx,rax
    0x2201704: xorps  xmm0,xmm0
    0x2201707: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220170b: movaps XMMWORD PTR [rbx],xmm0
    0x220170e: mov    QWORD PTR [rbx+0x20],0x0
    0x2201716: mov    rdi,rbx
    0x2201719: call   1f8e910 <GameCore::Definition::LeaderTrait::LeaderTrait()@plt>
    0x220171e: mov    rax,QWORD PTR [r14]
    0x2201721: xor    esi,esi
    0x2201723: mov    rdi,r14
    0x2201726: call   QWORD PTR [rax+0xf8]
    0x220172c: mov    rdi,rbx
    0x220172f: mov    esi,eax
    0x2201731: call   1f56210 <GameCore::Definition::LeaderTrait::SetDatabaseRowId(int)@plt>
    0x2201736: mov    rax,QWORD PTR [r14]
    0x2201739: mov    esi,0x1
    0x220173e: mov    rdi,r14
    0x2201741: call   QWORD PTR [rax+0xe8]
    0x2201747: mov    rdi,rbx
    0x220174a: mov    rsi,rax
    0x220174d: call   1f17080 <GameCore::Definition::LeaderTrait::SetLeaderType(char const*)@plt>
    0x2201752: mov    rax,QWORD PTR [r14]
    0x2201755: mov    esi,0x2
    0x220175a: mov    rdi,r14
    0x220175d: call   QWORD PTR [rax+0xe8]
    0x2201763: mov    rdi,rbx
    0x2201766: mov    rsi,rax
    0x2201769: call   1eefab0 <GameCore::Definition::LeaderTrait::SetTraitType(char const*)@plt>
    0x220176e: mov    rax,rbx
    0x2201771: add    rsp,0x8
    0x2201775: pop    rbx
    0x2201776: pop    r14
    0x2201778: ret
    0x2201779: mov    r14,rax
    0x220177c: mov    rdi,rbx
    0x220177f: call   1e79f60 <operator delete(void*)@plt>
    0x2201784: mov    rdi,r14
    0x2201787: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22016f0";
}
// XP2 pending 0x2201790
const char * GameCore::Definition::LeaderTraitCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2201790: lea    rax,[rip+0xc3c2ac]        # 2e3da43 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7e23>
    0x2201797: ret
    */
    throw "TODO: reconstruct 0x2201790";
}
// XP2 pending 0x22017a0
const char * GameCore::Definition::LeaderTraitCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22017a0: lea    rax,[rip+0xc3c2be]        # 2e3da65 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7e45>
    0x22017a7: ret
    */
    throw "TODO: reconstruct 0x22017a0";
}
#endif // XP2 scaffold
