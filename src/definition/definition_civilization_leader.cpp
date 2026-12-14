
#if 0 // XP2 scaffold
// GameCore::Definition::CivilizationLeader
// XP2 pending 0x222a4b0
GameCore::Definition::CivilizationLeader::CivilizationLeader() {
    /* XP2 assembly
    0x222a4b0: push   r15
    0x222a4b2: push   r14
    0x222a4b4: push   r12
    0x222a4b6: push   rbx
    0x222a4b7: push   rax
    0x222a4b8: mov    rbx,rdi
    0x222a4bb: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222a4c0: mov    rax,QWORD PTR [rip+0x18e80e1]        # 3b125a8 <vtable for GameCore::Definition::CivilizationLeader+0xee480>
    0x222a4c7: add    rax,0x10
    0x222a4cb: mov    QWORD PTR [rbx],rax
    0x222a4ce: lea    r14,[rbx+0x18]
    0x222a4d2: mov    rdi,r14
    0x222a4d5: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222a4da: lea    r12,[rbx+0x20]
    0x222a4de: mov    rdi,r12
    0x222a4e1: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222a4e6: lea    rdi,[rbx+0x28]
    0x222a4ea: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222a4ef: add    rsp,0x8
    0x222a4f3: pop    rbx
    0x222a4f4: pop    r12
    0x222a4f6: pop    r14
    0x222a4f8: pop    r15
    0x222a4fa: ret
    0x222a4fb: mov    r15,rax
    0x222a4fe: mov    rdi,r12
    0x222a501: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222a506: jmp    222a50b
    0x222a508: mov    r15,rax
    0x222a50b: mov    rdi,r14
    0x222a50e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222a513: jmp    222a518
    0x222a515: mov    r15,rax
    0x222a518: mov    rdi,rbx
    0x222a51b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222a520: mov    rdi,r15
    0x222a523: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222a4b0";
}
// XP2 pending 0x227a000
GameCore::Definition::CivilizationLeader::~CivilizationLeader() {
    /* XP2 assembly
    0x227a000: push   rbx
    0x227a001: mov    rbx,rdi
    0x227a004: mov    rax,QWORD PTR [rip+0x189859d]        # 3b125a8 <vtable for GameCore::Definition::CivilizationLeader+0xee480>
    0x227a00b: add    rax,0x10
    0x227a00f: mov    QWORD PTR [rbx],rax
    0x227a012: lea    rdi,[rbx+0x28]
    0x227a016: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a01b: lea    rdi,[rbx+0x20]
    0x227a01f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a024: lea    rdi,[rbx+0x18]
    0x227a028: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a02d: mov    rdi,rbx
    0x227a030: pop    rbx
    0x227a031: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227a000";
}
// XP2 pending 0x227a040
GameCore::Definition::CivilizationLeader::~CivilizationLeader() {
    /* XP2 assembly
    0x227a040: push   rbx
    0x227a041: mov    rbx,rdi
    0x227a044: call   1f49a10 <GameCore::Definition::CivilizationLeader::~CivilizationLeader()@plt>
    0x227a049: mov    rdi,rbx
    0x227a04c: pop    rbx
    0x227a04d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227a040";
}
// XP2 pending 0x222a530
void GameCore::Definition::CivilizationLeader::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x222a530: mov    DWORD PTR [rdi+0x10],esi
    0x222a533: ret
    */
    throw "TODO: reconstruct 0x222a530";
}
// XP2 pending 0x22b8000
void GameCore::Definition::CivilizationLeader::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22b8000: mov    DWORD PTR [rdi+0x14],esi
    0x22b8003: ret
    */
    throw "TODO: reconstruct 0x22b8000";
}
// XP2 pending 0x21efdd0
void GameCore::Definition::CivilizationLeader::SetCapitalName(const char * capitalName) {
    /* XP2 assembly
    0x21efdd0: add    rdi,0x18
    0x21efdd4: test   rsi,rsi
    0x21efdd7: je     21efdde
    0x21efdd9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21efdde: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21efdd0";
}
// XP2 pending 0x21efdf0
void GameCore::Definition::CivilizationLeader::SetCivilizationType(const char * civilizationType) {
    /* XP2 assembly
    0x21efdf0: add    rdi,0x20
    0x21efdf4: test   rsi,rsi
    0x21efdf7: je     21efdfe
    0x21efdf9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21efdfe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21efdf0";
}
// XP2 pending 0x21efe10
void GameCore::Definition::CivilizationLeader::SetLeaderType(const char * leaderType) {
    /* XP2 assembly
    0x21efe10: add    rdi,0x28
    0x21efe14: test   rsi,rsi
    0x21efe17: je     21efe1e
    0x21efe19: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21efe1e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21efe10";
}
// XP2 pending 0x231b3c0
void GameCore::Definition::CivilizationLeader::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b3c0: ret
    */
    throw "TODO: reconstruct 0x231b3c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivilizationLeaderCollectionBuilder
// XP2 pending 0x21efe30
GameCore::Definition::CivilizationLeader * GameCore::Definition::CivilizationLeaderCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21efe30: push   r14
    0x21efe32: push   rbx
    0x21efe33: push   rax
    0x21efe34: mov    r14,rdi
    0x21efe37: mov    edi,0x30
    0x21efe3c: call   1e72570 <operator new(unsigned long)@plt>
    0x21efe41: mov    rbx,rax
    0x21efe44: xorps  xmm0,xmm0
    0x21efe47: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21efe4b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21efe4f: movaps XMMWORD PTR [rbx],xmm0
    0x21efe52: mov    rdi,rbx
    0x21efe55: call   1f9c820 <GameCore::Definition::CivilizationLeader::CivilizationLeader()@plt>
    0x21efe5a: mov    rax,QWORD PTR [r14]
    0x21efe5d: xor    esi,esi
    0x21efe5f: mov    rdi,r14
    0x21efe62: call   QWORD PTR [rax+0xf8]
    0x21efe68: mov    rdi,rbx
    0x21efe6b: mov    esi,eax
    0x21efe6d: call   1f53f50 <GameCore::Definition::CivilizationLeader::SetDatabaseRowId(int)@plt>
    0x21efe72: mov    rax,QWORD PTR [r14]
    0x21efe75: mov    esi,0x1
    0x21efe7a: mov    rdi,r14
    0x21efe7d: call   QWORD PTR [rax+0xe8]
    0x21efe83: mov    rdi,rbx
    0x21efe86: mov    rsi,rax
    0x21efe89: call   1e91890 <GameCore::Definition::CivilizationLeader::SetCapitalName(char const*)@plt>
    0x21efe8e: mov    rax,QWORD PTR [r14]
    0x21efe91: mov    esi,0x2
    0x21efe96: mov    rdi,r14
    0x21efe99: call   QWORD PTR [rax+0xe8]
    0x21efe9f: mov    rdi,rbx
    0x21efea2: mov    rsi,rax
    0x21efea5: call   1f3f030 <GameCore::Definition::CivilizationLeader::SetCivilizationType(char const*)@plt>
    0x21efeaa: mov    rax,QWORD PTR [r14]
    0x21efead: mov    esi,0x3
    0x21efeb2: mov    rdi,r14
    0x21efeb5: call   QWORD PTR [rax+0xe8]
    0x21efebb: mov    rdi,rbx
    0x21efebe: mov    rsi,rax
    0x21efec1: call   1e364b0 <GameCore::Definition::CivilizationLeader::SetLeaderType(char const*)@plt>
    0x21efec6: mov    rax,rbx
    0x21efec9: add    rsp,0x8
    0x21efecd: pop    rbx
    0x21efece: pop    r14
    0x21efed0: ret
    0x21efed1: mov    r14,rax
    0x21efed4: mov    rdi,rbx
    0x21efed7: call   1e79f60 <operator delete(void*)@plt>
    0x21efedc: mov    rdi,r14
    0x21efedf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21efe30";
}
// XP2 pending 0x21efef0
const char * GameCore::Definition::CivilizationLeaderCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21efef0: lea    rax,[rip+0xc482ef]        # 2e381e6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x25c6>
    0x21efef7: ret
    */
    throw "TODO: reconstruct 0x21efef0";
}
// XP2 pending 0x21eff00
const char * GameCore::Definition::CivilizationLeaderCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21eff00: lea    rax,[rip+0xc48308]        # 2e3820f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x25ef>
    0x21eff07: ret
    */
    throw "TODO: reconstruct 0x21eff00";
}
#endif // XP2 scaffold
