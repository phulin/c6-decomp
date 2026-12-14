
#if 0 // XP2 scaffold
// GameCore::Definition::UnitOperation_XP2
// XP2 pending 0x2276150
GameCore::Definition::UnitOperation_XP2::UnitOperation_XP2() {
    /* XP2 assembly
    0x2276150: push   r14
    0x2276152: push   rbx
    0x2276153: push   rax
    0x2276154: mov    rbx,rdi
    0x2276157: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x227615c: mov    rax,QWORD PTR [rip+0x18a03dd]        # 3b16540 <vtable for GameCore::Definition::UnitOperation_XP2+0xee558>
    0x2276163: add    rax,0x10
    0x2276167: mov    QWORD PTR [rbx],rax
    0x227616a: lea    rdi,[rbx+0x20]
    0x227616e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2276173: add    rsp,0x8
    0x2276177: pop    rbx
    0x2276178: pop    r14
    0x227617a: ret
    0x227617b: mov    r14,rax
    0x227617e: mov    rdi,rbx
    0x2276181: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2276186: mov    rdi,r14
    0x2276189: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2276150";
}
// XP2 pending 0x2281790
GameCore::Definition::UnitOperation_XP2::~UnitOperation_XP2() {
    /* XP2 assembly
    0x2281790: push   rbx
    0x2281791: mov    rbx,rdi
    0x2281794: mov    rax,QWORD PTR [rip+0x1894da5]        # 3b16540 <vtable for GameCore::Definition::UnitOperation_XP2+0xee558>
    0x228179b: add    rax,0x10
    0x228179f: mov    QWORD PTR [rbx],rax
    0x22817a2: lea    rdi,[rbx+0x20]
    0x22817a6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22817ab: mov    rdi,rbx
    0x22817ae: pop    rbx
    0x22817af: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2281790";
}
// XP2 pending 0x22817c0
GameCore::Definition::UnitOperation_XP2::~UnitOperation_XP2() {
    /* XP2 assembly
    0x22817c0: push   rbx
    0x22817c1: mov    rbx,rdi
    0x22817c4: call   1eb15c0 <GameCore::Definition::UnitOperation_XP2::~UnitOperation_XP2()@plt>
    0x22817c9: mov    rdi,rbx
    0x22817cc: pop    rbx
    0x22817cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x22817c0";
}
// XP2 pending 0x2276190
void GameCore::Definition::UnitOperation_XP2::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2276190: mov    DWORD PTR [rdi+0x10],esi
    0x2276193: ret
    */
    throw "TODO: reconstruct 0x2276190";
}
// XP2 pending 0x23146e0
void GameCore::Definition::UnitOperation_XP2::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x23146e0: mov    DWORD PTR [rdi+0x14],esi
    0x23146e3: ret
    */
    throw "TODO: reconstruct 0x23146e0";
}
// XP2 pending 0x2314c10
uint32 GameCore::Definition::UnitOperation_XP2::GetTypeHash() const {
    /* XP2 assembly
    0x2314c10: mov    eax,DWORD PTR [rdi+0x18]
    0x2314c13: ret
    */
    throw "TODO: reconstruct 0x2314c10";
}
// XP2 pending 0x231f090
const char * GameCore::Definition::UnitOperation_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231f090: add    rdi,0x20
    0x231f094: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231f090";
}
// XP2 pending 0x2d99a30
int32 GameCore::Definition::UnitOperation_XP2::GetCO2Production() const {
    /* XP2 assembly
    0x2d99a30: mov    eax,DWORD PTR [rdi+0x1c]
    0x2d99a33: ret
    */
    throw "TODO: reconstruct 0x2d99a30";
}
// XP2 pending 0x22761a0
void GameCore::Definition::UnitOperation_XP2::SetCO2Production(int32 cO2Production) {
    /* XP2 assembly
    0x22761a0: mov    DWORD PTR [rdi+0x1c],esi
    0x22761a3: ret
    */
    throw "TODO: reconstruct 0x22761a0";
}
// XP2 pending 0x22761b0
void GameCore::Definition::UnitOperation_XP2::SetIsIsDisabled(bool isDisabled) {
    /* XP2 assembly
    0x22761b0: mov    al,BYTE PTR [rdi+0x28]
    0x22761b3: and    al,0xfe
    0x22761b5: or     al,sil
    0x22761b8: mov    BYTE PTR [rdi+0x28],al
    0x22761bb: ret
    */
    throw "TODO: reconstruct 0x22761b0";
}
// XP2 pending 0x221d820
void GameCore::Definition::UnitOperation_XP2::SetOperationType(const char * operationType) {
    /* XP2 assembly
    0x221d820: push   r14
    0x221d822: push   rbx
    0x221d823: push   rax
    0x221d824: mov    rbx,rsi
    0x221d827: mov    r14,rdi
    0x221d82a: lea    rdi,[r14+0x20]
    0x221d82e: test   rbx,rbx
    0x221d831: je     221d845
    0x221d833: mov    rsi,rbx
    0x221d836: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221d83b: mov    rdi,rbx
    0x221d83e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221d843: jmp    221d84c
    0x221d845: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221d84a: xor    eax,eax
    0x221d84c: mov    DWORD PTR [r14+0x18],eax
    0x221d850: add    rsp,0x8
    0x221d854: pop    rbx
    0x221d855: pop    r14
    0x221d857: ret
    */
    throw "TODO: reconstruct 0x221d820";
}
// XP2 pending 0x231f060
void GameCore::Definition::UnitOperation_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231f060: push   r14
    0x231f062: push   rbx
    0x231f063: push   rax
    0x231f064: mov    r14,rsi
    0x231f067: mov    rbx,rdi
    0x231f06a: call   1f3c000 <GameCore::Definition::UnitOperation_XP2::GetTypeName() const@plt>
    0x231f06f: mov    rdi,rbx
    0x231f072: mov    rsi,r14
    0x231f075: mov    rdx,rax
    0x231f078: add    rsp,0x8
    0x231f07c: pop    rbx
    0x231f07d: pop    r14
    0x231f07f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231f060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitOperation_XP2CollectionBuilder
// XP2 pending 0x221d860
GameCore::Definition::UnitOperation_XP2 * GameCore::Definition::UnitOperation_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221d860: push   r14
    0x221d862: push   rbx
    0x221d863: push   rax
    0x221d864: mov    r14,rdi
    0x221d867: mov    edi,0x30
    0x221d86c: call   1e72570 <operator new(unsigned long)@plt>
    0x221d871: mov    rbx,rax
    0x221d874: xorps  xmm0,xmm0
    0x221d877: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221d87b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221d87f: movaps XMMWORD PTR [rbx],xmm0
    0x221d882: mov    rdi,rbx
    0x221d885: call   1e8de70 <GameCore::Definition::UnitOperation_XP2::UnitOperation_XP2()@plt>
    0x221d88a: mov    rax,QWORD PTR [r14]
    0x221d88d: xor    esi,esi
    0x221d88f: mov    rdi,r14
    0x221d892: call   QWORD PTR [rax+0xf8]
    0x221d898: mov    rdi,rbx
    0x221d89b: mov    esi,eax
    0x221d89d: call   1ef5150 <GameCore::Definition::UnitOperation_XP2::SetDatabaseRowId(int)@plt>
    0x221d8a2: mov    rax,QWORD PTR [r14]
    0x221d8a5: mov    esi,0x1
    0x221d8aa: mov    rdi,r14
    0x221d8ad: call   QWORD PTR [rax+0xf8]
    0x221d8b3: mov    rdi,rbx
    0x221d8b6: mov    esi,eax
    0x221d8b8: call   1f326d0 <GameCore::Definition::UnitOperation_XP2::SetCO2Production(int)@plt>
    0x221d8bd: mov    rax,QWORD PTR [r14]
    0x221d8c0: mov    esi,0x2
    0x221d8c5: mov    rdi,r14
    0x221d8c8: call   QWORD PTR [rax+0xf0]
    0x221d8ce: movzx  esi,al
    0x221d8d1: mov    rdi,rbx
    0x221d8d4: call   1f3b830 <GameCore::Definition::UnitOperation_XP2::SetIsIsDisabled(bool)@plt>
    0x221d8d9: mov    rax,QWORD PTR [r14]
    0x221d8dc: mov    esi,0x3
    0x221d8e1: mov    rdi,r14
    0x221d8e4: call   QWORD PTR [rax+0xe8]
    0x221d8ea: mov    rdi,rbx
    0x221d8ed: mov    rsi,rax
    0x221d8f0: call   1f19640 <GameCore::Definition::UnitOperation_XP2::SetOperationType(char const*)@plt>
    0x221d8f5: mov    rax,rbx
    0x221d8f8: add    rsp,0x8
    0x221d8fc: pop    rbx
    0x221d8fd: pop    r14
    0x221d8ff: ret
    0x221d900: mov    r14,rax
    0x221d903: mov    rdi,rbx
    0x221d906: call   1e79f60 <operator delete(void*)@plt>
    0x221d90b: mov    rdi,r14
    0x221d90e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221d860";
}
// XP2 pending 0x221d920
const char * GameCore::Definition::UnitOperation_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221d920: lea    rax,[rip+0xc25785]        # 2e430ac <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd48c>
    0x221d927: ret
    */
    throw "TODO: reconstruct 0x221d920";
}
// XP2 pending 0x221d930
const char * GameCore::Definition::UnitOperation_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221d930: lea    rax,[rip+0xc2579d]        # 2e430d4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd4b4>
    0x221d937: ret
    */
    throw "TODO: reconstruct 0x221d930";
}
#endif // XP2 scaffold
