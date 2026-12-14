
#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidTerrain
// XP2 pending 0x223d100
GameCore::Definition::Improvement_ValidTerrain::Improvement_ValidTerrain() {
    /* XP2 assembly
    0x223d100: push   r15
    0x223d102: push   r14
    0x223d104: push   r13
    0x223d106: push   r12
    0x223d108: push   rbx
    0x223d109: mov    rbx,rdi
    0x223d10c: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223d111: mov    rax,QWORD PTR [rip+0x18db108]        # 3b18220 <vtable for GameCore::Definition::Improvement_ValidTerrain+0xf2578>
    0x223d118: add    rax,0x10
    0x223d11c: mov    QWORD PTR [rbx],rax
    0x223d11f: lea    r14,[rbx+0x18]
    0x223d123: mov    rdi,r14
    0x223d126: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223d12b: lea    r15,[rbx+0x20]
    0x223d12f: mov    rdi,r15
    0x223d132: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223d137: lea    r13,[rbx+0x28]
    0x223d13b: mov    rdi,r13
    0x223d13e: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223d143: lea    rdi,[rbx+0x38]
    0x223d147: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223d14c: pop    rbx
    0x223d14d: pop    r12
    0x223d14f: pop    r13
    0x223d151: pop    r14
    0x223d153: pop    r15
    0x223d155: ret
    0x223d156: mov    r12,rax
    0x223d159: mov    rdi,r13
    0x223d15c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223d161: jmp    223d166
    0x223d163: mov    r12,rax
    0x223d166: mov    rdi,r15
    0x223d169: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223d16e: jmp    223d173
    0x223d170: mov    r12,rax
    0x223d173: mov    rdi,r14
    0x223d176: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223d17b: jmp    223d180
    0x223d17d: mov    r12,rax
    0x223d180: mov    rdi,rbx
    0x223d183: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223d188: mov    rdi,r12
    0x223d18b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223d100";
}
// XP2 pending 0x227d970
GameCore::Definition::Improvement_ValidTerrain::~Improvement_ValidTerrain() {
    /* XP2 assembly
    0x227d970: push   rbx
    0x227d971: mov    rbx,rdi
    0x227d974: mov    rax,QWORD PTR [rip+0x189a8a5]        # 3b18220 <vtable for GameCore::Definition::Improvement_ValidTerrain+0xf2578>
    0x227d97b: add    rax,0x10
    0x227d97f: mov    QWORD PTR [rbx],rax
    0x227d982: lea    rdi,[rbx+0x38]
    0x227d986: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d98b: lea    rdi,[rbx+0x28]
    0x227d98f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d994: lea    rdi,[rbx+0x20]
    0x227d998: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d99d: lea    rdi,[rbx+0x18]
    0x227d9a1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d9a6: mov    rdi,rbx
    0x227d9a9: pop    rbx
    0x227d9aa: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227d970";
}
// XP2 pending 0x227d9b0
GameCore::Definition::Improvement_ValidTerrain::~Improvement_ValidTerrain() {
    /* XP2 assembly
    0x227d9b0: push   rbx
    0x227d9b1: mov    rbx,rdi
    0x227d9b4: call   1f48310 <GameCore::Definition::Improvement_ValidTerrain::~Improvement_ValidTerrain()@plt>
    0x227d9b9: mov    rdi,rbx
    0x227d9bc: pop    rbx
    0x227d9bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227d9b0";
}
// XP2 pending 0x2298f00
int32 GameCore::Definition::Improvement_ValidTerrain::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2298f00: mov    eax,DWORD PTR [rdi+0x10]
    0x2298f03: ret
    */
    throw "TODO: reconstruct 0x2298f00";
}
// XP2 pending 0x223d190
void GameCore::Definition::Improvement_ValidTerrain::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x223d190: mov    DWORD PTR [rdi+0x10],esi
    0x223d193: ret
    */
    throw "TODO: reconstruct 0x223d190";
}
// XP2 pending 0x22e08f0
void GameCore::Definition::Improvement_ValidTerrain::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22e08f0: mov    DWORD PTR [rdi+0x14],esi
    0x22e08f3: ret
    */
    throw "TODO: reconstruct 0x22e08f0";
}
// XP2 pending 0x2200c80
void GameCore::Definition::Improvement_ValidTerrain::SetImprovementType(const char * improvementType) {
    /* XP2 assembly
    0x2200c80: add    rdi,0x18
    0x2200c84: test   rsi,rsi
    0x2200c87: je     2200c8e
    0x2200c89: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2200c8e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2200c80";
}
// XP2 pending 0x2200ca0
void GameCore::Definition::Improvement_ValidTerrain::SetPrereqCivic(const char * prereqCivic) {
    /* XP2 assembly
    0x2200ca0: push   r14
    0x2200ca2: push   rbx
    0x2200ca3: push   rax
    0x2200ca4: mov    rbx,rdi
    0x2200ca7: test   rsi,rsi
    0x2200caa: je     2200cd6
    0x2200cac: mov    r14,rsp
    0x2200caf: mov    rdi,r14
    0x2200cb2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2200cb7: add    rbx,0x28
    0x2200cbb: mov    rdi,rbx
    0x2200cbe: mov    rsi,r14
    0x2200cc1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2200cc6: mov    rdi,rsp
    0x2200cc9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2200cce: add    rsp,0x8
    0x2200cd2: pop    rbx
    0x2200cd3: pop    r14
    0x2200cd5: ret
    0x2200cd6: add    rbx,0x28
    0x2200cda: mov    rdi,rbx
    0x2200cdd: add    rsp,0x8
    0x2200ce1: pop    rbx
    0x2200ce2: pop    r14
    0x2200ce4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2200ce9: mov    rbx,rax
    0x2200cec: mov    rdi,rsp
    0x2200cef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2200cf4: mov    rdi,rbx
    0x2200cf7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2200ca0";
}
// XP2 pending 0x2200d00
void GameCore::Definition::Improvement_ValidTerrain::SetPrereqTech(const char * prereqTech) {
    /* XP2 assembly
    0x2200d00: push   r14
    0x2200d02: push   rbx
    0x2200d03: push   rax
    0x2200d04: mov    rbx,rdi
    0x2200d07: test   rsi,rsi
    0x2200d0a: je     2200d36
    0x2200d0c: mov    r14,rsp
    0x2200d0f: mov    rdi,r14
    0x2200d12: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2200d17: add    rbx,0x38
    0x2200d1b: mov    rdi,rbx
    0x2200d1e: mov    rsi,r14
    0x2200d21: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2200d26: mov    rdi,rsp
    0x2200d29: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2200d2e: add    rsp,0x8
    0x2200d32: pop    rbx
    0x2200d33: pop    r14
    0x2200d35: ret
    0x2200d36: add    rbx,0x38
    0x2200d3a: mov    rdi,rbx
    0x2200d3d: add    rsp,0x8
    0x2200d41: pop    rbx
    0x2200d42: pop    r14
    0x2200d44: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2200d49: mov    rbx,rax
    0x2200d4c: mov    rdi,rsp
    0x2200d4f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2200d54: mov    rdi,rbx
    0x2200d57: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2200d00";
}
// XP2 pending 0x2200d60
void GameCore::Definition::Improvement_ValidTerrain::SetTerrainType(const char * terrainType) {
    /* XP2 assembly
    0x2200d60: add    rdi,0x20
    0x2200d64: test   rsi,rsi
    0x2200d67: je     2200d6e
    0x2200d69: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2200d6e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2200d60";
}
// XP2 pending 0x2194d00
const GameCore::Definition::Improvement * GameCore::Definition::Improvement_ValidTerrain::GetImprovementReference() const {
    /* XP2 assembly
    0x2194d00: mov    rax,QWORD PTR [rdi+0x48]
    0x2194d04: ret
    */
    throw "TODO: reconstruct 0x2194d00";
}
// XP2 pending 0x2298f20
void GameCore::Definition::Improvement_ValidTerrain::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) {
    /* XP2 assembly
    0x2298f20: mov    QWORD PTR [rdi+0x48],rsi
    0x2298f24: ret
    */
    throw "TODO: reconstruct 0x2298f20";
}
// XP2 pending 0x2298f50
void GameCore::Definition::Improvement_ValidTerrain::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x2298f50: mov    QWORD PTR [rdi+0x50],rsi
    0x2298f54: ret
    */
    throw "TODO: reconstruct 0x2298f50";
}
// XP2 pending 0x2298f80
void GameCore::Definition::Improvement_ValidTerrain::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2298f80: mov    QWORD PTR [rdi+0x58],rsi
    0x2298f84: ret
    */
    throw "TODO: reconstruct 0x2298f80";
}
// XP2 pending 0x2298fb0
void GameCore::Definition::Improvement_ValidTerrain::SetTerrainReference(const GameCore::Definition::Terrain * terrainReference) {
    /* XP2 assembly
    0x2298fb0: mov    QWORD PTR [rdi+0x60],rsi
    0x2298fb4: ret
    */
    throw "TODO: reconstruct 0x2298fb0";
}
// XP2 pending 0x231cb80
void GameCore::Definition::Improvement_ValidTerrain::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231cb80: ret
    */
    throw "TODO: reconstruct 0x231cb80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidTerrainCollectionBuilder
// XP2 pending 0x2200d80
GameCore::Definition::Improvement_ValidTerrain * GameCore::Definition::Improvement_ValidTerrainCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2200d80: push   r14
    0x2200d82: push   rbx
    0x2200d83: push   rax
    0x2200d84: mov    r14,rdi
    0x2200d87: mov    edi,0x68
    0x2200d8c: call   1e72570 <operator new(unsigned long)@plt>
    0x2200d91: mov    rbx,rax
    0x2200d94: xorps  xmm0,xmm0
    0x2200d97: movaps XMMWORD PTR [rbx+0x50],xmm0
    0x2200d9b: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x2200d9f: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2200da3: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2200da7: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2200dab: movaps XMMWORD PTR [rbx],xmm0
    0x2200dae: mov    QWORD PTR [rbx+0x60],0x0
    0x2200db6: mov    rdi,rbx
    0x2200db9: call   1f4ea20 <GameCore::Definition::Improvement_ValidTerrain::Improvement_ValidTerrain()@plt>
    0x2200dbe: mov    rax,QWORD PTR [r14]
    0x2200dc1: xor    esi,esi
    0x2200dc3: mov    rdi,r14
    0x2200dc6: call   QWORD PTR [rax+0xf8]
    0x2200dcc: mov    rdi,rbx
    0x2200dcf: mov    esi,eax
    0x2200dd1: call   1e25b70 <GameCore::Definition::Improvement_ValidTerrain::SetDatabaseRowId(int)@plt>
    0x2200dd6: mov    rax,QWORD PTR [r14]
    0x2200dd9: mov    esi,0x1
    0x2200dde: mov    rdi,r14
    0x2200de1: call   QWORD PTR [rax+0xe8]
    0x2200de7: mov    rdi,rbx
    0x2200dea: mov    rsi,rax
    0x2200ded: call   1e1c430 <GameCore::Definition::Improvement_ValidTerrain::SetImprovementType(char const*)@plt>
    0x2200df2: mov    rax,QWORD PTR [r14]
    0x2200df5: mov    esi,0x2
    0x2200dfa: mov    rdi,r14
    0x2200dfd: call   QWORD PTR [rax+0xd0]
    0x2200e03: cmp    eax,0x5
    0x2200e06: jne    2200e0f
    0x2200e08: xor    esi,esi
    0x2200e0a: mov    rdi,rbx
    0x2200e0d: jmp    2200e26
    0x2200e0f: mov    rax,QWORD PTR [r14]
    0x2200e12: mov    esi,0x2
    0x2200e17: mov    rdi,r14
    0x2200e1a: call   QWORD PTR [rax+0xe8]
    0x2200e20: mov    rdi,rbx
    0x2200e23: mov    rsi,rax
    0x2200e26: call   1fb2930 <GameCore::Definition::Improvement_ValidTerrain::SetPrereqCivic(char const*)@plt>
    0x2200e2b: mov    rax,QWORD PTR [r14]
    0x2200e2e: mov    esi,0x3
    0x2200e33: mov    rdi,r14
    0x2200e36: call   QWORD PTR [rax+0xd0]
    0x2200e3c: cmp    eax,0x5
    0x2200e3f: jne    2200e48
    0x2200e41: xor    esi,esi
    0x2200e43: mov    rdi,rbx
    0x2200e46: jmp    2200e5f
    0x2200e48: mov    rax,QWORD PTR [r14]
    0x2200e4b: mov    esi,0x3
    0x2200e50: mov    rdi,r14
    0x2200e53: call   QWORD PTR [rax+0xe8]
    0x2200e59: mov    rdi,rbx
    0x2200e5c: mov    rsi,rax
    0x2200e5f: call   1e3a110 <GameCore::Definition::Improvement_ValidTerrain::SetPrereqTech(char const*)@plt>
    0x2200e64: mov    rax,QWORD PTR [r14]
    0x2200e67: mov    esi,0x4
    0x2200e6c: mov    rdi,r14
    0x2200e6f: call   QWORD PTR [rax+0xe8]
    0x2200e75: mov    rdi,rbx
    0x2200e78: mov    rsi,rax
    0x2200e7b: call   1e791a0 <GameCore::Definition::Improvement_ValidTerrain::SetTerrainType(char const*)@plt>
    0x2200e80: mov    rax,rbx
    0x2200e83: add    rsp,0x8
    0x2200e87: pop    rbx
    0x2200e88: pop    r14
    0x2200e8a: ret
    0x2200e8b: mov    r14,rax
    0x2200e8e: mov    rdi,rbx
    0x2200e91: call   1e79f60 <operator delete(void*)@plt>
    0x2200e96: mov    rdi,r14
    0x2200e99: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2200d80";
}
// XP2 pending 0x2200ea0
const char * GameCore::Definition::Improvement_ValidTerrainCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2200ea0: lea    rax,[rip+0xc3c824]        # 2e3d6cb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7aab>
    0x2200ea7: ret
    */
    throw "TODO: reconstruct 0x2200ea0";
}
// XP2 pending 0x2200eb0
const char * GameCore::Definition::Improvement_ValidTerrainCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2200eb0: lea    rax,[rip+0xc3c843]        # 2e3d6fa <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7ada>
    0x2200eb7: ret
    */
    throw "TODO: reconstruct 0x2200eb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidTerrainImprovementReferencePropertyBuilder
// XP2 pending 0x2298ed0
const char * GameCore::Definition::Improvement_ValidTerrainImprovementReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2298ed0: lea    rax,[rip+0xbb766e]        # 2e50545 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1a925>
    0x2298ed7: ret
    */
    throw "TODO: reconstruct 0x2298ed0";
}
// XP2 pending 0x2298f10
void GameCore::Definition::Improvement_ValidTerrainImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidTerrain * improvement_ValidTerrain, const GameCore::Definition::Improvement * improvementReference) {
    /* XP2 assembly
    0x2298f10: jmp    1f10e80 <GameCore::Definition::Improvement_ValidTerrain::SetImprovementReference(GameCore::Definition::Improvement const*)@plt>
    */
    throw "TODO: reconstruct 0x2298f10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder
// XP2 pending 0x2298f30
const char * GameCore::Definition::Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2298f30: lea    rax,[rip+0xbb76bd]        # 2e505f4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1a9d4>
    0x2298f37: ret
    */
    throw "TODO: reconstruct 0x2298f30";
}
// XP2 pending 0x2298f40
void GameCore::Definition::Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidTerrain * improvement_ValidTerrain, const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x2298f40: jmp    1f70f50 <GameCore::Definition::Improvement_ValidTerrain::SetPrereqCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    throw "TODO: reconstruct 0x2298f40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidTerrainPrereqTechReferencePropertyBuilder
// XP2 pending 0x2298f60
const char * GameCore::Definition::Improvement_ValidTerrainPrereqTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2298f60: lea    rax,[rip+0xbb772c]        # 2e50693 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1aa73>
    0x2298f67: ret
    */
    throw "TODO: reconstruct 0x2298f60";
}
// XP2 pending 0x2298f70
void GameCore::Definition::Improvement_ValidTerrainPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidTerrain * improvement_ValidTerrain, const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2298f70: jmp    1e988b0 <GameCore::Definition::Improvement_ValidTerrain::SetPrereqTechReference(GameCore::Definition::Technology const*)@plt>
    */
    throw "TODO: reconstruct 0x2298f70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidTerrainTerrainReferencePropertyBuilder
// XP2 pending 0x2298f90
const char * GameCore::Definition::Improvement_ValidTerrainTerrainReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2298f90: lea    rax,[rip+0xbb77a5]        # 2e5073c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ab1c>
    0x2298f97: ret
    */
    throw "TODO: reconstruct 0x2298f90";
}
// XP2 pending 0x2298fa0
void GameCore::Definition::Improvement_ValidTerrainTerrainReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidTerrain * improvement_ValidTerrain, const GameCore::Definition::Terrain * terrainReference) {
    /* XP2 assembly
    0x2298fa0: jmp    1e2cb80 <GameCore::Definition::Improvement_ValidTerrain::SetTerrainReference(GameCore::Definition::Terrain const*)@plt>
    */
    throw "TODO: reconstruct 0x2298fa0";
}
#endif // XP2 scaffold
