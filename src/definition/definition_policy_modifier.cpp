
#if 0 // XP2 scaffold
// GameCore::Definition::PolicyModifier
// XP2 pending 0x2241bb0
GameCore::Definition::PolicyModifier::PolicyModifier() {
    /* XP2 assembly
    0x2241bb0: push   r15
    0x2241bb2: push   r14
    0x2241bb4: push   rbx
    0x2241bb5: mov    rbx,rdi
    0x2241bb8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2241bbd: mov    rax,QWORD PTR [rip+0x18cffa4]        # 3b11b68 <vtable for GameCore::Definition::PolicyModifier+0xeb480>
    0x2241bc4: add    rax,0x10
    0x2241bc8: mov    QWORD PTR [rbx],rax
    0x2241bcb: lea    r14,[rbx+0x18]
    0x2241bcf: mov    rdi,r14
    0x2241bd2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2241bd7: lea    rdi,[rbx+0x20]
    0x2241bdb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2241be0: pop    rbx
    0x2241be1: pop    r14
    0x2241be3: pop    r15
    0x2241be5: ret
    0x2241be6: mov    r15,rax
    0x2241be9: mov    rdi,r14
    0x2241bec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2241bf1: jmp    2241bf6
    0x2241bf3: mov    r15,rax
    0x2241bf6: mov    rdi,rbx
    0x2241bf9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2241bfe: mov    rdi,r15
    0x2241c01: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2241bb0";
}
// XP2 pending 0x227e940
GameCore::Definition::PolicyModifier::~PolicyModifier() {
    /* XP2 assembly
    0x227e940: push   rbx
    0x227e941: mov    rbx,rdi
    0x227e944: mov    rax,QWORD PTR [rip+0x189321d]        # 3b11b68 <vtable for GameCore::Definition::PolicyModifier+0xeb480>
    0x227e94b: add    rax,0x10
    0x227e94f: mov    QWORD PTR [rbx],rax
    0x227e952: lea    rdi,[rbx+0x20]
    0x227e956: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e95b: lea    rdi,[rbx+0x18]
    0x227e95f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e964: mov    rdi,rbx
    0x227e967: pop    rbx
    0x227e968: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227e940";
}
// XP2 pending 0x227e970
GameCore::Definition::PolicyModifier::~PolicyModifier() {
    /* XP2 assembly
    0x227e970: push   rbx
    0x227e971: mov    rbx,rdi
    0x227e974: call   1f33d00 <GameCore::Definition::PolicyModifier::~PolicyModifier()@plt>
    0x227e979: mov    rdi,rbx
    0x227e97c: pop    rbx
    0x227e97d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227e970";
}
// XP2 pending 0x229a7e0
int32 GameCore::Definition::PolicyModifier::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229a7e0: mov    eax,DWORD PTR [rdi+0x10]
    0x229a7e3: ret
    */
    throw "TODO: reconstruct 0x229a7e0";
}
// XP2 pending 0x2241c10
void GameCore::Definition::PolicyModifier::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2241c10: mov    DWORD PTR [rdi+0x10],esi
    0x2241c13: ret
    */
    throw "TODO: reconstruct 0x2241c10";
}
// XP2 pending 0x22f0b30
void GameCore::Definition::PolicyModifier::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22f0b30: mov    DWORD PTR [rdi+0x14],esi
    0x22f0b33: ret
    */
    throw "TODO: reconstruct 0x22f0b30";
}
// XP2 pending 0x2205730
void GameCore::Definition::PolicyModifier::SetModifierId(const char * modifierId) {
    /* XP2 assembly
    0x2205730: add    rdi,0x18
    0x2205734: test   rsi,rsi
    0x2205737: je     220573e
    0x2205739: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220573e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2205730";
}
// XP2 pending 0x2205750
void GameCore::Definition::PolicyModifier::SetPolicyType(const char * policyType) {
    /* XP2 assembly
    0x2205750: add    rdi,0x20
    0x2205754: test   rsi,rsi
    0x2205757: je     220575e
    0x2205759: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220575e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2205750";
}
// XP2 pending 0x231d520
void GameCore::Definition::PolicyModifier::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d520: ret
    */
    throw "TODO: reconstruct 0x231d520";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::PolicyModifierCollectionBuilder
// XP2 pending 0x2205770
GameCore::Definition::PolicyModifier * GameCore::Definition::PolicyModifierCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2205770: push   r14
    0x2205772: push   rbx
    0x2205773: push   rax
    0x2205774: mov    r14,rdi
    0x2205777: mov    edi,0x28
    0x220577c: call   1e72570 <operator new(unsigned long)@plt>
    0x2205781: mov    rbx,rax
    0x2205784: xorps  xmm0,xmm0
    0x2205787: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220578b: movaps XMMWORD PTR [rbx],xmm0
    0x220578e: mov    QWORD PTR [rbx+0x20],0x0
    0x2205796: mov    rdi,rbx
    0x2205799: call   1e84c40 <GameCore::Definition::PolicyModifier::PolicyModifier()@plt>
    0x220579e: mov    rax,QWORD PTR [r14]
    0x22057a1: xor    esi,esi
    0x22057a3: mov    rdi,r14
    0x22057a6: call   QWORD PTR [rax+0xf8]
    0x22057ac: mov    rdi,rbx
    0x22057af: mov    esi,eax
    0x22057b1: call   1e15440 <GameCore::Definition::PolicyModifier::SetDatabaseRowId(int)@plt>
    0x22057b6: mov    rax,QWORD PTR [r14]
    0x22057b9: mov    esi,0x1
    0x22057be: mov    rdi,r14
    0x22057c1: call   QWORD PTR [rax+0xe8]
    0x22057c7: mov    rdi,rbx
    0x22057ca: mov    rsi,rax
    0x22057cd: call   1e09c30 <GameCore::Definition::PolicyModifier::SetModifierId(char const*)@plt>
    0x22057d2: mov    rax,QWORD PTR [r14]
    0x22057d5: mov    esi,0x2
    0x22057da: mov    rdi,r14
    0x22057dd: call   QWORD PTR [rax+0xe8]
    0x22057e3: mov    rdi,rbx
    0x22057e6: mov    rsi,rax
    0x22057e9: call   1e3fa80 <GameCore::Definition::PolicyModifier::SetPolicyType(char const*)@plt>
    0x22057ee: mov    rax,rbx
    0x22057f1: add    rsp,0x8
    0x22057f5: pop    rbx
    0x22057f6: pop    r14
    0x22057f8: ret
    0x22057f9: mov    r14,rax
    0x22057fc: mov    rdi,rbx
    0x22057ff: call   1e79f60 <operator delete(void*)@plt>
    0x2205804: mov    rdi,r14
    0x2205807: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2205770";
}
// XP2 pending 0x2205810
const char * GameCore::Definition::PolicyModifierCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2205810: lea    rax,[rip+0xc396c7]        # 2e3eede <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x92be>
    0x2205817: ret
    */
    throw "TODO: reconstruct 0x2205810";
}
// XP2 pending 0x2205820
const char * GameCore::Definition::PolicyModifierCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2205820: lea    rax,[rip+0xc396dc]        # 2e3ef03 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x92e3>
    0x2205827: ret
    */
    throw "TODO: reconstruct 0x2205820";
}
#endif // XP2 scaffold
