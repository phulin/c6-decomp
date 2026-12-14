
#if 0 // XP2 scaffold
// GameCore::Definition::SettlementPreference
// XP2 pending 0x226e4c0
GameCore::Definition::SettlementPreference::SettlementPreference() {
    /* XP2 assembly
    0x226e4c0: push   r14
    0x226e4c2: push   rbx
    0x226e4c3: push   rax
    0x226e4c4: mov    rbx,rdi
    0x226e4c7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226e4cc: mov    rax,QWORD PTR [rip+0x18b087d]        # 3b1ed50 <vtable for GameCore::Definition::SettlementPreference+0xf7728>
    0x226e4d3: add    rax,0x10
    0x226e4d7: mov    QWORD PTR [rbx],rax
    0x226e4da: lea    rdi,[rbx+0x20]
    0x226e4de: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226e4e3: add    rsp,0x8
    0x226e4e7: pop    rbx
    0x226e4e8: pop    r14
    0x226e4ea: ret
    0x226e4eb: mov    r14,rax
    0x226e4ee: mov    rdi,rbx
    0x226e4f1: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226e4f6: mov    rdi,r14
    0x226e4f9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226e4c0";
}
// XP2 pending 0x2280400
GameCore::Definition::SettlementPreference::~SettlementPreference() {
    /* XP2 assembly
    0x2280400: push   rbx
    0x2280401: mov    rbx,rdi
    0x2280404: mov    rax,QWORD PTR [rip+0x189e945]        # 3b1ed50 <vtable for GameCore::Definition::SettlementPreference+0xf7728>
    0x228040b: add    rax,0x10
    0x228040f: mov    QWORD PTR [rbx],rax
    0x2280412: lea    rdi,[rbx+0x20]
    0x2280416: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228041b: mov    rdi,rbx
    0x228041e: pop    rbx
    0x228041f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2280400";
}
// XP2 pending 0x2280430
GameCore::Definition::SettlementPreference::~SettlementPreference() {
    /* XP2 assembly
    0x2280430: push   rbx
    0x2280431: mov    rbx,rdi
    0x2280434: call   1f34000 <GameCore::Definition::SettlementPreference::~SettlementPreference()@plt>
    0x2280439: mov    rdi,rbx
    0x228043c: pop    rbx
    0x228043d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2280430";
}
// XP2 pending 0x210a4a0
int32 GameCore::Definition::SettlementPreference::GetDatabaseRowId() const {
    /* XP2 assembly
    0x210a4a0: mov    eax,DWORD PTR [rdi+0x10]
    0x210a4a3: ret
    */
    throw "TODO: reconstruct 0x210a4a0";
}
// XP2 pending 0x226e500
void GameCore::Definition::SettlementPreference::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x226e500: mov    DWORD PTR [rdi+0x10],esi
    0x226e503: ret
    */
    throw "TODO: reconstruct 0x226e500";
}
// XP2 pending 0x210a490
uint32 GameCore::Definition::SettlementPreference::GetCollectionIndex() const {
    /* XP2 assembly
    0x210a490: mov    eax,DWORD PTR [rdi+0x14]
    0x210a493: ret
    */
    throw "TODO: reconstruct 0x210a490";
}
// XP2 pending 0x2304ca0
void GameCore::Definition::SettlementPreference::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x2304ca0: mov    DWORD PTR [rdi+0x14],esi
    0x2304ca3: ret
    */
    throw "TODO: reconstruct 0x2304ca0";
}
// XP2 pending 0x23051c0
uint32 GameCore::Definition::SettlementPreference::GetTypeHash() const {
    /* XP2 assembly
    0x23051c0: mov    eax,DWORD PTR [rdi+0x18]
    0x23051c3: ret
    */
    throw "TODO: reconstruct 0x23051c0";
}
// XP2 pending 0x231e400
const char * GameCore::Definition::SettlementPreference::GetTypeName() const {
    /* XP2 assembly
    0x231e400: push   rbx
    0x231e401: mov    rbx,rdi
    0x231e404: add    rbx,0x20
    0x231e408: mov    rdi,rbx
    0x231e40b: call   1f17730 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator bool() const@plt>
    0x231e410: test   al,al
    0x231e412: je     231e425
    0x231e414: mov    rdi,rbx
    0x231e417: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x231e41c: mov    rdi,rax
    0x231e41f: pop    rbx
    0x231e420: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x231e425: xor    eax,eax
    0x231e427: pop    rbx
    0x231e428: ret
    */
    throw "TODO: reconstruct 0x231e400";
}
// XP2 pending 0x2217ac0
void GameCore::Definition::SettlementPreference::SetPreferenceType(const char * preferenceType) {
    /* XP2 assembly
    0x2217ac0: push   r15
    0x2217ac2: push   r14
    0x2217ac4: push   rbx
    0x2217ac5: sub    rsp,0x10
    0x2217ac9: mov    rbx,rsi
    0x2217acc: mov    r14,rdi
    0x2217acf: test   rbx,rbx
    0x2217ad2: je     2217b04
    0x2217ad4: lea    r15,[rsp+0x8]
    0x2217ad9: mov    rdi,r15
    0x2217adc: mov    rsi,rbx
    0x2217adf: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2217ae4: lea    rdi,[r14+0x20]
    0x2217ae8: mov    rsi,r15
    0x2217aeb: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2217af0: lea    rdi,[rsp+0x8]
    0x2217af5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2217afa: mov    rdi,rbx
    0x2217afd: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2217b02: jmp    2217b0f
    0x2217b04: lea    rdi,[r14+0x20]
    0x2217b08: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2217b0d: xor    eax,eax
    0x2217b0f: mov    DWORD PTR [r14+0x18],eax
    0x2217b13: add    rsp,0x10
    0x2217b17: pop    rbx
    0x2217b18: pop    r14
    0x2217b1a: pop    r15
    0x2217b1c: ret
    0x2217b1d: mov    rbx,rax
    0x2217b20: lea    rdi,[rsp+0x8]
    0x2217b25: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2217b2a: mov    rdi,rbx
    0x2217b2d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2217ac0";
}
// XP2 pending 0x231e3d0
void GameCore::Definition::SettlementPreference::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231e3d0: push   r14
    0x231e3d2: push   rbx
    0x231e3d3: push   rax
    0x231e3d4: mov    r14,rsi
    0x231e3d7: mov    rbx,rdi
    0x231e3da: call   1f19d40 <GameCore::Definition::SettlementPreference::GetTypeName() const@plt>
    0x231e3df: mov    rdi,rbx
    0x231e3e2: mov    rsi,r14
    0x231e3e5: mov    rdx,rax
    0x231e3e8: add    rsp,0x8
    0x231e3ec: pop    rbx
    0x231e3ed: pop    r14
    0x231e3ef: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231e3d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::SettlementPreferenceCollectionBuilder
// XP2 pending 0x2217b40
GameCore::Definition::SettlementPreference * GameCore::Definition::SettlementPreferenceCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2217b40: push   r14
    0x2217b42: push   rbx
    0x2217b43: push   rax
    0x2217b44: mov    r14,rdi
    0x2217b47: mov    edi,0x30
    0x2217b4c: call   1e72570 <operator new(unsigned long)@plt>
    0x2217b51: mov    rbx,rax
    0x2217b54: xorps  xmm0,xmm0
    0x2217b57: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2217b5b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2217b5f: movaps XMMWORD PTR [rbx],xmm0
    0x2217b62: mov    rdi,rbx
    0x2217b65: call   1ec7350 <GameCore::Definition::SettlementPreference::SettlementPreference()@plt>
    0x2217b6a: mov    rax,QWORD PTR [r14]
    0x2217b6d: xor    esi,esi
    0x2217b6f: mov    rdi,r14
    0x2217b72: call   QWORD PTR [rax+0xf8]
    0x2217b78: mov    rdi,rbx
    0x2217b7b: mov    esi,eax
    0x2217b7d: call   1e475f0 <GameCore::Definition::SettlementPreference::SetDatabaseRowId(int)@plt>
    0x2217b82: mov    rax,QWORD PTR [r14]
    0x2217b85: mov    esi,0x1
    0x2217b8a: mov    rdi,r14
    0x2217b8d: call   QWORD PTR [rax+0xd0]
    0x2217b93: cmp    eax,0x5
    0x2217b96: jne    2217b9f
    0x2217b98: xor    esi,esi
    0x2217b9a: mov    rdi,rbx
    0x2217b9d: jmp    2217bb6
    0x2217b9f: mov    rax,QWORD PTR [r14]
    0x2217ba2: mov    esi,0x1
    0x2217ba7: mov    rdi,r14
    0x2217baa: call   QWORD PTR [rax+0xe8]
    0x2217bb0: mov    rdi,rbx
    0x2217bb3: mov    rsi,rax
    0x2217bb6: call   1f65ca0 <GameCore::Definition::SettlementPreference::SetPreferenceType(char const*)@plt>
    0x2217bbb: mov    rax,rbx
    0x2217bbe: add    rsp,0x8
    0x2217bc2: pop    rbx
    0x2217bc3: pop    r14
    0x2217bc5: ret
    0x2217bc6: mov    r14,rax
    0x2217bc9: mov    rdi,rbx
    0x2217bcc: call   1e79f60 <operator delete(void*)@plt>
    0x2217bd1: mov    rdi,r14
    0x2217bd4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2217b40";
}
// XP2 pending 0x2217be0
const char * GameCore::Definition::SettlementPreferenceCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2217be0: lea    rax,[rip+0xc29a41]        # 2e41628 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xba08>
    0x2217be7: ret
    */
    throw "TODO: reconstruct 0x2217be0";
}
// XP2 pending 0x2217bf0
const char * GameCore::Definition::SettlementPreferenceCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2217bf0: lea    rax,[rip+0xc29a5c]        # 2e41653 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xba33>
    0x2217bf7: ret
    */
    throw "TODO: reconstruct 0x2217bf0";
}
#endif // XP2 scaffold
