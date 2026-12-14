
#if 0 // XP2 scaffold
// GameCore::Definition::UnitAbilityModifier
// XP2 pending 0x2275410
GameCore::Definition::UnitAbilityModifier::UnitAbilityModifier() {
    /* XP2 assembly
    0x2275410: push   r15
    0x2275412: push   r14
    0x2275414: push   rbx
    0x2275415: mov    rbx,rdi
    0x2275418: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x227541d: mov    rax,QWORD PTR [rip+0x18a6fdc]        # 3b1c400 <vtable for GameCore::Definition::UnitAbilityModifier+0xf4598>
    0x2275424: add    rax,0x10
    0x2275428: mov    QWORD PTR [rbx],rax
    0x227542b: lea    r14,[rbx+0x18]
    0x227542f: mov    rdi,r14
    0x2275432: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2275437: lea    rdi,[rbx+0x20]
    0x227543b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2275440: pop    rbx
    0x2275441: pop    r14
    0x2275443: pop    r15
    0x2275445: ret
    0x2275446: mov    r15,rax
    0x2275449: mov    rdi,r14
    0x227544c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2275451: jmp    2275456
    0x2275453: mov    r15,rax
    0x2275456: mov    rdi,rbx
    0x2275459: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x227545e: mov    rdi,r15
    0x2275461: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2275410";
}
// XP2 pending 0x22814e0
GameCore::Definition::UnitAbilityModifier::~UnitAbilityModifier() {
    /* XP2 assembly
    0x22814e0: push   rbx
    0x22814e1: mov    rbx,rdi
    0x22814e4: mov    rax,QWORD PTR [rip+0x189af15]        # 3b1c400 <vtable for GameCore::Definition::UnitAbilityModifier+0xf4598>
    0x22814eb: add    rax,0x10
    0x22814ef: mov    QWORD PTR [rbx],rax
    0x22814f2: lea    rdi,[rbx+0x20]
    0x22814f6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22814fb: lea    rdi,[rbx+0x18]
    0x22814ff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281504: mov    rdi,rbx
    0x2281507: pop    rbx
    0x2281508: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x22814e0";
}
// XP2 pending 0x2281510
GameCore::Definition::UnitAbilityModifier::~UnitAbilityModifier() {
    /* XP2 assembly
    0x2281510: push   rbx
    0x2281511: mov    rbx,rdi
    0x2281514: call   1e41ac0 <GameCore::Definition::UnitAbilityModifier::~UnitAbilityModifier()@plt>
    0x2281519: mov    rdi,rbx
    0x228151c: pop    rbx
    0x228151d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2281510";
}
// XP2 pending 0x2324a40
int32 GameCore::Definition::UnitAbilityModifier::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2324a40: mov    eax,DWORD PTR [rdi+0x10]
    0x2324a43: ret
    */
    throw "TODO: reconstruct 0x2324a40";
}
// XP2 pending 0x2275470
void GameCore::Definition::UnitAbilityModifier::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2275470: mov    DWORD PTR [rdi+0x10],esi
    0x2275473: ret
    */
    throw "TODO: reconstruct 0x2275470";
}
// XP2 pending 0x2312570
void GameCore::Definition::UnitAbilityModifier::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x2312570: mov    DWORD PTR [rdi+0x14],esi
    0x2312573: ret
    */
    throw "TODO: reconstruct 0x2312570";
}
// XP2 pending 0x20dfbf0
const char * GameCore::Definition::UnitAbilityModifier::GetModifierId() const {
    /* XP2 assembly
    0x20dfbf0: add    rdi,0x18
    0x20dfbf4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x20dfbf0";
}
// XP2 pending 0x221c420
void GameCore::Definition::UnitAbilityModifier::SetModifierId(const char * modifierId) {
    /* XP2 assembly
    0x221c420: add    rdi,0x18
    0x221c424: test   rsi,rsi
    0x221c427: je     221c42e
    0x221c429: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221c42e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x221c420";
}
// XP2 pending 0x221c440
void GameCore::Definition::UnitAbilityModifier::SetUnitAbilityType(const char * unitAbilityType) {
    /* XP2 assembly
    0x221c440: add    rdi,0x20
    0x221c444: test   rsi,rsi
    0x221c447: je     221c44e
    0x221c449: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221c44e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x221c440";
}
// XP2 pending 0x231eec0
void GameCore::Definition::UnitAbilityModifier::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231eec0: ret
    */
    throw "TODO: reconstruct 0x231eec0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitAbilityModifierCollectionBuilder
// XP2 pending 0x221c460
GameCore::Definition::UnitAbilityModifier * GameCore::Definition::UnitAbilityModifierCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221c460: push   r14
    0x221c462: push   rbx
    0x221c463: push   rax
    0x221c464: mov    r14,rdi
    0x221c467: mov    edi,0x28
    0x221c46c: call   1e72570 <operator new(unsigned long)@plt>
    0x221c471: mov    rbx,rax
    0x221c474: xorps  xmm0,xmm0
    0x221c477: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221c47b: movaps XMMWORD PTR [rbx],xmm0
    0x221c47e: mov    QWORD PTR [rbx+0x20],0x0
    0x221c486: mov    rdi,rbx
    0x221c489: call   1f85fb0 <GameCore::Definition::UnitAbilityModifier::UnitAbilityModifier()@plt>
    0x221c48e: mov    rax,QWORD PTR [r14]
    0x221c491: xor    esi,esi
    0x221c493: mov    rdi,r14
    0x221c496: call   QWORD PTR [rax+0xf8]
    0x221c49c: mov    rdi,rbx
    0x221c49f: mov    esi,eax
    0x221c4a1: call   1e097b0 <GameCore::Definition::UnitAbilityModifier::SetDatabaseRowId(int)@plt>
    0x221c4a6: mov    rax,QWORD PTR [r14]
    0x221c4a9: mov    esi,0x1
    0x221c4ae: mov    rdi,r14
    0x221c4b1: call   QWORD PTR [rax+0xe8]
    0x221c4b7: mov    rdi,rbx
    0x221c4ba: mov    rsi,rax
    0x221c4bd: call   1e42d80 <GameCore::Definition::UnitAbilityModifier::SetModifierId(char const*)@plt>
    0x221c4c2: mov    rax,QWORD PTR [r14]
    0x221c4c5: mov    esi,0x2
    0x221c4ca: mov    rdi,r14
    0x221c4cd: call   QWORD PTR [rax+0xe8]
    0x221c4d3: mov    rdi,rbx
    0x221c4d6: mov    rsi,rax
    0x221c4d9: call   1f73bd0 <GameCore::Definition::UnitAbilityModifier::SetUnitAbilityType(char const*)@plt>
    0x221c4de: mov    rax,rbx
    0x221c4e1: add    rsp,0x8
    0x221c4e5: pop    rbx
    0x221c4e6: pop    r14
    0x221c4e8: ret
    0x221c4e9: mov    r14,rax
    0x221c4ec: mov    rdi,rbx
    0x221c4ef: call   1e79f60 <operator delete(void*)@plt>
    0x221c4f4: mov    rdi,r14
    0x221c4f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221c460";
}
// XP2 pending 0x221c500
const char * GameCore::Definition::UnitAbilityModifierCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221c500: lea    rax,[rip+0xc267a7]        # 2e42cae <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd08e>
    0x221c507: ret
    */
    throw "TODO: reconstruct 0x221c500";
}
// XP2 pending 0x221c510
const char * GameCore::Definition::UnitAbilityModifierCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221c510: lea    rax,[rip+0xc267c1]        # 2e42cd8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd0b8>
    0x221c517: ret
    */
    throw "TODO: reconstruct 0x221c510";
}
#endif // XP2 scaffold
