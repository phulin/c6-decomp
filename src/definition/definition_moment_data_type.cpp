
#if 0 // XP2 scaffold
// GameCore::Definition::MomentDataType
// XP2 pending 0x223f320
GameCore::Definition::MomentDataType::MomentDataType() {
    /* XP2 assembly
    0x223f320: push   r14
    0x223f322: push   rbx
    0x223f323: push   rax
    0x223f324: mov    rbx,rdi
    0x223f327: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223f32c: mov    rax,QWORD PTR [rip+0x18cb42d]        # 3b0a760 <vtable for GameCore::Definition::MomentDataType+0xe46b8>
    0x223f333: add    rax,0x10
    0x223f337: mov    QWORD PTR [rbx],rax
    0x223f33a: lea    rdi,[rbx+0x1c]
    0x223f33e: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x223f343: lea    rdi,[rbx+0x28]
    0x223f347: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223f34c: add    rsp,0x8
    0x223f350: pop    rbx
    0x223f351: pop    r14
    0x223f353: ret
    0x223f354: mov    r14,rax
    0x223f357: mov    rdi,rbx
    0x223f35a: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223f35f: mov    rdi,r14
    0x223f362: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223f320";
}
// XP2 pending 0x227e030
GameCore::Definition::MomentDataType::~MomentDataType() {
    /* XP2 assembly
    0x227e030: push   rbx
    0x227e031: mov    rbx,rdi
    0x227e034: mov    rax,QWORD PTR [rip+0x188c725]        # 3b0a760 <vtable for GameCore::Definition::MomentDataType+0xe46b8>
    0x227e03b: add    rax,0x10
    0x227e03f: mov    QWORD PTR [rbx],rax
    0x227e042: lea    rdi,[rbx+0x28]
    0x227e046: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e04b: mov    rdi,rbx
    0x227e04e: pop    rbx
    0x227e04f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227e030";
}
// XP2 pending 0x227e060
GameCore::Definition::MomentDataType::~MomentDataType() {
    /* XP2 assembly
    0x227e060: push   rbx
    0x227e061: mov    rbx,rdi
    0x227e064: call   1f21630 <GameCore::Definition::MomentDataType::~MomentDataType()@plt>
    0x227e069: mov    rdi,rbx
    0x227e06c: pop    rbx
    0x227e06d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227e060";
}
// XP2 pending 0x223f370
void GameCore::Definition::MomentDataType::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x223f370: mov    DWORD PTR [rdi+0x10],esi
    0x223f373: ret
    */
    throw "TODO: reconstruct 0x223f370";
}
// XP2 pending 0x22e6cc0
void GameCore::Definition::MomentDataType::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22e6cc0: mov    DWORD PTR [rdi+0x14],esi
    0x22e6cc3: ret
    */
    throw "TODO: reconstruct 0x22e6cc0";
}
// XP2 pending 0x22e71f0
uint32 GameCore::Definition::MomentDataType::GetTypeHash() const {
    /* XP2 assembly
    0x22e71f0: mov    eax,DWORD PTR [rdi+0x18]
    0x22e71f3: ret
    */
    throw "TODO: reconstruct 0x22e71f0";
}
// XP2 pending 0x231cfd0
const char * GameCore::Definition::MomentDataType::GetTypeName() const {
    /* XP2 assembly
    0x231cfd0: add    rdi,0x28
    0x231cfd4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231cfd0";
}
// XP2 pending 0x2203030
void GameCore::Definition::MomentDataType::SetMomentDataType(const char * momentDataType) {
    /* XP2 assembly
    0x2203030: push   r14
    0x2203032: push   rbx
    0x2203033: push   rax
    0x2203034: mov    rbx,rsi
    0x2203037: mov    r14,rdi
    0x220303a: lea    rdi,[r14+0x28]
    0x220303e: test   rbx,rbx
    0x2203041: je     2203055
    0x2203043: mov    rsi,rbx
    0x2203046: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220304b: mov    rdi,rbx
    0x220304e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2203053: jmp    220305c
    0x2203055: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220305a: xor    eax,eax
    0x220305c: mov    DWORD PTR [r14+0x18],eax
    0x2203060: add    rsp,0x8
    0x2203064: pop    rbx
    0x2203065: pop    r14
    0x2203067: ret
    */
    throw "TODO: reconstruct 0x2203030";
}
// XP2 pending 0x223f380
void GameCore::Definition::MomentDataType::SetName(const GameCore::Optional<int> & name) {
    /* XP2 assembly
    0x223f380: add    rdi,0x1c
    0x223f384: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x223f380";
}
// XP2 pending 0x231cfa0
void GameCore::Definition::MomentDataType::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231cfa0: push   r14
    0x231cfa2: push   rbx
    0x231cfa3: push   rax
    0x231cfa4: mov    r14,rsi
    0x231cfa7: mov    rbx,rdi
    0x231cfaa: call   1f52680 <GameCore::Definition::MomentDataType::GetTypeName() const@plt>
    0x231cfaf: mov    rdi,rbx
    0x231cfb2: mov    rsi,r14
    0x231cfb5: mov    rdx,rax
    0x231cfb8: add    rsp,0x8
    0x231cfbc: pop    rbx
    0x231cfbd: pop    r14
    0x231cfbf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231cfa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MomentDataTypeCollectionBuilder
// XP2 pending 0x2203070
GameCore::Definition::MomentDataType * GameCore::Definition::MomentDataTypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2203070: push   r14
    0x2203072: push   rbx
    0x2203073: sub    rsp,0x18
    0x2203077: mov    rbx,rdi
    0x220307a: mov    edi,0x30
    0x220307f: call   1e72570 <operator new(unsigned long)@plt>
    0x2203084: mov    r14,rax
    0x2203087: xorps  xmm0,xmm0
    0x220308a: movaps XMMWORD PTR [r14+0x20],xmm0
    0x220308f: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2203094: movaps XMMWORD PTR [r14],xmm0
    0x2203098: mov    rdi,r14
    0x220309b: call   1e2acd0 <GameCore::Definition::MomentDataType::MomentDataType()@plt>
    0x22030a0: mov    rax,QWORD PTR [rbx]
    0x22030a3: xor    esi,esi
    0x22030a5: mov    rdi,rbx
    0x22030a8: call   QWORD PTR [rax+0xf8]
    0x22030ae: mov    rdi,r14
    0x22030b1: mov    esi,eax
    0x22030b3: call   1f5c4c0 <GameCore::Definition::MomentDataType::SetDatabaseRowId(int)@plt>
    0x22030b8: mov    rax,QWORD PTR [rbx]
    0x22030bb: mov    esi,0x1
    0x22030c0: mov    rdi,rbx
    0x22030c3: call   QWORD PTR [rax+0xe8]
    0x22030c9: mov    rdi,r14
    0x22030cc: mov    rsi,rax
    0x22030cf: call   1ee10e0 <GameCore::Definition::MomentDataType::SetMomentDataType(char const*)@plt>
    0x22030d4: mov    rax,QWORD PTR [rbx]
    0x22030d7: mov    esi,0x2
    0x22030dc: mov    rdi,rbx
    0x22030df: call   QWORD PTR [rax+0xd0]
    0x22030e5: cmp    eax,0x5
    0x22030e8: jne    2203107
    0x22030ea: mov    QWORD PTR [rsp+0x8],0x0
    0x22030f3: lea    rbx,[rsp+0x10]
    0x22030f8: lea    rsi,[rsp+0x8]
    0x22030fd: mov    rdi,rbx
    0x2203100: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x2203105: jmp    220312e
    0x2203107: mov    rax,QWORD PTR [rbx]
    0x220310a: mov    esi,0x2
    0x220310f: mov    rdi,rbx
    0x2203112: call   QWORD PTR [rax+0xf8]
    0x2203118: mov    DWORD PTR [rsp+0x8],eax
    0x220311c: lea    rbx,[rsp+0x10]
    0x2203121: lea    rsi,[rsp+0x8]
    0x2203126: mov    rdi,rbx
    0x2203129: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x220312e: mov    rdi,r14
    0x2203131: mov    rsi,rbx
    0x2203134: call   1e9fb60 <GameCore::Definition::MomentDataType::SetName(GameCore::Optional<int> const&)@plt>
    0x2203139: mov    rax,r14
    0x220313c: add    rsp,0x18
    0x2203140: pop    rbx
    0x2203141: pop    r14
    0x2203143: ret
    0x2203144: mov    rbx,rax
    0x2203147: mov    rdi,r14
    0x220314a: call   1e79f60 <operator delete(void*)@plt>
    0x220314f: mov    rdi,rbx
    0x2203152: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2203070";
}
// XP2 pending 0x2203160
const char * GameCore::Definition::MomentDataTypeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2203160: lea    rax,[rip+0xc3b066]        # 2e3e1cd <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x85ad>
    0x2203167: ret
    */
    throw "TODO: reconstruct 0x2203160";
}
// XP2 pending 0x2203170
const char * GameCore::Definition::MomentDataTypeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2203170: lea    rax,[rip+0xc3b07b]        # 2e3e1f2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x85d2>
    0x2203177: ret
    */
    throw "TODO: reconstruct 0x2203170";
}
#endif // XP2 scaffold
