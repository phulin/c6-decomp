
#if 0 // XP2 scaffold
// GameCore::Definition::MinorCivBonus
// XP2 pending 0x223ecc0
GameCore::Definition::MinorCivBonus::MinorCivBonus() {
    /* XP2 assembly
    0x223ecc0: push   r15
    0x223ecc2: push   r14
    0x223ecc4: push   rbx
    0x223ecc5: mov    rbx,rdi
    0x223ecc8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223eccd: mov    rax,QWORD PTR [rip+0x18d4de4]        # 3b13ab8 <vtable for GameCore::Definition::MinorCivBonus+0xeda90>
    0x223ecd4: add    rax,0x10
    0x223ecd8: mov    QWORD PTR [rbx],rax
    0x223ecdb: lea    r14,[rbx+0x20]
    0x223ecdf: mov    rdi,r14
    0x223ece2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223ece7: lea    rdi,[rbx+0x28]
    0x223eceb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223ecf0: pop    rbx
    0x223ecf1: pop    r14
    0x223ecf3: pop    r15
    0x223ecf5: ret
    0x223ecf6: mov    r15,rax
    0x223ecf9: mov    rdi,r14
    0x223ecfc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223ed01: jmp    223ed06
    0x223ed03: mov    r15,rax
    0x223ed06: mov    rdi,rbx
    0x223ed09: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223ed0e: mov    rdi,r15
    0x223ed11: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223ecc0";
}
// XP2 pending 0x227df30
GameCore::Definition::MinorCivBonus::~MinorCivBonus() {
    /* XP2 assembly
    0x227df30: push   rbx
    0x227df31: mov    rbx,rdi
    0x227df34: mov    rax,QWORD PTR [rip+0x1895b7d]        # 3b13ab8 <vtable for GameCore::Definition::MinorCivBonus+0xeda90>
    0x227df3b: add    rax,0x10
    0x227df3f: mov    QWORD PTR [rbx],rax
    0x227df42: lea    rdi,[rbx+0x28]
    0x227df46: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227df4b: lea    rdi,[rbx+0x20]
    0x227df4f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227df54: mov    rdi,rbx
    0x227df57: pop    rbx
    0x227df58: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227df30";
}
// XP2 pending 0x227df60
GameCore::Definition::MinorCivBonus::~MinorCivBonus() {
    /* XP2 assembly
    0x227df60: push   rbx
    0x227df61: mov    rbx,rdi
    0x227df64: call   1f46e70 <GameCore::Definition::MinorCivBonus::~MinorCivBonus()@plt>
    0x227df69: mov    rdi,rbx
    0x227df6c: pop    rbx
    0x227df6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227df60";
}
// XP2 pending 0x223ed20
void GameCore::Definition::MinorCivBonus::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x223ed20: mov    DWORD PTR [rdi+0x10],esi
    0x223ed23: ret
    */
    throw "TODO: reconstruct 0x223ed20";
}
// XP2 pending 0x22e5c80
void GameCore::Definition::MinorCivBonus::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22e5c80: mov    DWORD PTR [rdi+0x14],esi
    0x22e5c83: ret
    */
    throw "TODO: reconstruct 0x22e5c80";
}
// XP2 pending 0x2202740
void GameCore::Definition::MinorCivBonus::SetMinorCivBonusType(const char * minorCivBonusType) {
    /* XP2 assembly
    0x2202740: push   r14
    0x2202742: push   rbx
    0x2202743: push   rax
    0x2202744: mov    rbx,rsi
    0x2202747: mov    r14,rdi
    0x220274a: lea    rdi,[r14+0x20]
    0x220274e: test   rbx,rbx
    0x2202751: je     2202765
    0x2202753: mov    rsi,rbx
    0x2202756: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220275b: mov    rdi,rbx
    0x220275e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2202763: jmp    220276c
    0x2202765: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220276a: xor    eax,eax
    0x220276c: mov    DWORD PTR [r14+0x18],eax
    0x2202770: add    rsp,0x8
    0x2202774: pop    rbx
    0x2202775: pop    r14
    0x2202777: ret
    */
    throw "TODO: reconstruct 0x2202740";
}
// XP2 pending 0x295e370
const char * GameCore::Definition::MinorCivBonus::GetName() const {
    /* XP2 assembly
    0x295e370: add    rdi,0x28
    0x295e374: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x295e370";
}
// XP2 pending 0x2202780
void GameCore::Definition::MinorCivBonus::SetName(const char * name) {
    /* XP2 assembly
    0x2202780: add    rdi,0x28
    0x2202784: test   rsi,rsi
    0x2202787: je     220278e
    0x2202789: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220278e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2202780";
}
// XP2 pending 0x231cf00
void GameCore::Definition::MinorCivBonus::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231cf00: push   r14
    0x231cf02: push   rbx
    0x231cf03: push   rax
    0x231cf04: mov    r14,rsi
    0x231cf07: mov    rbx,rdi
    0x231cf0a: call   1ee2de0 <GameCore::Definition::MinorCivBonus::GetTypeName() const@plt>
    0x231cf0f: mov    rdi,rbx
    0x231cf12: mov    rsi,r14
    0x231cf15: mov    rdx,rax
    0x231cf18: add    rsp,0x8
    0x231cf1c: pop    rbx
    0x231cf1d: pop    r14
    0x231cf1f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231cf00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MinorCivBonusCollectionBuilder
// XP2 pending 0x22027a0
GameCore::Definition::MinorCivBonus * GameCore::Definition::MinorCivBonusCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22027a0: push   r14
    0x22027a2: push   rbx
    0x22027a3: push   rax
    0x22027a4: mov    r14,rdi
    0x22027a7: mov    edi,0x30
    0x22027ac: call   1e72570 <operator new(unsigned long)@plt>
    0x22027b1: mov    rbx,rax
    0x22027b4: xorps  xmm0,xmm0
    0x22027b7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22027bb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22027bf: movaps XMMWORD PTR [rbx],xmm0
    0x22027c2: mov    rdi,rbx
    0x22027c5: call   1eb66c0 <GameCore::Definition::MinorCivBonus::MinorCivBonus()@plt>
    0x22027ca: mov    rax,QWORD PTR [r14]
    0x22027cd: xor    esi,esi
    0x22027cf: mov    rdi,r14
    0x22027d2: call   QWORD PTR [rax+0xf8]
    0x22027d8: mov    rdi,rbx
    0x22027db: mov    esi,eax
    0x22027dd: call   1f152d0 <GameCore::Definition::MinorCivBonus::SetDatabaseRowId(int)@plt>
    0x22027e2: mov    rax,QWORD PTR [r14]
    0x22027e5: mov    esi,0x1
    0x22027ea: mov    rdi,r14
    0x22027ed: call   QWORD PTR [rax+0xe8]
    0x22027f3: mov    rdi,rbx
    0x22027f6: mov    rsi,rax
    0x22027f9: call   1f297b0 <GameCore::Definition::MinorCivBonus::SetMinorCivBonusType(char const*)@plt>
    0x22027fe: mov    rax,QWORD PTR [r14]
    0x2202801: mov    esi,0x2
    0x2202806: mov    rdi,r14
    0x2202809: call   QWORD PTR [rax+0xe8]
    0x220280f: mov    rdi,rbx
    0x2202812: mov    rsi,rax
    0x2202815: call   1f2d9d0 <GameCore::Definition::MinorCivBonus::SetName(char const*)@plt>
    0x220281a: mov    rax,rbx
    0x220281d: add    rsp,0x8
    0x2202821: pop    rbx
    0x2202822: pop    r14
    0x2202824: ret
    0x2202825: mov    r14,rax
    0x2202828: mov    rdi,rbx
    0x220282b: call   1e79f60 <operator delete(void*)@plt>
    0x2202830: mov    rdi,r14
    0x2202833: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22027a0";
}
// XP2 pending 0x2202840
const char * GameCore::Definition::MinorCivBonusCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2202840: lea    rax,[rip+0xc3b7f8]        # 2e3e03f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x841f>
    0x2202847: ret
    */
    throw "TODO: reconstruct 0x2202840";
}
// XP2 pending 0x2202850
const char * GameCore::Definition::MinorCivBonusCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2202850: lea    rax,[rip+0xc3b80d]        # 2e3e064 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8444>
    0x2202857: ret
    */
    throw "TODO: reconstruct 0x2202850";
}
#endif // XP2 scaffold
