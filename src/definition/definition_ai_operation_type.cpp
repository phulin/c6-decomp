
#if 0 // XP2 scaffold
// GameCore::Definition::AiOperationType
// XP2 pending 0x22217b0
GameCore::Definition::AiOperationType::AiOperationType() {
    /* XP2 assembly
    0x22217b0: push   r14
    0x22217b2: push   rbx
    0x22217b3: push   rax
    0x22217b4: mov    rbx,rdi
    0x22217b7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22217bc: mov    rax,QWORD PTR [rip+0x18f13ad]        # 3b12b70 <vtable for GameCore::Definition::AiOperationType+0xef588>
    0x22217c3: add    rax,0x10
    0x22217c7: mov    QWORD PTR [rbx],rax
    0x22217ca: lea    rdi,[rbx+0x20]
    0x22217ce: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22217d3: add    rsp,0x8
    0x22217d7: pop    rbx
    0x22217d8: pop    r14
    0x22217da: ret
    0x22217db: mov    r14,rax
    0x22217de: mov    rdi,rbx
    0x22217e1: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22217e6: mov    rdi,r14
    0x22217e9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22217b0";
}
// XP2 pending 0x22784c0
GameCore::Definition::AiOperationType::~AiOperationType() {
    /* XP2 assembly
    0x22784c0: push   rbx
    0x22784c1: mov    rbx,rdi
    0x22784c4: mov    rax,QWORD PTR [rip+0x189a6a5]        # 3b12b70 <vtable for GameCore::Definition::AiOperationType+0xef588>
    0x22784cb: add    rax,0x10
    0x22784cf: mov    QWORD PTR [rbx],rax
    0x22784d2: lea    rdi,[rbx+0x20]
    0x22784d6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22784db: mov    rdi,rbx
    0x22784de: pop    rbx
    0x22784df: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x22784c0";
}
// XP2 pending 0x22784f0
GameCore::Definition::AiOperationType::~AiOperationType() {
    /* XP2 assembly
    0x22784f0: push   rbx
    0x22784f1: mov    rbx,rdi
    0x22784f4: call   1f0a570 <GameCore::Definition::AiOperationType::~AiOperationType()@plt>
    0x22784f9: mov    rdi,rbx
    0x22784fc: pop    rbx
    0x22784fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x22784f0";
}
// XP2 pending 0x21143b0
int32 GameCore::Definition::AiOperationType::GetDatabaseRowId() const {
    /* XP2 assembly
    0x21143b0: mov    eax,DWORD PTR [rdi+0x10]
    0x21143b3: ret
    */
    throw "TODO: reconstruct 0x21143b0";
}
// XP2 pending 0x22217f0
void GameCore::Definition::AiOperationType::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22217f0: mov    DWORD PTR [rdi+0x10],esi
    0x22217f3: ret
    */
    throw "TODO: reconstruct 0x22217f0";
}
// XP2 pending 0x22a9280
void GameCore::Definition::AiOperationType::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22a9280: mov    DWORD PTR [rdi+0x14],esi
    0x22a9283: ret
    */
    throw "TODO: reconstruct 0x22a9280";
}
// XP2 pending 0x231ab20
const char * GameCore::Definition::AiOperationType::GetTypeName() const {
    /* XP2 assembly
    0x231ab20: add    rdi,0x20
    0x231ab24: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231ab20";
}
// XP2 pending 0x21e8bf0
void GameCore::Definition::AiOperationType::SetOperationType(const char * operationType) {
    /* XP2 assembly
    0x21e8bf0: push   r14
    0x21e8bf2: push   rbx
    0x21e8bf3: push   rax
    0x21e8bf4: mov    rbx,rsi
    0x21e8bf7: mov    r14,rdi
    0x21e8bfa: lea    rdi,[r14+0x20]
    0x21e8bfe: test   rbx,rbx
    0x21e8c01: je     21e8c15
    0x21e8c03: mov    rsi,rbx
    0x21e8c06: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e8c0b: mov    rdi,rbx
    0x21e8c0e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21e8c13: jmp    21e8c1c
    0x21e8c15: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21e8c1a: xor    eax,eax
    0x21e8c1c: mov    DWORD PTR [r14+0x18],eax
    0x21e8c20: add    rsp,0x8
    0x21e8c24: pop    rbx
    0x21e8c25: pop    r14
    0x21e8c27: ret
    */
    throw "TODO: reconstruct 0x21e8bf0";
}
// XP2 pending 0x206ddd0
int32 GameCore::Definition::AiOperationType::GetValue() const {
    /* XP2 assembly
    0x206ddd0: mov    eax,DWORD PTR [rdi+0x1c]
    0x206ddd3: ret
    */
    throw "TODO: reconstruct 0x206ddd0";
}
// XP2 pending 0x2221800
void GameCore::Definition::AiOperationType::SetValue(int32 value) {
    /* XP2 assembly
    0x2221800: mov    DWORD PTR [rdi+0x1c],esi
    0x2221803: ret
    */
    throw "TODO: reconstruct 0x2221800";
}
// XP2 pending 0x231aaf0
void GameCore::Definition::AiOperationType::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231aaf0: push   r14
    0x231aaf2: push   rbx
    0x231aaf3: push   rax
    0x231aaf4: mov    r14,rsi
    0x231aaf7: mov    rbx,rdi
    0x231aafa: call   1e3df90 <GameCore::Definition::AiOperationType::GetTypeName() const@plt>
    0x231aaff: mov    rdi,rbx
    0x231ab02: mov    rsi,r14
    0x231ab05: mov    rdx,rax
    0x231ab08: add    rsp,0x8
    0x231ab0c: pop    rbx
    0x231ab0d: pop    r14
    0x231ab0f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231aaf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AiOperationTypeCollectionBuilder
// XP2 pending 0x21e8c30
GameCore::Definition::AiOperationType * GameCore::Definition::AiOperationTypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21e8c30: push   r14
    0x21e8c32: push   rbx
    0x21e8c33: push   rax
    0x21e8c34: mov    r14,rdi
    0x21e8c37: mov    edi,0x28
    0x21e8c3c: call   1e72570 <operator new(unsigned long)@plt>
    0x21e8c41: mov    rbx,rax
    0x21e8c44: xorps  xmm0,xmm0
    0x21e8c47: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21e8c4b: movaps XMMWORD PTR [rbx],xmm0
    0x21e8c4e: mov    QWORD PTR [rbx+0x20],0x0
    0x21e8c56: mov    rdi,rbx
    0x21e8c59: call   1f0c070 <GameCore::Definition::AiOperationType::AiOperationType()@plt>
    0x21e8c5e: mov    rax,QWORD PTR [r14]
    0x21e8c61: xor    esi,esi
    0x21e8c63: mov    rdi,r14
    0x21e8c66: call   QWORD PTR [rax+0xf8]
    0x21e8c6c: mov    rdi,rbx
    0x21e8c6f: mov    esi,eax
    0x21e8c71: call   1e73c10 <GameCore::Definition::AiOperationType::SetDatabaseRowId(int)@plt>
    0x21e8c76: mov    rax,QWORD PTR [r14]
    0x21e8c79: mov    esi,0x1
    0x21e8c7e: mov    rdi,r14
    0x21e8c81: call   QWORD PTR [rax+0xe8]
    0x21e8c87: mov    rdi,rbx
    0x21e8c8a: mov    rsi,rax
    0x21e8c8d: call   1f5c930 <GameCore::Definition::AiOperationType::SetOperationType(char const*)@plt>
    0x21e8c92: mov    rax,QWORD PTR [r14]
    0x21e8c95: mov    esi,0x2
    0x21e8c9a: mov    rdi,r14
    0x21e8c9d: call   QWORD PTR [rax+0xf8]
    0x21e8ca3: mov    rdi,rbx
    0x21e8ca6: mov    esi,eax
    0x21e8ca8: call   1e5ad80 <GameCore::Definition::AiOperationType::SetValue(int)@plt>
    0x21e8cad: mov    rax,rbx
    0x21e8cb0: add    rsp,0x8
    0x21e8cb4: pop    rbx
    0x21e8cb5: pop    r14
    0x21e8cb7: ret
    0x21e8cb8: mov    r14,rax
    0x21e8cbb: mov    rdi,rbx
    0x21e8cbe: call   1e79f60 <operator delete(void*)@plt>
    0x21e8cc3: mov    rdi,r14
    0x21e8cc6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e8c30";
}
// XP2 pending 0x21e8cd0
const char * GameCore::Definition::AiOperationTypeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21e8cd0: lea    rax,[rip+0xc4d5c5]        # 2e3629c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x67c>
    0x21e8cd7: ret
    */
    throw "TODO: reconstruct 0x21e8cd0";
}
// XP2 pending 0x21e8ce0
const char * GameCore::Definition::AiOperationTypeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21e8ce0: lea    rax,[rip+0xc4d5db]        # 2e362c2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6a2>
    0x21e8ce7: ret
    */
    throw "TODO: reconstruct 0x21e8ce0";
}
#endif // XP2 scaffold
