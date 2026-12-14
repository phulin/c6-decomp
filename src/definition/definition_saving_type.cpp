
#if 0 // XP2 scaffold
// GameCore::Definition::SavingType
// XP2 pending 0x226dbc0
GameCore::Definition::SavingType::SavingType() {
    /* XP2 assembly
    0x226dbc0: push   r14
    0x226dbc2: push   rbx
    0x226dbc3: push   rax
    0x226dbc4: mov    rbx,rdi
    0x226dbc7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226dbcc: mov    rax,QWORD PTR [rip+0x189d9bd]        # 3b0b590 <vtable for GameCore::Definition::SavingType+0xe40e8>
    0x226dbd3: add    rax,0x10
    0x226dbd7: mov    QWORD PTR [rbx],rax
    0x226dbda: lea    rdi,[rbx+0x20]
    0x226dbde: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226dbe3: add    rsp,0x8
    0x226dbe7: pop    rbx
    0x226dbe8: pop    r14
    0x226dbea: ret
    0x226dbeb: mov    r14,rax
    0x226dbee: mov    rdi,rbx
    0x226dbf1: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226dbf6: mov    rdi,r14
    0x226dbf9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226dbc0";
}
// XP2 pending 0x2280170
GameCore::Definition::SavingType::~SavingType() {
    /* XP2 assembly
    0x2280170: push   rbx
    0x2280171: mov    rbx,rdi
    0x2280174: mov    rax,QWORD PTR [rip+0x188b415]        # 3b0b590 <vtable for GameCore::Definition::SavingType+0xe40e8>
    0x228017b: add    rax,0x10
    0x228017f: mov    QWORD PTR [rbx],rax
    0x2280182: lea    rdi,[rbx+0x20]
    0x2280186: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228018b: mov    rdi,rbx
    0x228018e: pop    rbx
    0x228018f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2280170";
}
// XP2 pending 0x22801a0
GameCore::Definition::SavingType::~SavingType() {
    /* XP2 assembly
    0x22801a0: push   rbx
    0x22801a1: mov    rbx,rdi
    0x22801a4: call   1eb9b60 <GameCore::Definition::SavingType::~SavingType()@plt>
    0x22801a9: mov    rdi,rbx
    0x22801ac: pop    rbx
    0x22801ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x22801a0";
}
// XP2 pending 0x210d560
int32 GameCore::Definition::SavingType::GetDatabaseRowId() const {
    /* XP2 assembly
    0x210d560: mov    eax,DWORD PTR [rdi+0x10]
    0x210d563: ret
    */
    throw "TODO: reconstruct 0x210d560";
}
// XP2 pending 0x226dc00
void GameCore::Definition::SavingType::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x226dc00: mov    DWORD PTR [rdi+0x10],esi
    0x226dc03: ret
    */
    throw "TODO: reconstruct 0x226dc00";
}
// XP2 pending 0x210d550
uint32 GameCore::Definition::SavingType::GetCollectionIndex() const {
    /* XP2 assembly
    0x210d550: mov    eax,DWORD PTR [rdi+0x14]
    0x210d553: ret
    */
    throw "TODO: reconstruct 0x210d550";
}
// XP2 pending 0x23020d0
void GameCore::Definition::SavingType::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x23020d0: mov    DWORD PTR [rdi+0x14],esi
    0x23020d3: ret
    */
    throw "TODO: reconstruct 0x23020d0";
}
// XP2 pending 0x23025f0
uint32 GameCore::Definition::SavingType::GetTypeHash() const {
    /* XP2 assembly
    0x23025f0: mov    eax,DWORD PTR [rdi+0x18]
    0x23025f3: ret
    */
    throw "TODO: reconstruct 0x23025f0";
}
// XP2 pending 0x231e1f0
const char * GameCore::Definition::SavingType::GetTypeName() const {
    /* XP2 assembly
    0x231e1f0: add    rdi,0x20
    0x231e1f4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231e1f0";
}
// XP2 pending 0x2216ec0
void GameCore::Definition::SavingType::SetSavingType(const char * savingType) {
    /* XP2 assembly
    0x2216ec0: push   r14
    0x2216ec2: push   rbx
    0x2216ec3: push   rax
    0x2216ec4: mov    rbx,rsi
    0x2216ec7: mov    r14,rdi
    0x2216eca: lea    rdi,[r14+0x20]
    0x2216ece: test   rbx,rbx
    0x2216ed1: je     2216ee5
    0x2216ed3: mov    rsi,rbx
    0x2216ed6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2216edb: mov    rdi,rbx
    0x2216ede: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2216ee3: jmp    2216eec
    0x2216ee5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2216eea: xor    eax,eax
    0x2216eec: mov    DWORD PTR [r14+0x18],eax
    0x2216ef0: add    rsp,0x8
    0x2216ef4: pop    rbx
    0x2216ef5: pop    r14
    0x2216ef7: ret
    */
    throw "TODO: reconstruct 0x2216ec0";
}
// XP2 pending 0x231e1c0
void GameCore::Definition::SavingType::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231e1c0: push   r14
    0x231e1c2: push   rbx
    0x231e1c3: push   rax
    0x231e1c4: mov    r14,rsi
    0x231e1c7: mov    rbx,rdi
    0x231e1ca: call   1ecb380 <GameCore::Definition::SavingType::GetTypeName() const@plt>
    0x231e1cf: mov    rdi,rbx
    0x231e1d2: mov    rsi,r14
    0x231e1d5: mov    rdx,rax
    0x231e1d8: add    rsp,0x8
    0x231e1dc: pop    rbx
    0x231e1dd: pop    r14
    0x231e1df: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231e1c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::SavingTypeCollectionBuilder
// XP2 pending 0x2216f00
GameCore::Definition::SavingType * GameCore::Definition::SavingTypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2216f00: push   r14
    0x2216f02: push   rbx
    0x2216f03: push   rax
    0x2216f04: mov    r14,rdi
    0x2216f07: mov    edi,0x28
    0x2216f0c: call   1e72570 <operator new(unsigned long)@plt>
    0x2216f11: mov    rbx,rax
    0x2216f14: xorps  xmm0,xmm0
    0x2216f17: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2216f1b: movaps XMMWORD PTR [rbx],xmm0
    0x2216f1e: mov    QWORD PTR [rbx+0x20],0x0
    0x2216f26: mov    rdi,rbx
    0x2216f29: call   1e8c8d0 <GameCore::Definition::SavingType::SavingType()@plt>
    0x2216f2e: mov    rax,QWORD PTR [r14]
    0x2216f31: xor    esi,esi
    0x2216f33: mov    rdi,r14
    0x2216f36: call   QWORD PTR [rax+0xf8]
    0x2216f3c: mov    rdi,rbx
    0x2216f3f: mov    esi,eax
    0x2216f41: call   1e06dc0 <GameCore::Definition::SavingType::SetDatabaseRowId(int)@plt>
    0x2216f46: mov    rax,QWORD PTR [r14]
    0x2216f49: mov    esi,0x1
    0x2216f4e: mov    rdi,r14
    0x2216f51: call   QWORD PTR [rax+0xe8]
    0x2216f57: mov    rdi,rbx
    0x2216f5a: mov    rsi,rax
    0x2216f5d: call   1f51aa0 <GameCore::Definition::SavingType::SetSavingType(char const*)@plt>
    0x2216f62: mov    rax,rbx
    0x2216f65: add    rsp,0x8
    0x2216f69: pop    rbx
    0x2216f6a: pop    r14
    0x2216f6c: ret
    0x2216f6d: mov    r14,rax
    0x2216f70: mov    rdi,rbx
    0x2216f73: call   1e79f60 <operator delete(void*)@plt>
    0x2216f78: mov    rdi,r14
    0x2216f7b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2216f00";
}
// XP2 pending 0x2216f80
const char * GameCore::Definition::SavingTypeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2216f80: lea    rax,[rip+0xc2a238]        # 2e411bf <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb59f>
    0x2216f87: ret
    */
    throw "TODO: reconstruct 0x2216f80";
}
// XP2 pending 0x2216f90
const char * GameCore::Definition::SavingTypeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2216f90: lea    rax,[rip+0xc2a249]        # 2e411e0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb5c0>
    0x2216f97: ret
    */
    throw "TODO: reconstruct 0x2216f90";
}
#endif // XP2 scaffold
