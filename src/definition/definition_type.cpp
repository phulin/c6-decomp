
#if 0 // XP2 scaffold
// GameCore::Definition::Type
// XP2 pending 0x22732b0
GameCore::Definition::Type::Type() {
    /* XP2 assembly
    0x22732b0: push   r15
    0x22732b2: push   r14
    0x22732b4: push   rbx
    0x22732b5: mov    rbx,rdi
    0x22732b8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22732bd: mov    rax,QWORD PTR [rip+0x189a45c]        # 3b0d720 <vtable for GameCore::Definition::Type+0xe5978>
    0x22732c4: add    rax,0x10
    0x22732c8: mov    QWORD PTR [rbx],rax
    0x22732cb: lea    r14,[rbx+0x20]
    0x22732cf: mov    rdi,r14
    0x22732d2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22732d7: lea    rdi,[rbx+0x28]
    0x22732db: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22732e0: pop    rbx
    0x22732e1: pop    r14
    0x22732e3: pop    r15
    0x22732e5: ret
    0x22732e6: mov    r15,rax
    0x22732e9: mov    rdi,r14
    0x22732ec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22732f1: jmp    22732f6
    0x22732f3: mov    r15,rax
    0x22732f6: mov    rdi,rbx
    0x22732f9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22732fe: mov    rdi,r15
    0x2273301: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22732b0";
}
// XP2 pending 0x2281140
GameCore::Definition::Type::~Type() {
    /* XP2 assembly
    0x2281140: push   rbx
    0x2281141: mov    rbx,rdi
    0x2281144: mov    rax,QWORD PTR [rip+0x188c5d5]        # 3b0d720 <vtable for GameCore::Definition::Type+0xe5978>
    0x228114b: add    rax,0x10
    0x228114f: mov    QWORD PTR [rbx],rax
    0x2281152: lea    rdi,[rbx+0x28]
    0x2281156: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228115b: lea    rdi,[rbx+0x20]
    0x228115f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281164: mov    rdi,rbx
    0x2281167: pop    rbx
    0x2281168: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2281140";
}
// XP2 pending 0x2281170
GameCore::Definition::Type::~Type() {
    /* XP2 assembly
    0x2281170: push   rbx
    0x2281171: mov    rbx,rdi
    0x2281174: call   1f92a70 <GameCore::Definition::Type::~Type()@plt>
    0x2281179: mov    rdi,rbx
    0x228117c: pop    rbx
    0x228117d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2281170";
}
// XP2 pending 0x2273310
void GameCore::Definition::Type::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2273310: mov    DWORD PTR [rdi+0x10],esi
    0x2273313: ret
    */
    throw "TODO: reconstruct 0x2273310";
}
// XP2 pending 0x230eeb0
void GameCore::Definition::Type::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x230eeb0: mov    DWORD PTR [rdi+0x14],esi
    0x230eeb3: ret
    */
    throw "TODO: reconstruct 0x230eeb0";
}
// XP2 pending 0x230f3e0
uint32 GameCore::Definition::Type::GetTypeHash() const {
    /* XP2 assembly
    0x230f3e0: mov    eax,DWORD PTR [rdi+0x18]
    0x230f3e3: ret
    */
    throw "TODO: reconstruct 0x230f3e0";
}
// XP2 pending 0x231ec70
const char * GameCore::Definition::Type::GetTypeName() const {
    /* XP2 assembly
    0x231ec70: add    rdi,0x28
    0x231ec74: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231ec70";
}
// XP2 pending 0x2273320
void GameCore::Definition::Type::SetHash(int32 hash) {
    /* XP2 assembly
    0x2273320: mov    DWORD PTR [rdi+0x1c],esi
    0x2273323: ret
    */
    throw "TODO: reconstruct 0x2273320";
}
// XP2 pending 0x221ae00
void GameCore::Definition::Type::SetKind(const char * kind) {
    /* XP2 assembly
    0x221ae00: add    rdi,0x20
    0x221ae04: test   rsi,rsi
    0x221ae07: je     221ae0e
    0x221ae09: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221ae0e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x221ae00";
}
// XP2 pending 0x221ae20
void GameCore::Definition::Type::SetType(const char * type) {
    /* XP2 assembly
    0x221ae20: push   r14
    0x221ae22: push   rbx
    0x221ae23: push   rax
    0x221ae24: mov    rbx,rsi
    0x221ae27: mov    r14,rdi
    0x221ae2a: lea    rdi,[r14+0x28]
    0x221ae2e: test   rbx,rbx
    0x221ae31: je     221ae45
    0x221ae33: mov    rsi,rbx
    0x221ae36: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221ae3b: mov    rdi,rbx
    0x221ae3e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221ae43: jmp    221ae4c
    0x221ae45: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221ae4a: xor    eax,eax
    0x221ae4c: mov    DWORD PTR [r14+0x18],eax
    0x221ae50: add    rsp,0x8
    0x221ae54: pop    rbx
    0x221ae55: pop    r14
    0x221ae57: ret
    */
    throw "TODO: reconstruct 0x221ae20";
}
// XP2 pending 0x231ec40
void GameCore::Definition::Type::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ec40: push   r14
    0x231ec42: push   rbx
    0x231ec43: push   rax
    0x231ec44: mov    r14,rsi
    0x231ec47: mov    rbx,rdi
    0x231ec4a: call   1e79b10 <GameCore::Definition::Type::GetTypeName() const@plt>
    0x231ec4f: mov    rdi,rbx
    0x231ec52: mov    rsi,r14
    0x231ec55: mov    rdx,rax
    0x231ec58: add    rsp,0x8
    0x231ec5c: pop    rbx
    0x231ec5d: pop    r14
    0x231ec5f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231ec40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TypeCollectionBuilder
// XP2 pending 0x221ae60
GameCore::Definition::Type * GameCore::Definition::TypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221ae60: push   r14
    0x221ae62: push   rbx
    0x221ae63: push   rax
    0x221ae64: mov    r14,rdi
    0x221ae67: mov    edi,0x30
    0x221ae6c: call   1e72570 <operator new(unsigned long)@plt>
    0x221ae71: mov    rbx,rax
    0x221ae74: xorps  xmm0,xmm0
    0x221ae77: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221ae7b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221ae7f: movaps XMMWORD PTR [rbx],xmm0
    0x221ae82: mov    rdi,rbx
    0x221ae85: call   1edb6c0 <GameCore::Definition::Type::Type()@plt>
    0x221ae8a: mov    rax,QWORD PTR [r14]
    0x221ae8d: xor    esi,esi
    0x221ae8f: mov    rdi,r14
    0x221ae92: call   QWORD PTR [rax+0xf8]
    0x221ae98: mov    rdi,rbx
    0x221ae9b: mov    esi,eax
    0x221ae9d: call   1ec8bc0 <GameCore::Definition::Type::SetDatabaseRowId(int)@plt>
    0x221aea2: mov    rax,QWORD PTR [r14]
    0x221aea5: mov    esi,0x1
    0x221aeaa: mov    rdi,r14
    0x221aead: call   QWORD PTR [rax+0xf8]
    0x221aeb3: mov    rdi,rbx
    0x221aeb6: mov    esi,eax
    0x221aeb8: call   1ea3580 <GameCore::Definition::Type::SetHash(int)@plt>
    0x221aebd: mov    rax,QWORD PTR [r14]
    0x221aec0: mov    esi,0x2
    0x221aec5: mov    rdi,r14
    0x221aec8: call   QWORD PTR [rax+0xe8]
    0x221aece: mov    rdi,rbx
    0x221aed1: mov    rsi,rax
    0x221aed4: call   1e993a0 <GameCore::Definition::Type::SetKind(char const*)@plt>
    0x221aed9: mov    rax,QWORD PTR [r14]
    0x221aedc: mov    esi,0x3
    0x221aee1: mov    rdi,r14
    0x221aee4: call   QWORD PTR [rax+0xe8]
    0x221aeea: mov    rdi,rbx
    0x221aeed: mov    rsi,rax
    0x221aef0: call   1f5c230 <GameCore::Definition::Type::SetType(char const*)@plt>
    0x221aef5: mov    rax,rbx
    0x221aef8: add    rsp,0x8
    0x221aefc: pop    rbx
    0x221aefd: pop    r14
    0x221aeff: ret
    0x221af00: mov    r14,rax
    0x221af03: mov    rdi,rbx
    0x221af06: call   1e79f60 <operator delete(void*)@plt>
    0x221af0b: mov    rdi,r14
    0x221af0e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221ae60";
}
// XP2 pending 0x221af20
const char * GameCore::Definition::TypeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221af20: lea    rax,[rip+0xc27862]        # 2e42789 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xcb69>
    0x221af27: ret
    */
    throw "TODO: reconstruct 0x221af20";
}
// XP2 pending 0x221af30
const char * GameCore::Definition::TypeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221af30: lea    rax,[rip+0xc2786d]        # 2e427a4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xcb84>
    0x221af37: ret
    */
    throw "TODO: reconstruct 0x221af30";
}
#endif // XP2 scaffold
