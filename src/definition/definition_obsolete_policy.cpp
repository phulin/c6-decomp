
#if 0 // XP2 scaffold
// GameCore::Definition::ObsoletePolicy
// XP2 pending 0x2241210
GameCore::Definition::ObsoletePolicy::ObsoletePolicy() {
    /* XP2 assembly
    0x2241210: push   r15
    0x2241212: push   r14
    0x2241214: push   r12
    0x2241216: push   rbx
    0x2241217: push   rax
    0x2241218: mov    rbx,rdi
    0x224121b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2241220: mov    rax,QWORD PTR [rip+0x18c9d29]        # 3b0af50 <vtable for GameCore::Definition::ObsoletePolicy+0xe4928>
    0x2241227: add    rax,0x10
    0x224122b: mov    QWORD PTR [rbx],rax
    0x224122e: lea    r14,[rbx+0x18]
    0x2241232: mov    rdi,r14
    0x2241235: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x224123a: lea    r12,[rbx+0x20]
    0x224123e: mov    rdi,r12
    0x2241241: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2241246: lea    rdi,[rbx+0x30]
    0x224124a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x224124f: add    rsp,0x8
    0x2241253: pop    rbx
    0x2241254: pop    r12
    0x2241256: pop    r14
    0x2241258: pop    r15
    0x224125a: ret
    0x224125b: mov    r15,rax
    0x224125e: mov    rdi,r12
    0x2241261: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2241266: jmp    224126b
    0x2241268: mov    r15,rax
    0x224126b: mov    rdi,r14
    0x224126e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2241273: jmp    2241278
    0x2241275: mov    r15,rax
    0x2241278: mov    rdi,rbx
    0x224127b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2241280: mov    rdi,r15
    0x2241283: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2241210";
}
// XP2 pending 0x227e7c0
GameCore::Definition::ObsoletePolicy::~ObsoletePolicy() {
    /* XP2 assembly
    0x227e7c0: push   rbx
    0x227e7c1: mov    rbx,rdi
    0x227e7c4: mov    rax,QWORD PTR [rip+0x188c785]        # 3b0af50 <vtable for GameCore::Definition::ObsoletePolicy+0xe4928>
    0x227e7cb: add    rax,0x10
    0x227e7cf: mov    QWORD PTR [rbx],rax
    0x227e7d2: lea    rdi,[rbx+0x30]
    0x227e7d6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e7db: lea    rdi,[rbx+0x20]
    0x227e7df: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e7e4: lea    rdi,[rbx+0x18]
    0x227e7e8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e7ed: mov    rdi,rbx
    0x227e7f0: pop    rbx
    0x227e7f1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227e7c0";
}
// XP2 pending 0x227e800
GameCore::Definition::ObsoletePolicy::~ObsoletePolicy() {
    /* XP2 assembly
    0x227e800: push   rbx
    0x227e801: mov    rbx,rdi
    0x227e804: call   1ecb870 <GameCore::Definition::ObsoletePolicy::~ObsoletePolicy()@plt>
    0x227e809: mov    rdi,rbx
    0x227e80c: pop    rbx
    0x227e80d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227e800";
}
// XP2 pending 0x229a690
int32 GameCore::Definition::ObsoletePolicy::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229a690: mov    eax,DWORD PTR [rdi+0x10]
    0x229a693: ret
    */
    throw "TODO: reconstruct 0x229a690";
}
// XP2 pending 0x2241290
void GameCore::Definition::ObsoletePolicy::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2241290: mov    DWORD PTR [rdi+0x10],esi
    0x2241293: ret
    */
    throw "TODO: reconstruct 0x2241290";
}
// XP2 pending 0x22eece0
void GameCore::Definition::ObsoletePolicy::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22eece0: mov    DWORD PTR [rdi+0x14],esi
    0x22eece3: ret
    */
    throw "TODO: reconstruct 0x22eece0";
}
// XP2 pending 0x2204e80
void GameCore::Definition::ObsoletePolicy::SetObsoletePolicy(const char * obsoletePolicy) {
    /* XP2 assembly
    0x2204e80: push   r14
    0x2204e82: push   rbx
    0x2204e83: push   rax
    0x2204e84: mov    rbx,rdi
    0x2204e87: test   rsi,rsi
    0x2204e8a: je     2204eb6
    0x2204e8c: mov    r14,rsp
    0x2204e8f: mov    rdi,r14
    0x2204e92: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2204e97: add    rbx,0x20
    0x2204e9b: mov    rdi,rbx
    0x2204e9e: mov    rsi,r14
    0x2204ea1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2204ea6: mov    rdi,rsp
    0x2204ea9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2204eae: add    rsp,0x8
    0x2204eb2: pop    rbx
    0x2204eb3: pop    r14
    0x2204eb5: ret
    0x2204eb6: add    rbx,0x20
    0x2204eba: mov    rdi,rbx
    0x2204ebd: add    rsp,0x8
    0x2204ec1: pop    rbx
    0x2204ec2: pop    r14
    0x2204ec4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2204ec9: mov    rbx,rax
    0x2204ecc: mov    rdi,rsp
    0x2204ecf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2204ed4: mov    rdi,rbx
    0x2204ed7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2204e80";
}
// XP2 pending 0x2204ee0
void GameCore::Definition::ObsoletePolicy::SetPolicyType(const char * policyType) {
    /* XP2 assembly
    0x2204ee0: add    rdi,0x18
    0x2204ee4: test   rsi,rsi
    0x2204ee7: je     2204eee
    0x2204ee9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2204eee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2204ee0";
}
// XP2 pending 0x2204f00
void GameCore::Definition::ObsoletePolicy::SetRequiresAvailableGreatPersonClass(const char * requiresAvailableGreatPersonClass) {
    /* XP2 assembly
    0x2204f00: push   r14
    0x2204f02: push   rbx
    0x2204f03: push   rax
    0x2204f04: mov    rbx,rdi
    0x2204f07: test   rsi,rsi
    0x2204f0a: je     2204f36
    0x2204f0c: mov    r14,rsp
    0x2204f0f: mov    rdi,r14
    0x2204f12: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2204f17: add    rbx,0x30
    0x2204f1b: mov    rdi,rbx
    0x2204f1e: mov    rsi,r14
    0x2204f21: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2204f26: mov    rdi,rsp
    0x2204f29: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2204f2e: add    rsp,0x8
    0x2204f32: pop    rbx
    0x2204f33: pop    r14
    0x2204f35: ret
    0x2204f36: add    rbx,0x30
    0x2204f3a: mov    rdi,rbx
    0x2204f3d: add    rsp,0x8
    0x2204f41: pop    rbx
    0x2204f42: pop    r14
    0x2204f44: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2204f49: mov    rbx,rax
    0x2204f4c: mov    rdi,rsp
    0x2204f4f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2204f54: mov    rdi,rbx
    0x2204f57: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2204f00";
}
// XP2 pending 0x229a6b0
void GameCore::Definition::ObsoletePolicy::SetObsoletePolicyReference(const GameCore::Definition::Policy * obsoletePolicyReference) {
    /* XP2 assembly
    0x229a6b0: mov    QWORD PTR [rdi+0x40],rsi
    0x229a6b4: ret
    */
    throw "TODO: reconstruct 0x229a6b0";
}
// XP2 pending 0x229a6e0
void GameCore::Definition::ObsoletePolicy::SetPolicyReference(const GameCore::Definition::Policy * policyReference) {
    /* XP2 assembly
    0x229a6e0: mov    QWORD PTR [rdi+0x48],rsi
    0x229a6e4: ret
    */
    throw "TODO: reconstruct 0x229a6e0";
}
// XP2 pending 0x229a710
void GameCore::Definition::ObsoletePolicy::SetRequiresAvailableGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * requiresAvailableGreatPersonClassReference) {
    /* XP2 assembly
    0x229a710: mov    QWORD PTR [rdi+0x50],rsi
    0x229a714: ret
    */
    throw "TODO: reconstruct 0x229a710";
}
// XP2 pending 0x231d3e0
void GameCore::Definition::ObsoletePolicy::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d3e0: ret
    */
    throw "TODO: reconstruct 0x231d3e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ObsoletePolicyCollectionBuilder
// XP2 pending 0x2204f60
GameCore::Definition::ObsoletePolicy * GameCore::Definition::ObsoletePolicyCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2204f60: push   r14
    0x2204f62: push   rbx
    0x2204f63: push   rax
    0x2204f64: mov    r14,rdi
    0x2204f67: mov    edi,0x58
    0x2204f6c: call   1e72570 <operator new(unsigned long)@plt>
    0x2204f71: mov    rbx,rax
    0x2204f74: xorps  xmm0,xmm0
    0x2204f77: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x2204f7b: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2204f7f: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2204f83: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2204f87: movaps XMMWORD PTR [rbx],xmm0
    0x2204f8a: mov    QWORD PTR [rbx+0x50],0x0
    0x2204f92: mov    rdi,rbx
    0x2204f95: call   1e027e0 <GameCore::Definition::ObsoletePolicy::ObsoletePolicy()@plt>
    0x2204f9a: mov    rax,QWORD PTR [r14]
    0x2204f9d: xor    esi,esi
    0x2204f9f: mov    rdi,r14
    0x2204fa2: call   QWORD PTR [rax+0xf8]
    0x2204fa8: mov    rdi,rbx
    0x2204fab: mov    esi,eax
    0x2204fad: call   1e226f0 <GameCore::Definition::ObsoletePolicy::SetDatabaseRowId(int)@plt>
    0x2204fb2: mov    rax,QWORD PTR [r14]
    0x2204fb5: mov    esi,0x1
    0x2204fba: mov    rdi,r14
    0x2204fbd: call   QWORD PTR [rax+0xd0]
    0x2204fc3: cmp    eax,0x5
    0x2204fc6: jne    2204fcf
    0x2204fc8: xor    esi,esi
    0x2204fca: mov    rdi,rbx
    0x2204fcd: jmp    2204fe6
    0x2204fcf: mov    rax,QWORD PTR [r14]
    0x2204fd2: mov    esi,0x1
    0x2204fd7: mov    rdi,r14
    0x2204fda: call   QWORD PTR [rax+0xe8]
    0x2204fe0: mov    rdi,rbx
    0x2204fe3: mov    rsi,rax
    0x2204fe6: call   1f9a4e0 <GameCore::Definition::ObsoletePolicy::SetObsoletePolicy(char const*)@plt>
    0x2204feb: mov    rax,QWORD PTR [r14]
    0x2204fee: mov    esi,0x2
    0x2204ff3: mov    rdi,r14
    0x2204ff6: call   QWORD PTR [rax+0xe8]
    0x2204ffc: mov    rdi,rbx
    0x2204fff: mov    rsi,rax
    0x2205002: call   1e3d030 <GameCore::Definition::ObsoletePolicy::SetPolicyType(char const*)@plt>
    0x2205007: mov    rax,QWORD PTR [r14]
    0x220500a: mov    esi,0x3
    0x220500f: mov    rdi,r14
    0x2205012: call   QWORD PTR [rax+0xd0]
    0x2205018: cmp    eax,0x5
    0x220501b: jne    2205024
    0x220501d: xor    esi,esi
    0x220501f: mov    rdi,rbx
    0x2205022: jmp    220503b
    0x2205024: mov    rax,QWORD PTR [r14]
    0x2205027: mov    esi,0x3
    0x220502c: mov    rdi,r14
    0x220502f: call   QWORD PTR [rax+0xe8]
    0x2205035: mov    rdi,rbx
    0x2205038: mov    rsi,rax
    0x220503b: call   1e914b0 <GameCore::Definition::ObsoletePolicy::SetRequiresAvailableGreatPersonClass(char const*)@plt>
    0x2205040: mov    rax,rbx
    0x2205043: add    rsp,0x8
    0x2205047: pop    rbx
    0x2205048: pop    r14
    0x220504a: ret
    0x220504b: mov    r14,rax
    0x220504e: mov    rdi,rbx
    0x2205051: call   1e79f60 <operator delete(void*)@plt>
    0x2205056: mov    rdi,r14
    0x2205059: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2204f60";
}
// XP2 pending 0x2205060
const char * GameCore::Definition::ObsoletePolicyCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2205060: lea    rax,[rip+0xc39c74]        # 2e3ecdb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x90bb>
    0x2205067: ret
    */
    throw "TODO: reconstruct 0x2205060";
}
// XP2 pending 0x2205070
const char * GameCore::Definition::ObsoletePolicyCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2205070: lea    rax,[rip+0xc39c8a]        # 2e3ed01 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x90e1>
    0x2205077: ret
    */
    throw "TODO: reconstruct 0x2205070";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ObsoletePolicyObsoletePolicyReferencePropertyBuilder
// XP2 pending 0x229a660
const char * GameCore::Definition::ObsoletePolicyObsoletePolicyReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229a660: lea    rax,[rip+0xbb7a39]        # 2e520a0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1c480>
    0x229a667: ret
    */
    throw "TODO: reconstruct 0x229a660";
}
// XP2 pending 0x229a6a0
void GameCore::Definition::ObsoletePolicyObsoletePolicyReferencePropertyBuilder::AssignProperty(GameCore::Definition::ObsoletePolicy * obsoletePolicy, const GameCore::Definition::Policy * obsoletePolicyReference) {
    /* XP2 assembly
    0x229a6a0: jmp    1f70bf0 <GameCore::Definition::ObsoletePolicy::SetObsoletePolicyReference(GameCore::Definition::Policy const*)@plt>
    */
    throw "TODO: reconstruct 0x229a6a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ObsoletePolicyPolicyReferencePropertyBuilder
// XP2 pending 0x229a6c0
const char * GameCore::Definition::ObsoletePolicyPolicyReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229a6c0: lea    rax,[rip+0xbb7a75]        # 2e5213c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1c51c>
    0x229a6c7: ret
    */
    throw "TODO: reconstruct 0x229a6c0";
}
// XP2 pending 0x229a6d0
void GameCore::Definition::ObsoletePolicyPolicyReferencePropertyBuilder::AssignProperty(GameCore::Definition::ObsoletePolicy * obsoletePolicy, const GameCore::Definition::Policy * policyReference) {
    /* XP2 assembly
    0x229a6d0: jmp    1ed0690 <GameCore::Definition::ObsoletePolicy::SetPolicyReference(GameCore::Definition::Policy const*)@plt>
    */
    throw "TODO: reconstruct 0x229a6d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder
// XP2 pending 0x229a6f0
const char * GameCore::Definition::ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229a6f0: lea    rax,[rip+0xbb7add]        # 2e521d4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1c5b4>
    0x229a6f7: ret
    */
    throw "TODO: reconstruct 0x229a6f0";
}
// XP2 pending 0x229a700
void GameCore::Definition::ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::ObsoletePolicy * obsoletePolicy, const GameCore::Definition::GreatPersonClass * requiresAvailableGreatPersonClassReference) {
    /* XP2 assembly
    0x229a700: jmp    1e2f750 <GameCore::Definition::ObsoletePolicy::SetRequiresAvailableGreatPersonClassReference(GameCore::Definition::GreatPersonClass const*)@plt>
    */
    throw "TODO: reconstruct 0x229a700";
}
#endif // XP2 scaffold
