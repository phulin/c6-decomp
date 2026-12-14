
#if 0 // XP2 scaffold
// GameCore::Definition::UnitAiType
// XP2 pending 0x22755f0
GameCore::Definition::UnitAiType::UnitAiType() {
    /* XP2 assembly
    0x22755f0: push   r14
    0x22755f2: push   rbx
    0x22755f3: push   rax
    0x22755f4: mov    rbx,rdi
    0x22755f7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22755fc: mov    rax,QWORD PTR [rip+0x189c7f5]        # 3b11df8 <vtable for GameCore::Definition::UnitAiType+0xe9f10>
    0x2275603: add    rax,0x10
    0x2275607: mov    QWORD PTR [rbx],rax
    0x227560a: lea    rdi,[rbx+0x1c]
    0x227560e: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2275613: lea    rdi,[rbx+0x28]
    0x2275617: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x227561c: add    rbx,0x30
    0x2275620: mov    rdi,rbx
    0x2275623: add    rsp,0x8
    0x2275627: pop    rbx
    0x2275628: pop    r14
    0x227562a: jmp    1ea2c90 <GameCore::Optional<bool>::Optional()@plt>
    0x227562f: mov    r14,rax
    0x2275632: mov    rdi,rbx
    0x2275635: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x227563a: mov    rdi,r14
    0x227563d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22755f0";
}
// XP2 pending 0x2281580
GameCore::Definition::UnitAiType::~UnitAiType() {
    /* XP2 assembly
    0x2281580: push   rbx
    0x2281581: mov    rbx,rdi
    0x2281584: mov    rax,QWORD PTR [rip+0x189086d]        # 3b11df8 <vtable for GameCore::Definition::UnitAiType+0xe9f10>
    0x228158b: add    rax,0x10
    0x228158f: mov    QWORD PTR [rbx],rax
    0x2281592: lea    rdi,[rbx+0x28]
    0x2281596: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228159b: mov    rdi,rbx
    0x228159e: pop    rbx
    0x228159f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2281580";
}
// XP2 pending 0x22815b0
GameCore::Definition::UnitAiType::~UnitAiType() {
    /* XP2 assembly
    0x22815b0: push   rbx
    0x22815b1: mov    rbx,rdi
    0x22815b4: call   1f912b0 <GameCore::Definition::UnitAiType::~UnitAiType()@plt>
    0x22815b9: mov    rdi,rbx
    0x22815bc: pop    rbx
    0x22815bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x22815b0";
}
// XP2 pending 0x2324d90
int32 GameCore::Definition::UnitAiType::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2324d90: mov    eax,DWORD PTR [rdi+0x10]
    0x2324d93: ret
    */
    throw "TODO: reconstruct 0x2324d90";
}
// XP2 pending 0x2275650
void GameCore::Definition::UnitAiType::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2275650: mov    DWORD PTR [rdi+0x10],esi
    0x2275653: ret
    */
    throw "TODO: reconstruct 0x2275650";
}
// XP2 pending 0x214f220
uint32 GameCore::Definition::UnitAiType::GetCollectionIndex() const {
    /* XP2 assembly
    0x214f220: mov    eax,DWORD PTR [rdi+0x14]
    0x214f223: ret
    */
    throw "TODO: reconstruct 0x214f220";
}
// XP2 pending 0x2312b80
void GameCore::Definition::UnitAiType::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x2312b80: mov    DWORD PTR [rdi+0x14],esi
    0x2312b83: ret
    */
    throw "TODO: reconstruct 0x2312b80";
}
// XP2 pending 0x21a6270
uint32 GameCore::Definition::UnitAiType::GetTypeHash() const {
    /* XP2 assembly
    0x21a6270: mov    eax,DWORD PTR [rdi+0x18]
    0x21a6273: ret
    */
    throw "TODO: reconstruct 0x21a6270";
}
// XP2 pending 0x231ef50
const char * GameCore::Definition::UnitAiType::GetTypeName() const {
    /* XP2 assembly
    0x231ef50: add    rdi,0x28
    0x231ef54: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231ef50";
}
// XP2 pending 0x2159a40
uint32 GameCore::Definition::UnitAiType::GetAiTypeHash() const {
    /* XP2 assembly
    0x2159a40: mov    eax,DWORD PTR [rdi+0x18]
    0x2159a43: ret
    */
    throw "TODO: reconstruct 0x2159a40";
}
// XP2 pending 0x221c640
void GameCore::Definition::UnitAiType::SetAiType(const char * aiType) {
    /* XP2 assembly
    0x221c640: push   r14
    0x221c642: push   rbx
    0x221c643: push   rax
    0x221c644: mov    rbx,rsi
    0x221c647: mov    r14,rdi
    0x221c64a: lea    rdi,[r14+0x28]
    0x221c64e: test   rbx,rbx
    0x221c651: je     221c665
    0x221c653: mov    rsi,rbx
    0x221c656: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221c65b: mov    rdi,rbx
    0x221c65e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221c663: jmp    221c66c
    0x221c665: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221c66a: xor    eax,eax
    0x221c66c: mov    DWORD PTR [r14+0x18],eax
    0x221c670: add    rsp,0x8
    0x221c674: pop    rbx
    0x221c675: pop    r14
    0x221c677: ret
    */
    throw "TODO: reconstruct 0x221c640";
}
// XP2 pending 0x21c1410
GameCore::Optional<bool> GameCore::Definition::UnitAiType::IsPriority() const {
    /* XP2 assembly
    0x21c1410: push   rbx
    0x21c1411: mov    rbx,rdi
    0x21c1414: add    rsi,0x30
    0x21c1418: call   1f8b2c0 <GameCore::Optional<bool>::Optional(GameCore::Optional<bool> const&)@plt>
    0x21c141d: mov    rax,rbx
    0x21c1420: pop    rbx
    0x21c1421: ret
    */
    throw "TODO: reconstruct 0x21c1410";
}
// XP2 pending 0x2275660
void GameCore::Definition::UnitAiType::SetIsPriority(const GameCore::Optional<bool> & priority) {
    /* XP2 assembly
    0x2275660: add    rdi,0x30
    0x2275664: jmp    1eedc50 <GameCore::Optional<bool>::operator=(GameCore::Optional<bool> const&)@plt>
    */
    throw "TODO: reconstruct 0x2275660";
}
// XP2 pending 0x2275670
void GameCore::Definition::UnitAiType::SetTypeValue(const GameCore::Optional<int> & typeValue) {
    /* XP2 assembly
    0x2275670: add    rdi,0x1c
    0x2275674: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x2275670";
}
// XP2 pending 0x231ef20
void GameCore::Definition::UnitAiType::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ef20: push   r14
    0x231ef22: push   rbx
    0x231ef23: push   rax
    0x231ef24: mov    r14,rsi
    0x231ef27: mov    rbx,rdi
    0x231ef2a: call   1e425f0 <GameCore::Definition::UnitAiType::GetTypeName() const@plt>
    0x231ef2f: mov    rdi,rbx
    0x231ef32: mov    rsi,r14
    0x231ef35: mov    rdx,rax
    0x231ef38: add    rsp,0x8
    0x231ef3c: pop    rbx
    0x231ef3d: pop    r14
    0x231ef3f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231ef20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitAiTypeCollectionBuilder
// XP2 pending 0x221c680
GameCore::Definition::UnitAiType * GameCore::Definition::UnitAiTypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221c680: push   r15
    0x221c682: push   r14
    0x221c684: push   rbx
    0x221c685: sub    rsp,0x10
    0x221c689: mov    rbx,rdi
    0x221c68c: mov    edi,0x38
    0x221c691: call   1e72570 <operator new(unsigned long)@plt>
    0x221c696: mov    r14,rax
    0x221c699: xorps  xmm0,xmm0
    0x221c69c: movaps XMMWORD PTR [r14+0x20],xmm0
    0x221c6a1: movaps XMMWORD PTR [r14+0x10],xmm0
    0x221c6a6: movaps XMMWORD PTR [r14],xmm0
    0x221c6aa: mov    QWORD PTR [r14+0x30],0x0
    0x221c6b2: mov    rdi,r14
    0x221c6b5: call   1e27ef0 <GameCore::Definition::UnitAiType::UnitAiType()@plt>
    0x221c6ba: mov    rax,QWORD PTR [rbx]
    0x221c6bd: xor    esi,esi
    0x221c6bf: mov    rdi,rbx
    0x221c6c2: call   QWORD PTR [rax+0xf8]
    0x221c6c8: mov    rdi,r14
    0x221c6cb: mov    esi,eax
    0x221c6cd: call   1ed7aa0 <GameCore::Definition::UnitAiType::SetDatabaseRowId(int)@plt>
    0x221c6d2: mov    rax,QWORD PTR [rbx]
    0x221c6d5: mov    esi,0x1
    0x221c6da: mov    rdi,rbx
    0x221c6dd: call   QWORD PTR [rax+0xe8]
    0x221c6e3: mov    rdi,r14
    0x221c6e6: mov    rsi,rax
    0x221c6e9: call   1e4aed0 <GameCore::Definition::UnitAiType::SetAiType(char const*)@plt>
    0x221c6ee: mov    rax,QWORD PTR [rbx]
    0x221c6f1: mov    esi,0x2
    0x221c6f6: mov    rdi,rbx
    0x221c6f9: call   QWORD PTR [rax+0xd0]
    0x221c6ff: cmp    eax,0x5
    0x221c702: jne    221c71f
    0x221c704: mov    QWORD PTR [rsp+0x8],0x0
    0x221c70d: mov    r15,rsp
    0x221c710: lea    rsi,[rsp+0x8]
    0x221c715: mov    rdi,r15
    0x221c718: call   1e68e40 <GameCore::Optional<bool>::Optional(decltype(nullptr) const&)@plt>
    0x221c71d: jmp    221c743
    0x221c71f: mov    rax,QWORD PTR [rbx]
    0x221c722: mov    esi,0x2
    0x221c727: mov    rdi,rbx
    0x221c72a: call   QWORD PTR [rax+0xf0]
    0x221c730: mov    BYTE PTR [rsp],al
    0x221c733: lea    r15,[rsp+0x8]
    0x221c738: mov    rsi,rsp
    0x221c73b: mov    rdi,r15
    0x221c73e: call   1ec1840 <GameCore::Optional<bool>::Optional(bool const&)@plt>
    0x221c743: mov    rdi,r14
    0x221c746: mov    rsi,r15
    0x221c749: call   1f7b290 <GameCore::Definition::UnitAiType::SetIsPriority(GameCore::Optional<bool> const&)@plt>
    0x221c74e: mov    rax,QWORD PTR [rbx]
    0x221c751: mov    esi,0x3
    0x221c756: mov    rdi,rbx
    0x221c759: call   QWORD PTR [rax+0xd0]
    0x221c75f: cmp    eax,0x5
    0x221c762: jne    221c77e
    0x221c764: mov    QWORD PTR [rsp],0x0
    0x221c76c: lea    rbx,[rsp+0x8]
    0x221c771: mov    rsi,rsp
    0x221c774: mov    rdi,rbx
    0x221c777: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x221c77c: jmp    221c7a2
    0x221c77e: mov    rax,QWORD PTR [rbx]
    0x221c781: mov    esi,0x3
    0x221c786: mov    rdi,rbx
    0x221c789: call   QWORD PTR [rax+0xf8]
    0x221c78f: mov    DWORD PTR [rsp],eax
    0x221c792: lea    rbx,[rsp+0x8]
    0x221c797: mov    rsi,rsp
    0x221c79a: mov    rdi,rbx
    0x221c79d: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x221c7a2: mov    rdi,r14
    0x221c7a5: mov    rsi,rbx
    0x221c7a8: call   1e3f1a0 <GameCore::Definition::UnitAiType::SetTypeValue(GameCore::Optional<int> const&)@plt>
    0x221c7ad: mov    rax,r14
    0x221c7b0: add    rsp,0x10
    0x221c7b4: pop    rbx
    0x221c7b5: pop    r14
    0x221c7b7: pop    r15
    0x221c7b9: ret
    0x221c7ba: mov    rbx,rax
    0x221c7bd: mov    rdi,r14
    0x221c7c0: call   1e79f60 <operator delete(void*)@plt>
    0x221c7c5: mov    rdi,rbx
    0x221c7c8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221c680";
}
// XP2 pending 0x221c7d0
const char * GameCore::Definition::UnitAiTypeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221c7d0: lea    rax,[rip+0xc265b4]        # 2e42d8b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd16b>
    0x221c7d7: ret
    */
    throw "TODO: reconstruct 0x221c7d0";
}
// XP2 pending 0x221c7e0
const char * GameCore::Definition::UnitAiTypeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221c7e0: lea    rax,[rip+0xc265c5]        # 2e42dac <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd18c>
    0x221c7e7: ret
    */
    throw "TODO: reconstruct 0x221c7e0";
}
#endif // XP2 scaffold
