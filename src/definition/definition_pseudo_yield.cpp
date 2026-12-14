
#if 0 // XP2 scaffold
// GameCore::Definition::PseudoYield
// XP2 pending 0x22441b0
GameCore::Definition::PseudoYield::PseudoYield() {
    /* XP2 assembly
    0x22441b0: push   r14
    0x22441b2: push   rbx
    0x22441b3: push   rax
    0x22441b4: mov    rbx,rdi
    0x22441b7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22441bc: mov    rax,QWORD PTR [rip+0x18d36ad]        # 3b17870 <vtable for GameCore::Definition::PseudoYield+0xf0dc8>
    0x22441c3: add    rax,0x10
    0x22441c7: mov    QWORD PTR [rbx],rax
    0x22441ca: lea    rdi,[rbx+0x20]
    0x22441ce: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22441d3: add    rsp,0x8
    0x22441d7: pop    rbx
    0x22441d8: pop    r14
    0x22441da: ret
    0x22441db: mov    r14,rax
    0x22441de: mov    rdi,rbx
    0x22441e1: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22441e6: mov    rdi,r14
    0x22441e9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22441b0";
}
// XP2 pending 0x227f000
GameCore::Definition::PseudoYield::~PseudoYield() {
    /* XP2 assembly
    0x227f000: push   rbx
    0x227f001: mov    rbx,rdi
    0x227f004: mov    rax,QWORD PTR [rip+0x1898865]        # 3b17870 <vtable for GameCore::Definition::PseudoYield+0xf0dc8>
    0x227f00b: add    rax,0x10
    0x227f00f: mov    QWORD PTR [rbx],rax
    0x227f012: lea    rdi,[rbx+0x20]
    0x227f016: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f01b: mov    rdi,rbx
    0x227f01e: pop    rbx
    0x227f01f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227f000";
}
// XP2 pending 0x227f030
GameCore::Definition::PseudoYield::~PseudoYield() {
    /* XP2 assembly
    0x227f030: push   rbx
    0x227f031: mov    rbx,rdi
    0x227f034: call   1f2c740 <GameCore::Definition::PseudoYield::~PseudoYield()@plt>
    0x227f039: mov    rdi,rbx
    0x227f03c: pop    rbx
    0x227f03d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227f030";
}
// XP2 pending 0x210f090
int32 GameCore::Definition::PseudoYield::GetDatabaseRowId() const {
    /* XP2 assembly
    0x210f090: mov    eax,DWORD PTR [rdi+0x10]
    0x210f093: ret
    */
    throw "TODO: reconstruct 0x210f090";
}
// XP2 pending 0x22441f0
void GameCore::Definition::PseudoYield::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22441f0: mov    DWORD PTR [rdi+0x10],esi
    0x22441f3: ret
    */
    throw "TODO: reconstruct 0x22441f0";
}
// XP2 pending 0x22f5130
void GameCore::Definition::PseudoYield::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22f5130: mov    DWORD PTR [rdi+0x14],esi
    0x22f5133: ret
    */
    throw "TODO: reconstruct 0x22f5130";
}
// XP2 pending 0x231d810
const char * GameCore::Definition::PseudoYield::GetTypeName() const {
    /* XP2 assembly
    0x231d810: add    rdi,0x20
    0x231d814: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231d810";
}
// XP2 pending 0x206f390
float GameCore::Definition::PseudoYield::GetDefaultValue() const {
    /* XP2 assembly
    0x206f390: movss  xmm0,DWORD PTR [rdi+0x1c]
    0x206f395: ret
    */
    throw "TODO: reconstruct 0x206f390";
}
// XP2 pending 0x2244200
void GameCore::Definition::PseudoYield::SetDefaultValue(float defaultValue) {
    /* XP2 assembly
    0x2244200: movss  DWORD PTR [rdi+0x1c],xmm0
    0x2244205: ret
    */
    throw "TODO: reconstruct 0x2244200";
}
// XP2 pending 0x22078c0
void GameCore::Definition::PseudoYield::SetPseudoYieldType(const char * pseudoYieldType) {
    /* XP2 assembly
    0x22078c0: push   r14
    0x22078c2: push   rbx
    0x22078c3: push   rax
    0x22078c4: mov    rbx,rsi
    0x22078c7: mov    r14,rdi
    0x22078ca: lea    rdi,[r14+0x20]
    0x22078ce: test   rbx,rbx
    0x22078d1: je     22078e5
    0x22078d3: mov    rsi,rbx
    0x22078d6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22078db: mov    rdi,rbx
    0x22078de: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22078e3: jmp    22078ec
    0x22078e5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22078ea: xor    eax,eax
    0x22078ec: mov    DWORD PTR [r14+0x18],eax
    0x22078f0: add    rsp,0x8
    0x22078f4: pop    rbx
    0x22078f5: pop    r14
    0x22078f7: ret
    */
    throw "TODO: reconstruct 0x22078c0";
}
// XP2 pending 0x231d7e0
void GameCore::Definition::PseudoYield::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d7e0: push   r14
    0x231d7e2: push   rbx
    0x231d7e3: push   rax
    0x231d7e4: mov    r14,rsi
    0x231d7e7: mov    rbx,rdi
    0x231d7ea: call   1e345e0 <GameCore::Definition::PseudoYield::GetTypeName() const@plt>
    0x231d7ef: mov    rdi,rbx
    0x231d7f2: mov    rsi,r14
    0x231d7f5: mov    rdx,rax
    0x231d7f8: add    rsp,0x8
    0x231d7fc: pop    rbx
    0x231d7fd: pop    r14
    0x231d7ff: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231d7e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::PseudoYieldCollectionBuilder
// XP2 pending 0x2207900
GameCore::Definition::PseudoYield * GameCore::Definition::PseudoYieldCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2207900: push   r14
    0x2207902: push   rbx
    0x2207903: push   rax
    0x2207904: mov    r14,rdi
    0x2207907: mov    edi,0x28
    0x220790c: call   1e72570 <operator new(unsigned long)@plt>
    0x2207911: mov    rbx,rax
    0x2207914: xorps  xmm0,xmm0
    0x2207917: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220791b: movaps XMMWORD PTR [rbx],xmm0
    0x220791e: mov    QWORD PTR [rbx+0x20],0x0
    0x2207926: mov    rdi,rbx
    0x2207929: call   1fb0f10 <GameCore::Definition::PseudoYield::PseudoYield()@plt>
    0x220792e: mov    rax,QWORD PTR [r14]
    0x2207931: xor    esi,esi
    0x2207933: mov    rdi,r14
    0x2207936: call   QWORD PTR [rax+0xf8]
    0x220793c: mov    rdi,rbx
    0x220793f: mov    esi,eax
    0x2207941: call   1edb710 <GameCore::Definition::PseudoYield::SetDatabaseRowId(int)@plt>
    0x2207946: mov    rax,QWORD PTR [r14]
    0x2207949: mov    esi,0x1
    0x220794e: mov    rdi,r14
    0x2207951: call   QWORD PTR [rax+0x118]
    0x2207957: mov    rdi,rbx
    0x220795a: call   1f309b0 <GameCore::Definition::PseudoYield::SetDefaultValue(float)@plt>
    0x220795f: mov    rax,QWORD PTR [r14]
    0x2207962: mov    esi,0x2
    0x2207967: mov    rdi,r14
    0x220796a: call   QWORD PTR [rax+0xe8]
    0x2207970: mov    rdi,rbx
    0x2207973: mov    rsi,rax
    0x2207976: call   1f472d0 <GameCore::Definition::PseudoYield::SetPseudoYieldType(char const*)@plt>
    0x220797b: mov    rax,rbx
    0x220797e: add    rsp,0x8
    0x2207982: pop    rbx
    0x2207983: pop    r14
    0x2207985: ret
    0x2207986: mov    r14,rax
    0x2207989: mov    rdi,rbx
    0x220798c: call   1e79f60 <operator delete(void*)@plt>
    0x2207991: mov    rdi,r14
    0x2207994: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2207900";
}
// XP2 pending 0x22079a0
const char * GameCore::Definition::PseudoYieldCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22079a0: lea    rax,[rip+0xc37eed]        # 2e3f894 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9c74>
    0x22079a7: ret
    */
    throw "TODO: reconstruct 0x22079a0";
}
// XP2 pending 0x22079b0
const char * GameCore::Definition::PseudoYieldCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22079b0: lea    rax,[rip+0xc37eff]        # 2e3f8b6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9c96>
    0x22079b7: ret
    */
    throw "TODO: reconstruct 0x22079b0";
}
#endif // XP2 scaffold
