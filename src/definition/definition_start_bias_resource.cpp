
#if 0 // XP2 scaffold
// GameCore::Definition::StartBiasResource
// XP2 pending 0x226e790
GameCore::Definition::StartBiasResource::StartBiasResource() {
    /* XP2 assembly
    0x226e790: push   r15
    0x226e792: push   r14
    0x226e794: push   rbx
    0x226e795: mov    rbx,rdi
    0x226e798: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226e79d: mov    rax,QWORD PTR [rip+0x189f28c]        # 3b0da30 <vtable for GameCore::Definition::StartBiasResource+0xe6388>
    0x226e7a4: add    rax,0x10
    0x226e7a8: mov    QWORD PTR [rbx],rax
    0x226e7ab: lea    r14,[rbx+0x20]
    0x226e7af: mov    rdi,r14
    0x226e7b2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226e7b7: lea    rdi,[rbx+0x28]
    0x226e7bb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226e7c0: pop    rbx
    0x226e7c1: pop    r14
    0x226e7c3: pop    r15
    0x226e7c5: ret
    0x226e7c6: mov    r15,rax
    0x226e7c9: mov    rdi,r14
    0x226e7cc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226e7d1: jmp    226e7d6
    0x226e7d3: mov    r15,rax
    0x226e7d6: mov    rdi,rbx
    0x226e7d9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226e7de: mov    rdi,r15
    0x226e7e1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226e790";
}
// XP2 pending 0x22804a0
GameCore::Definition::StartBiasResource::~StartBiasResource() {
    /* XP2 assembly
    0x22804a0: push   rbx
    0x22804a1: mov    rbx,rdi
    0x22804a4: mov    rax,QWORD PTR [rip+0x188d585]        # 3b0da30 <vtable for GameCore::Definition::StartBiasResource+0xe6388>
    0x22804ab: add    rax,0x10
    0x22804af: mov    QWORD PTR [rbx],rax
    0x22804b2: lea    rdi,[rbx+0x28]
    0x22804b6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22804bb: lea    rdi,[rbx+0x20]
    0x22804bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22804c4: mov    rdi,rbx
    0x22804c7: pop    rbx
    0x22804c8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x22804a0";
}
// XP2 pending 0x22804d0
GameCore::Definition::StartBiasResource::~StartBiasResource() {
    /* XP2 assembly
    0x22804d0: push   rbx
    0x22804d1: mov    rbx,rdi
    0x22804d4: call   1e894a0 <GameCore::Definition::StartBiasResource::~StartBiasResource()@plt>
    0x22804d9: mov    rdi,rbx
    0x22804dc: pop    rbx
    0x22804dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x22804d0";
}
// XP2 pending 0x228a5a0
int32 GameCore::Definition::StartBiasResource::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228a5a0: mov    eax,DWORD PTR [rdi+0x10]
    0x228a5a3: ret
    */
    throw "TODO: reconstruct 0x228a5a0";
}
// XP2 pending 0x226e7f0
void GameCore::Definition::StartBiasResource::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x226e7f0: mov    DWORD PTR [rdi+0x10],esi
    0x226e7f3: ret
    */
    throw "TODO: reconstruct 0x226e7f0";
}
// XP2 pending 0x23057a0
void GameCore::Definition::StartBiasResource::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x23057a0: mov    DWORD PTR [rdi+0x14],esi
    0x23057a3: ret
    */
    throw "TODO: reconstruct 0x23057a0";
}
// XP2 pending 0x2217d40
void GameCore::Definition::StartBiasResource::SetCivilizationType(const char * civilizationType) {
    /* XP2 assembly
    0x2217d40: push   r14
    0x2217d42: push   rbx
    0x2217d43: push   rax
    0x2217d44: mov    rbx,rsi
    0x2217d47: mov    r14,rdi
    0x2217d4a: lea    rdi,[r14+0x20]
    0x2217d4e: test   rbx,rbx
    0x2217d51: je     2217d65
    0x2217d53: mov    rsi,rbx
    0x2217d56: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2217d5b: mov    rdi,rbx
    0x2217d5e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2217d63: jmp    2217d6c
    0x2217d65: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2217d6a: xor    eax,eax
    0x2217d6c: mov    DWORD PTR [r14+0x18],eax
    0x2217d70: add    rsp,0x8
    0x2217d74: pop    rbx
    0x2217d75: pop    r14
    0x2217d77: ret
    */
    throw "TODO: reconstruct 0x2217d40";
}
// XP2 pending 0x2217d80
void GameCore::Definition::StartBiasResource::SetResourceType(const char * resourceType) {
    /* XP2 assembly
    0x2217d80: add    rdi,0x28
    0x2217d84: test   rsi,rsi
    0x2217d87: je     2217d8e
    0x2217d89: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2217d8e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2217d80";
}
// XP2 pending 0x226e800
void GameCore::Definition::StartBiasResource::SetTier(int32 tier) {
    /* XP2 assembly
    0x226e800: mov    DWORD PTR [rdi+0x1c],esi
    0x226e803: ret
    */
    throw "TODO: reconstruct 0x226e800";
}
// XP2 pending 0x2320ff0
void GameCore::Definition::StartBiasResource::SetCivilizationReference(const GameCore::Definition::Civilization * civilizationReference) {
    /* XP2 assembly
    0x2320ff0: mov    QWORD PTR [rdi+0x30],rsi
    0x2320ff4: ret
    */
    throw "TODO: reconstruct 0x2320ff0";
}
// XP2 pending 0x2321020
void GameCore::Definition::StartBiasResource::SetResourceReference(const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x2321020: mov    QWORD PTR [rdi+0x38],rsi
    0x2321024: ret
    */
    throw "TODO: reconstruct 0x2321020";
}
// XP2 pending 0x231e480
void GameCore::Definition::StartBiasResource::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e480: ret
    */
    throw "TODO: reconstruct 0x231e480";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartBiasResourceCivilizationReferencePropertyBuilder
// XP2 pending 0x2320fd0
const char * GameCore::Definition::StartBiasResourceCivilizationReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2320fd0: lea    rax,[rip+0xb34525]        # 2e554fc <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f8dc>
    0x2320fd7: ret
    */
    throw "TODO: reconstruct 0x2320fd0";
}
// XP2 pending 0x2320fe0
void GameCore::Definition::StartBiasResourceCivilizationReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartBiasResource * startBiasResource, const GameCore::Definition::Civilization * civilizationReference) {
    /* XP2 assembly
    0x2320fe0: jmp    1ea96f0 <GameCore::Definition::StartBiasResource::SetCivilizationReference(GameCore::Definition::Civilization const*)@plt>
    */
    throw "TODO: reconstruct 0x2320fe0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartBiasResourceCollectionBuilder
// XP2 pending 0x2217da0
GameCore::Definition::StartBiasResource * GameCore::Definition::StartBiasResourceCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2217da0: push   r14
    0x2217da2: push   rbx
    0x2217da3: push   rax
    0x2217da4: mov    r14,rdi
    0x2217da7: mov    edi,0x40
    0x2217dac: call   1e72570 <operator new(unsigned long)@plt>
    0x2217db1: mov    rbx,rax
    0x2217db4: xorps  xmm0,xmm0
    0x2217db7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2217dbb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2217dbf: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2217dc3: movaps XMMWORD PTR [rbx],xmm0
    0x2217dc6: mov    rdi,rbx
    0x2217dc9: call   1f0d580 <GameCore::Definition::StartBiasResource::StartBiasResource()@plt>
    0x2217dce: mov    rax,QWORD PTR [r14]
    0x2217dd1: xor    esi,esi
    0x2217dd3: mov    rdi,r14
    0x2217dd6: call   QWORD PTR [rax+0xf8]
    0x2217ddc: mov    rdi,rbx
    0x2217ddf: mov    esi,eax
    0x2217de1: call   1f3d3f0 <GameCore::Definition::StartBiasResource::SetDatabaseRowId(int)@plt>
    0x2217de6: mov    rax,QWORD PTR [r14]
    0x2217de9: mov    esi,0x1
    0x2217dee: mov    rdi,r14
    0x2217df1: call   QWORD PTR [rax+0xe8]
    0x2217df7: mov    rdi,rbx
    0x2217dfa: mov    rsi,rax
    0x2217dfd: call   1f55790 <GameCore::Definition::StartBiasResource::SetCivilizationType(char const*)@plt>
    0x2217e02: mov    rax,QWORD PTR [r14]
    0x2217e05: mov    esi,0x2
    0x2217e0a: mov    rdi,r14
    0x2217e0d: call   QWORD PTR [rax+0xe8]
    0x2217e13: mov    rdi,rbx
    0x2217e16: mov    rsi,rax
    0x2217e19: call   1f8bab0 <GameCore::Definition::StartBiasResource::SetResourceType(char const*)@plt>
    0x2217e1e: mov    rax,QWORD PTR [r14]
    0x2217e21: mov    esi,0x3
    0x2217e26: mov    rdi,r14
    0x2217e29: call   QWORD PTR [rax+0xf8]
    0x2217e2f: mov    rdi,rbx
    0x2217e32: mov    esi,eax
    0x2217e34: call   1ed5c70 <GameCore::Definition::StartBiasResource::SetTier(int)@plt>
    0x2217e39: mov    rax,rbx
    0x2217e3c: add    rsp,0x8
    0x2217e40: pop    rbx
    0x2217e41: pop    r14
    0x2217e43: ret
    0x2217e44: mov    r14,rax
    0x2217e47: mov    rdi,rbx
    0x2217e4a: call   1e79f60 <operator delete(void*)@plt>
    0x2217e4f: mov    rdi,r14
    0x2217e52: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2217da0";
}
// XP2 pending 0x2217e60
const char * GameCore::Definition::StartBiasResourceCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2217e60: lea    rax,[rip+0xc298b2]        # 2e41719 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xbaf9>
    0x2217e67: ret
    */
    throw "TODO: reconstruct 0x2217e60";
}
// XP2 pending 0x2217e70
const char * GameCore::Definition::StartBiasResourceCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2217e70: lea    rax,[rip+0xc298ca]        # 2e41741 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xbb21>
    0x2217e77: ret
    */
    throw "TODO: reconstruct 0x2217e70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartBiasResourceResourceReferencePropertyBuilder
// XP2 pending 0x2321000
const char * GameCore::Definition::StartBiasResourceResourceReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2321000: lea    rax,[rip+0xb345a0]        # 2e555a7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f987>
    0x2321007: ret
    */
    throw "TODO: reconstruct 0x2321000";
}
// XP2 pending 0x2321010
void GameCore::Definition::StartBiasResourceResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartBiasResource * startBiasResource, const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x2321010: jmp    1e6cc90 <GameCore::Definition::StartBiasResource::SetResourceReference(GameCore::Definition::Resource const*)@plt>
    */
    throw "TODO: reconstruct 0x2321010";
}
#endif // XP2 scaffold
