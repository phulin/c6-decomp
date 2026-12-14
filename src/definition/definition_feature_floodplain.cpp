
#if 0 // XP2 scaffold
// GameCore::Definition::Feature_Floodplain
// XP2 pending 0x2234af0
GameCore::Definition::Feature_Floodplain::Feature_Floodplain() {
    /* XP2 assembly
    0x2234af0: push   r14
    0x2234af2: push   rbx
    0x2234af3: push   rax
    0x2234af4: mov    rbx,rdi
    0x2234af7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2234afc: mov    rax,QWORD PTR [rip+0x18dc2f5]        # 3b10df8 <vtable for GameCore::Definition::Feature_Floodplain+0xebf50>
    0x2234b03: add    rax,0x10
    0x2234b07: mov    QWORD PTR [rbx],rax
    0x2234b0a: lea    rdi,[rbx+0x20]
    0x2234b0e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2234b13: add    rsp,0x8
    0x2234b17: pop    rbx
    0x2234b18: pop    r14
    0x2234b1a: ret
    0x2234b1b: mov    r14,rax
    0x2234b1e: mov    rdi,rbx
    0x2234b21: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2234b26: mov    rdi,r14
    0x2234b29: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2234af0";
}
// XP2 pending 0x227bf00
GameCore::Definition::Feature_Floodplain::~Feature_Floodplain() {
    /* XP2 assembly
    0x227bf00: push   rbx
    0x227bf01: mov    rbx,rdi
    0x227bf04: mov    rax,QWORD PTR [rip+0x1894eed]        # 3b10df8 <vtable for GameCore::Definition::Feature_Floodplain+0xebf50>
    0x227bf0b: add    rax,0x10
    0x227bf0f: mov    QWORD PTR [rbx],rax
    0x227bf12: lea    rdi,[rbx+0x20]
    0x227bf16: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227bf1b: mov    rdi,rbx
    0x227bf1e: pop    rbx
    0x227bf1f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227bf00";
}
// XP2 pending 0x227bf30
GameCore::Definition::Feature_Floodplain::~Feature_Floodplain() {
    /* XP2 assembly
    0x227bf30: push   rbx
    0x227bf31: mov    rbx,rdi
    0x227bf34: call   1e83a40 <GameCore::Definition::Feature_Floodplain::~Feature_Floodplain()@plt>
    0x227bf39: mov    rdi,rbx
    0x227bf3c: pop    rbx
    0x227bf3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227bf30";
}
// XP2 pending 0x2234b30
void GameCore::Definition::Feature_Floodplain::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2234b30: mov    DWORD PTR [rdi+0x10],esi
    0x2234b33: ret
    */
    throw "TODO: reconstruct 0x2234b30";
}
// XP2 pending 0x22cb710
void GameCore::Definition::Feature_Floodplain::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22cb710: mov    DWORD PTR [rdi+0x14],esi
    0x22cb713: ret
    */
    throw "TODO: reconstruct 0x22cb710";
}
// XP2 pending 0x231bf90
const char * GameCore::Definition::Feature_Floodplain::GetTypeName() const {
    /* XP2 assembly
    0x231bf90: add    rdi,0x20
    0x231bf94: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231bf90";
}
// XP2 pending 0x21f9350
void GameCore::Definition::Feature_Floodplain::SetFeatureType(const char * featureType) {
    /* XP2 assembly
    0x21f9350: push   r14
    0x21f9352: push   rbx
    0x21f9353: push   rax
    0x21f9354: mov    rbx,rsi
    0x21f9357: mov    r14,rdi
    0x21f935a: lea    rdi,[r14+0x20]
    0x21f935e: test   rbx,rbx
    0x21f9361: je     21f9375
    0x21f9363: mov    rsi,rbx
    0x21f9366: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f936b: mov    rdi,rbx
    0x21f936e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f9373: jmp    21f937c
    0x21f9375: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f937a: xor    eax,eax
    0x21f937c: mov    DWORD PTR [r14+0x18],eax
    0x21f9380: add    rsp,0x8
    0x21f9384: pop    rbx
    0x21f9385: pop    r14
    0x21f9387: ret
    */
    throw "TODO: reconstruct 0x21f9350";
}
// XP2 pending 0x231bf60
void GameCore::Definition::Feature_Floodplain::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231bf60: push   r14
    0x231bf62: push   rbx
    0x231bf63: push   rax
    0x231bf64: mov    r14,rsi
    0x231bf67: mov    rbx,rdi
    0x231bf6a: call   1ea3e50 <GameCore::Definition::Feature_Floodplain::GetTypeName() const@plt>
    0x231bf6f: mov    rdi,rbx
    0x231bf72: mov    rsi,r14
    0x231bf75: mov    rdx,rax
    0x231bf78: add    rsp,0x8
    0x231bf7c: pop    rbx
    0x231bf7d: pop    r14
    0x231bf7f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231bf60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Feature_FloodplainCollectionBuilder
// XP2 pending 0x21f9390
GameCore::Definition::Feature_Floodplain * GameCore::Definition::Feature_FloodplainCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f9390: push   r14
    0x21f9392: push   rbx
    0x21f9393: push   rax
    0x21f9394: mov    r14,rdi
    0x21f9397: mov    edi,0x28
    0x21f939c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f93a1: mov    rbx,rax
    0x21f93a4: xorps  xmm0,xmm0
    0x21f93a7: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f93ab: movaps XMMWORD PTR [rbx],xmm0
    0x21f93ae: mov    QWORD PTR [rbx+0x20],0x0
    0x21f93b6: mov    rdi,rbx
    0x21f93b9: call   1e9de60 <GameCore::Definition::Feature_Floodplain::Feature_Floodplain()@plt>
    0x21f93be: mov    rax,QWORD PTR [r14]
    0x21f93c1: xor    esi,esi
    0x21f93c3: mov    rdi,r14
    0x21f93c6: call   QWORD PTR [rax+0xf8]
    0x21f93cc: mov    rdi,rbx
    0x21f93cf: mov    esi,eax
    0x21f93d1: call   1e01180 <GameCore::Definition::Feature_Floodplain::SetDatabaseRowId(int)@plt>
    0x21f93d6: mov    rax,QWORD PTR [r14]
    0x21f93d9: mov    esi,0x1
    0x21f93de: mov    rdi,r14
    0x21f93e1: call   QWORD PTR [rax+0xe8]
    0x21f93e7: mov    rdi,rbx
    0x21f93ea: mov    rsi,rax
    0x21f93ed: call   1e5b9a0 <GameCore::Definition::Feature_Floodplain::SetFeatureType(char const*)@plt>
    0x21f93f2: mov    rax,rbx
    0x21f93f5: add    rsp,0x8
    0x21f93f9: pop    rbx
    0x21f93fa: pop    r14
    0x21f93fc: ret
    0x21f93fd: mov    r14,rax
    0x21f9400: mov    rdi,rbx
    0x21f9403: call   1e79f60 <operator delete(void*)@plt>
    0x21f9408: mov    rdi,r14
    0x21f940b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f9390";
}
// XP2 pending 0x21f9410
const char * GameCore::Definition::Feature_FloodplainCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f9410: lea    rax,[rip+0xc41a4b]        # 2e3ae62 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5242>
    0x21f9417: ret
    */
    throw "TODO: reconstruct 0x21f9410";
}
// XP2 pending 0x21f9420
const char * GameCore::Definition::Feature_FloodplainCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f9420: lea    rax,[rip+0xc41a64]        # 2e3ae8b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x526b>
    0x21f9427: ret
    */
    throw "TODO: reconstruct 0x21f9420";
}
#endif // XP2 scaffold
