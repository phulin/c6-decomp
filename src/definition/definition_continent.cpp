
#if 0 // XP2 scaffold
// GameCore::Definition::Continent
// XP2 pending 0x222b430
GameCore::Definition::Continent::Continent() {
    /* XP2 assembly
    0x222b430: push   r15
    0x222b432: push   r14
    0x222b434: push   rbx
    0x222b435: mov    rbx,rdi
    0x222b438: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222b43d: mov    rax,QWORD PTR [rip+0x18f078c]        # 3b1bbd0 <vtable for GameCore::Definition::Continent+0xf78a8>
    0x222b444: add    rax,0x10
    0x222b448: mov    QWORD PTR [rbx],rax
    0x222b44b: lea    r14,[rbx+0x20]
    0x222b44f: mov    rdi,r14
    0x222b452: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222b457: lea    rdi,[rbx+0x28]
    0x222b45b: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222b460: pop    rbx
    0x222b461: pop    r14
    0x222b463: pop    r15
    0x222b465: ret
    0x222b466: mov    r15,rax
    0x222b469: mov    rdi,r14
    0x222b46c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222b471: jmp    222b476
    0x222b473: mov    r15,rax
    0x222b476: mov    rdi,rbx
    0x222b479: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222b47e: mov    rdi,r15
    0x222b481: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222b430";
}
// XP2 pending 0x227a3d0
GameCore::Definition::Continent::~Continent() {
    /* XP2 assembly
    0x227a3d0: push   rbx
    0x227a3d1: mov    rbx,rdi
    0x227a3d4: mov    rax,QWORD PTR [rip+0x18a17f5]        # 3b1bbd0 <vtable for GameCore::Definition::Continent+0xf78a8>
    0x227a3db: add    rax,0x10
    0x227a3df: mov    QWORD PTR [rbx],rax
    0x227a3e2: lea    rdi,[rbx+0x28]
    0x227a3e6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a3eb: lea    rdi,[rbx+0x20]
    0x227a3ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a3f4: mov    rdi,rbx
    0x227a3f7: pop    rbx
    0x227a3f8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227a3d0";
}
// XP2 pending 0x227a400
GameCore::Definition::Continent::~Continent() {
    /* XP2 assembly
    0x227a400: push   rbx
    0x227a401: mov    rbx,rdi
    0x227a404: call   1ecafc0 <GameCore::Definition::Continent::~Continent()@plt>
    0x227a409: mov    rdi,rbx
    0x227a40c: pop    rbx
    0x227a40d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227a400";
}
// XP2 pending 0x222b490
void GameCore::Definition::Continent::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x222b490: mov    DWORD PTR [rdi+0x10],esi
    0x222b493: ret
    */
    throw "TODO: reconstruct 0x222b490";
}
// XP2 pending 0x22ba790
void GameCore::Definition::Continent::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22ba790: mov    DWORD PTR [rdi+0x14],esi
    0x22ba793: ret
    */
    throw "TODO: reconstruct 0x22ba790";
}
// XP2 pending 0x231b5a0
const char * GameCore::Definition::Continent::GetTypeName() const {
    /* XP2 assembly
    0x231b5a0: add    rdi,0x20
    0x231b5a4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231b5a0";
}
// XP2 pending 0x21f0ef0
void GameCore::Definition::Continent::SetContinentType(const char * continentType) {
    /* XP2 assembly
    0x21f0ef0: push   r14
    0x21f0ef2: push   rbx
    0x21f0ef3: push   rax
    0x21f0ef4: mov    rbx,rsi
    0x21f0ef7: mov    r14,rdi
    0x21f0efa: lea    rdi,[r14+0x20]
    0x21f0efe: test   rbx,rbx
    0x21f0f01: je     21f0f15
    0x21f0f03: mov    rsi,rbx
    0x21f0f06: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f0f0b: mov    rdi,rbx
    0x21f0f0e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f0f13: jmp    21f0f1c
    0x21f0f15: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f0f1a: xor    eax,eax
    0x21f0f1c: mov    DWORD PTR [r14+0x18],eax
    0x21f0f20: add    rsp,0x8
    0x21f0f24: pop    rbx
    0x21f0f25: pop    r14
    0x21f0f27: ret
    */
    throw "TODO: reconstruct 0x21f0ef0";
}
// XP2 pending 0x21f0f30
void GameCore::Definition::Continent::SetDescription(const char * description) {
    /* XP2 assembly
    0x21f0f30: push   r14
    0x21f0f32: push   rbx
    0x21f0f33: push   rax
    0x21f0f34: mov    rbx,rdi
    0x21f0f37: test   rsi,rsi
    0x21f0f3a: je     21f0f66
    0x21f0f3c: mov    r14,rsp
    0x21f0f3f: mov    rdi,r14
    0x21f0f42: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f0f47: add    rbx,0x28
    0x21f0f4b: mov    rdi,rbx
    0x21f0f4e: mov    rsi,r14
    0x21f0f51: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f0f56: mov    rdi,rsp
    0x21f0f59: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f0f5e: add    rsp,0x8
    0x21f0f62: pop    rbx
    0x21f0f63: pop    r14
    0x21f0f65: ret
    0x21f0f66: add    rbx,0x28
    0x21f0f6a: mov    rdi,rbx
    0x21f0f6d: add    rsp,0x8
    0x21f0f71: pop    rbx
    0x21f0f72: pop    r14
    0x21f0f74: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f0f79: mov    rbx,rax
    0x21f0f7c: mov    rdi,rsp
    0x21f0f7f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f0f84: mov    rdi,rbx
    0x21f0f87: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f0f30";
}
// XP2 pending 0x231b570
void GameCore::Definition::Continent::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b570: push   r14
    0x231b572: push   rbx
    0x231b573: push   rax
    0x231b574: mov    r14,rsi
    0x231b577: mov    rbx,rdi
    0x231b57a: call   1ed6470 <GameCore::Definition::Continent::GetTypeName() const@plt>
    0x231b57f: mov    rdi,rbx
    0x231b582: mov    rsi,r14
    0x231b585: mov    rdx,rax
    0x231b588: add    rsp,0x8
    0x231b58c: pop    rbx
    0x231b58d: pop    r14
    0x231b58f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231b570";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ContinentCollectionBuilder
// XP2 pending 0x21f0f90
GameCore::Definition::Continent * GameCore::Definition::ContinentCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f0f90: push   r14
    0x21f0f92: push   rbx
    0x21f0f93: push   rax
    0x21f0f94: mov    r14,rdi
    0x21f0f97: mov    edi,0x38
    0x21f0f9c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f0fa1: mov    rbx,rax
    0x21f0fa4: xorps  xmm0,xmm0
    0x21f0fa7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f0fab: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f0faf: movaps XMMWORD PTR [rbx],xmm0
    0x21f0fb2: mov    QWORD PTR [rbx+0x30],0x0
    0x21f0fba: mov    rdi,rbx
    0x21f0fbd: call   1e6e550 <GameCore::Definition::Continent::Continent()@plt>
    0x21f0fc2: mov    rax,QWORD PTR [r14]
    0x21f0fc5: xor    esi,esi
    0x21f0fc7: mov    rdi,r14
    0x21f0fca: call   QWORD PTR [rax+0xf8]
    0x21f0fd0: mov    rdi,rbx
    0x21f0fd3: mov    esi,eax
    0x21f0fd5: call   1f02890 <GameCore::Definition::Continent::SetDatabaseRowId(int)@plt>
    0x21f0fda: mov    rax,QWORD PTR [r14]
    0x21f0fdd: mov    esi,0x1
    0x21f0fe2: mov    rdi,r14
    0x21f0fe5: call   QWORD PTR [rax+0xe8]
    0x21f0feb: mov    rdi,rbx
    0x21f0fee: mov    rsi,rax
    0x21f0ff1: call   1ee9e50 <GameCore::Definition::Continent::SetContinentType(char const*)@plt>
    0x21f0ff6: mov    rax,QWORD PTR [r14]
    0x21f0ff9: mov    esi,0x2
    0x21f0ffe: mov    rdi,r14
    0x21f1001: call   QWORD PTR [rax+0xd0]
    0x21f1007: cmp    eax,0x5
    0x21f100a: jne    21f1013
    0x21f100c: xor    esi,esi
    0x21f100e: mov    rdi,rbx
    0x21f1011: jmp    21f102a
    0x21f1013: mov    rax,QWORD PTR [r14]
    0x21f1016: mov    esi,0x2
    0x21f101b: mov    rdi,r14
    0x21f101e: call   QWORD PTR [rax+0xe8]
    0x21f1024: mov    rdi,rbx
    0x21f1027: mov    rsi,rax
    0x21f102a: call   1e2d870 <GameCore::Definition::Continent::SetDescription(char const*)@plt>
    0x21f102f: mov    rax,rbx
    0x21f1032: add    rsp,0x8
    0x21f1036: pop    rbx
    0x21f1037: pop    r14
    0x21f1039: ret
    0x21f103a: mov    r14,rax
    0x21f103d: mov    rdi,rbx
    0x21f1040: call   1e79f60 <operator delete(void*)@plt>
    0x21f1045: mov    rdi,r14
    0x21f1048: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f0f90";
}
// XP2 pending 0x21f1050
const char * GameCore::Definition::ContinentCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f1050: lea    rax,[rip+0xc47720]        # 2e38777 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2b57>
    0x21f1057: ret
    */
    throw "TODO: reconstruct 0x21f1050";
}
// XP2 pending 0x21f1060
const char * GameCore::Definition::ContinentCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f1060: lea    rax,[rip+0xc47730]        # 2e38797 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2b77>
    0x21f1067: ret
    */
    throw "TODO: reconstruct 0x21f1060";
}
#endif // XP2 scaffold
