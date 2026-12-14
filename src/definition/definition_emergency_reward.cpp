
#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyReward
// XP2 pending 0x2231c20
GameCore::Definition::EmergencyReward::EmergencyReward() {
    /* XP2 assembly
    0x2231c20: push   r15
    0x2231c22: push   r14
    0x2231c24: push   r12
    0x2231c26: push   rbx
    0x2231c27: push   rax
    0x2231c28: mov    rbx,rdi
    0x2231c2b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2231c30: mov    rax,QWORD PTR [rip+0x18ef641]        # 3b21278 <vtable for GameCore::Definition::EmergencyReward+0xfc710>
    0x2231c37: add    rax,0x10
    0x2231c3b: mov    QWORD PTR [rbx],rax
    0x2231c3e: lea    r14,[rbx+0x20]
    0x2231c42: mov    rdi,r14
    0x2231c45: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2231c4a: lea    r12,[rbx+0x28]
    0x2231c4e: mov    rdi,r12
    0x2231c51: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2231c56: lea    rdi,[rbx+0x30]
    0x2231c5a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2231c5f: add    rsp,0x8
    0x2231c63: pop    rbx
    0x2231c64: pop    r12
    0x2231c66: pop    r14
    0x2231c68: pop    r15
    0x2231c6a: ret
    0x2231c6b: mov    r15,rax
    0x2231c6e: mov    rdi,r12
    0x2231c71: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2231c76: jmp    2231c7b
    0x2231c78: mov    r15,rax
    0x2231c7b: mov    rdi,r14
    0x2231c7e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2231c83: jmp    2231c88
    0x2231c85: mov    r15,rax
    0x2231c88: mov    rdi,rbx
    0x2231c8b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2231c90: mov    rdi,r15
    0x2231c93: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2231c20";
}
// XP2 pending 0x227b610
GameCore::Definition::EmergencyReward::~EmergencyReward() {
    /* XP2 assembly
    0x227b610: push   rbx
    0x227b611: mov    rbx,rdi
    0x227b614: mov    rax,QWORD PTR [rip+0x18a5c5d]        # 3b21278 <vtable for GameCore::Definition::EmergencyReward+0xfc710>
    0x227b61b: add    rax,0x10
    0x227b61f: mov    QWORD PTR [rbx],rax
    0x227b622: lea    rdi,[rbx+0x30]
    0x227b626: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b62b: lea    rdi,[rbx+0x28]
    0x227b62f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b634: lea    rdi,[rbx+0x20]
    0x227b638: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b63d: mov    rdi,rbx
    0x227b640: pop    rbx
    0x227b641: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227b610";
}
// XP2 pending 0x227b650
GameCore::Definition::EmergencyReward::~EmergencyReward() {
    /* XP2 assembly
    0x227b650: push   rbx
    0x227b651: mov    rbx,rdi
    0x227b654: call   1f09dd0 <GameCore::Definition::EmergencyReward::~EmergencyReward()@plt>
    0x227b659: mov    rdi,rbx
    0x227b65c: pop    rbx
    0x227b65d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227b650";
}
// XP2 pending 0x2290210
int32 GameCore::Definition::EmergencyReward::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2290210: mov    eax,DWORD PTR [rdi+0x10]
    0x2290213: ret
    */
    throw "TODO: reconstruct 0x2290210";
}
// XP2 pending 0x2231ca0
void GameCore::Definition::EmergencyReward::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2231ca0: mov    DWORD PTR [rdi+0x10],esi
    0x2231ca3: ret
    */
    throw "TODO: reconstruct 0x2231ca0";
}
// XP2 pending 0x22c7110
void GameCore::Definition::EmergencyReward::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22c7110: mov    DWORD PTR [rdi+0x14],esi
    0x22c7113: ret
    */
    throw "TODO: reconstruct 0x22c7110";
}
// XP2 pending 0x272e9d0
bool GameCore::Definition::EmergencyReward::IsBottomTier() const {
    /* XP2 assembly
    0x272e9d0: mov    al,BYTE PTR [rdi+0x40]
    0x272e9d3: and    al,0x1
    0x272e9d5: ret
    */
    throw "TODO: reconstruct 0x272e9d0";
}
// XP2 pending 0x2231cb0
void GameCore::Definition::EmergencyReward::SetIsBottomTier(bool bottomTier) {
    /* XP2 assembly
    0x2231cb0: mov    al,BYTE PTR [rdi+0x40]
    0x2231cb3: and    al,0xfe
    0x2231cb5: or     al,sil
    0x2231cb8: mov    BYTE PTR [rdi+0x40],al
    0x2231cbb: ret
    */
    throw "TODO: reconstruct 0x2231cb0";
}
// XP2 pending 0x272e980
const char * GameCore::Definition::EmergencyReward::GetDescription() const {
    /* XP2 assembly
    0x272e980: push   rbx
    0x272e981: mov    rbx,rdi
    0x272e984: add    rbx,0x30
    0x272e988: mov    rdi,rbx
    0x272e98b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x272e990: test   al,al
    0x272e992: je     272e9a5
    0x272e994: mov    rdi,rbx
    0x272e997: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x272e99c: mov    rdi,rax
    0x272e99f: pop    rbx
    0x272e9a0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272e9a5: xor    eax,eax
    0x272e9a7: pop    rbx
    0x272e9a8: ret
    */
    throw "TODO: reconstruct 0x272e980";
}
// XP2 pending 0x21f6c40
void GameCore::Definition::EmergencyReward::SetDescription(const char * description) {
    /* XP2 assembly
    0x21f6c40: push   r14
    0x21f6c42: push   rbx
    0x21f6c43: push   rax
    0x21f6c44: mov    rbx,rdi
    0x21f6c47: test   rsi,rsi
    0x21f6c4a: je     21f6c76
    0x21f6c4c: mov    r14,rsp
    0x21f6c4f: mov    rdi,r14
    0x21f6c52: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f6c57: add    rbx,0x30
    0x21f6c5b: mov    rdi,rbx
    0x21f6c5e: mov    rsi,r14
    0x21f6c61: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f6c66: mov    rdi,rsp
    0x21f6c69: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f6c6e: add    rsp,0x8
    0x21f6c72: pop    rbx
    0x21f6c73: pop    r14
    0x21f6c75: ret
    0x21f6c76: add    rbx,0x30
    0x21f6c7a: mov    rdi,rbx
    0x21f6c7d: add    rsp,0x8
    0x21f6c81: pop    rbx
    0x21f6c82: pop    r14
    0x21f6c84: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f6c89: mov    rbx,rax
    0x21f6c8c: mov    rdi,rsp
    0x21f6c8f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f6c94: mov    rdi,rbx
    0x21f6c97: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f6c40";
}
// XP2 pending 0x21f6ca0
void GameCore::Definition::EmergencyReward::SetEmergencyType(const char * emergencyType) {
    /* XP2 assembly
    0x21f6ca0: push   r14
    0x21f6ca2: push   rbx
    0x21f6ca3: push   rax
    0x21f6ca4: mov    rbx,rsi
    0x21f6ca7: mov    r14,rdi
    0x21f6caa: lea    rdi,[r14+0x20]
    0x21f6cae: test   rbx,rbx
    0x21f6cb1: je     21f6cc5
    0x21f6cb3: mov    rsi,rbx
    0x21f6cb6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f6cbb: mov    rdi,rbx
    0x21f6cbe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f6cc3: jmp    21f6ccc
    0x21f6cc5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f6cca: xor    eax,eax
    0x21f6ccc: mov    DWORD PTR [r14+0x18],eax
    0x21f6cd0: add    rsp,0x8
    0x21f6cd4: pop    rbx
    0x21f6cd5: pop    r14
    0x21f6cd7: ret
    */
    throw "TODO: reconstruct 0x21f6ca0";
}
// XP2 pending 0x272e9c0
bool GameCore::Definition::EmergencyReward::IsFirstPlace() const {
    /* XP2 assembly
    0x272e9c0: mov    al,BYTE PTR [rdi+0x40]
    0x272e9c3: and    al,0x2
    0x272e9c5: shr    al,1
    0x272e9c7: ret
    */
    throw "TODO: reconstruct 0x272e9c0";
}
// XP2 pending 0x2231cc0
void GameCore::Definition::EmergencyReward::SetIsFirstPlace(bool firstPlace) {
    /* XP2 assembly
    0x2231cc0: mov    al,BYTE PTR [rdi+0x40]
    0x2231cc3: add    sil,sil
    0x2231cc6: and    al,0xfd
    0x2231cc8: or     al,sil
    0x2231ccb: mov    BYTE PTR [rdi+0x40],al
    0x2231cce: ret
    */
    throw "TODO: reconstruct 0x2231cc0";
}
// XP2 pending 0x21f6ce0
void GameCore::Definition::EmergencyReward::SetModifierID(const char * modifierID) {
    /* XP2 assembly
    0x21f6ce0: push   r14
    0x21f6ce2: push   rbx
    0x21f6ce3: push   rax
    0x21f6ce4: mov    rbx,rsi
    0x21f6ce7: mov    r14,rdi
    0x21f6cea: lea    rdi,[r14+0x28]
    0x21f6cee: test   rbx,rbx
    0x21f6cf1: je     21f6d05
    0x21f6cf3: mov    rsi,rbx
    0x21f6cf6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f6cfb: mov    rdi,rbx
    0x21f6cfe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f6d03: jmp    21f6d0c
    0x21f6d05: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f6d0a: xor    eax,eax
    0x21f6d0c: mov    DWORD PTR [r14+0x1c],eax
    0x21f6d10: add    rsp,0x8
    0x21f6d14: pop    rbx
    0x21f6d15: pop    r14
    0x21f6d17: ret
    */
    throw "TODO: reconstruct 0x21f6ce0";
}
// XP2 pending 0x2231cd0
void GameCore::Definition::EmergencyReward::SetIsOnSuccess(bool onSuccess) {
    /* XP2 assembly
    0x2231cd0: mov    al,BYTE PTR [rdi+0x40]
    0x2231cd3: shl    sil,0x2
    0x2231cd7: and    al,0xfb
    0x2231cd9: or     al,sil
    0x2231cdc: mov    BYTE PTR [rdi+0x40],al
    0x2231cdf: ret
    */
    throw "TODO: reconstruct 0x2231cd0";
}
// XP2 pending 0x272e9e0
bool GameCore::Definition::EmergencyReward::IsTopTier() const {
    /* XP2 assembly
    0x272e9e0: mov    al,BYTE PTR [rdi+0x40]
    0x272e9e3: and    al,0x8
    0x272e9e5: shr    al,0x3
    0x272e9e8: ret
    */
    throw "TODO: reconstruct 0x272e9e0";
}
// XP2 pending 0x2231ce0
void GameCore::Definition::EmergencyReward::SetIsTopTier(bool topTier) {
    /* XP2 assembly
    0x2231ce0: mov    al,BYTE PTR [rdi+0x40]
    0x2231ce3: shl    sil,0x3
    0x2231ce7: and    al,0xf7
    0x2231ce9: or     al,sil
    0x2231cec: mov    BYTE PTR [rdi+0x40],al
    0x2231cef: ret
    */
    throw "TODO: reconstruct 0x2231ce0";
}
// XP2 pending 0x231bcb0
void GameCore::Definition::EmergencyReward::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231bcb0: ret
    */
    throw "TODO: reconstruct 0x231bcb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyRewardCollectionBuilder
// XP2 pending 0x21f6d20
GameCore::Definition::EmergencyReward * GameCore::Definition::EmergencyRewardCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f6d20: push   r14
    0x21f6d22: push   rbx
    0x21f6d23: push   rax
    0x21f6d24: mov    rbx,rdi
    0x21f6d27: mov    edi,0x48
    0x21f6d2c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f6d31: mov    r14,rax
    0x21f6d34: xorps  xmm0,xmm0
    0x21f6d37: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21f6d3c: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f6d41: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f6d46: movaps XMMWORD PTR [r14],xmm0
    0x21f6d4a: mov    QWORD PTR [r14+0x40],0x0
    0x21f6d52: mov    rdi,r14
    0x21f6d55: call   1e8ffb0 <GameCore::Definition::EmergencyReward::EmergencyReward()@plt>
    0x21f6d5a: mov    rax,QWORD PTR [rbx]
    0x21f6d5d: xor    esi,esi
    0x21f6d5f: mov    rdi,rbx
    0x21f6d62: call   QWORD PTR [rax+0xf8]
    0x21f6d68: mov    rdi,r14
    0x21f6d6b: mov    esi,eax
    0x21f6d6d: call   1eefea0 <GameCore::Definition::EmergencyReward::SetDatabaseRowId(int)@plt>
    0x21f6d72: mov    rax,QWORD PTR [rbx]
    0x21f6d75: mov    esi,0x1
    0x21f6d7a: mov    rdi,rbx
    0x21f6d7d: call   QWORD PTR [rax+0xf0]
    0x21f6d83: movzx  esi,al
    0x21f6d86: mov    rdi,r14
    0x21f6d89: call   1f79a50 <GameCore::Definition::EmergencyReward::SetIsBottomTier(bool)@plt>
    0x21f6d8e: mov    rax,QWORD PTR [rbx]
    0x21f6d91: mov    esi,0x2
    0x21f6d96: mov    rdi,rbx
    0x21f6d99: call   QWORD PTR [rax+0xd0]
    0x21f6d9f: cmp    eax,0x5
    0x21f6da2: jne    21f6dab
    0x21f6da4: xor    esi,esi
    0x21f6da6: mov    rdi,r14
    0x21f6da9: jmp    21f6dc2
    0x21f6dab: mov    rax,QWORD PTR [rbx]
    0x21f6dae: mov    esi,0x2
    0x21f6db3: mov    rdi,rbx
    0x21f6db6: call   QWORD PTR [rax+0xe8]
    0x21f6dbc: mov    rdi,r14
    0x21f6dbf: mov    rsi,rax
    0x21f6dc2: call   1ea2ea0 <GameCore::Definition::EmergencyReward::SetDescription(char const*)@plt>
    0x21f6dc7: mov    rax,QWORD PTR [rbx]
    0x21f6dca: mov    esi,0x3
    0x21f6dcf: mov    rdi,rbx
    0x21f6dd2: call   QWORD PTR [rax+0xe8]
    0x21f6dd8: mov    rdi,r14
    0x21f6ddb: mov    rsi,rax
    0x21f6dde: call   1e04650 <GameCore::Definition::EmergencyReward::SetEmergencyType(char const*)@plt>
    0x21f6de3: mov    rax,QWORD PTR [rbx]
    0x21f6de6: mov    esi,0x4
    0x21f6deb: mov    rdi,rbx
    0x21f6dee: call   QWORD PTR [rax+0xf0]
    0x21f6df4: movzx  esi,al
    0x21f6df7: mov    rdi,r14
    0x21f6dfa: call   1f063d0 <GameCore::Definition::EmergencyReward::SetIsFirstPlace(bool)@plt>
    0x21f6dff: mov    rax,QWORD PTR [rbx]
    0x21f6e02: mov    esi,0x5
    0x21f6e07: mov    rdi,rbx
    0x21f6e0a: call   QWORD PTR [rax+0xe8]
    0x21f6e10: mov    rdi,r14
    0x21f6e13: mov    rsi,rax
    0x21f6e16: call   1f890b0 <GameCore::Definition::EmergencyReward::SetModifierID(char const*)@plt>
    0x21f6e1b: mov    rax,QWORD PTR [rbx]
    0x21f6e1e: mov    esi,0x6
    0x21f6e23: mov    rdi,rbx
    0x21f6e26: call   QWORD PTR [rax+0xf0]
    0x21f6e2c: movzx  esi,al
    0x21f6e2f: mov    rdi,r14
    0x21f6e32: call   1e55bd0 <GameCore::Definition::EmergencyReward::SetIsOnSuccess(bool)@plt>
    0x21f6e37: mov    rax,QWORD PTR [rbx]
    0x21f6e3a: mov    esi,0x7
    0x21f6e3f: mov    rdi,rbx
    0x21f6e42: call   QWORD PTR [rax+0xf0]
    0x21f6e48: movzx  esi,al
    0x21f6e4b: mov    rdi,r14
    0x21f6e4e: call   1f7fee0 <GameCore::Definition::EmergencyReward::SetIsTopTier(bool)@plt>
    0x21f6e53: mov    rax,r14
    0x21f6e56: add    rsp,0x8
    0x21f6e5a: pop    rbx
    0x21f6e5b: pop    r14
    0x21f6e5d: ret
    0x21f6e5e: mov    rbx,rax
    0x21f6e61: mov    rdi,r14
    0x21f6e64: call   1e79f60 <operator delete(void*)@plt>
    0x21f6e69: mov    rdi,rbx
    0x21f6e6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f6d20";
}
// XP2 pending 0x21f6e80
const char * GameCore::Definition::EmergencyRewardCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f6e80: lea    rax,[rip+0xc43500]        # 2e3a387 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4767>
    0x21f6e87: ret
    */
    throw "TODO: reconstruct 0x21f6e80";
}
// XP2 pending 0x21f6e90
const char * GameCore::Definition::EmergencyRewardCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f6e90: lea    rax,[rip+0xc43516]        # 2e3a3ad <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x478d>
    0x21f6e97: ret
    */
    throw "TODO: reconstruct 0x21f6e90";
}
#endif // XP2 scaffold
