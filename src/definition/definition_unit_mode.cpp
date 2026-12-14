
#if 0 // XP2 scaffold
// GameCore::Definition::Unit_MODE
// XP2 pending 0x2277230
GameCore::Definition::Unit_MODE::Unit_MODE() {
    /* XP2 assembly
    0x2277230: push   r14
    0x2277232: push   rbx
    0x2277233: push   rax
    0x2277234: mov    rbx,rdi
    0x2277237: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x227723c: mov    rax,QWORD PTR [rip+0x189e29d]        # 3b154e0 <vtable for GameCore::Definition::Unit_MODE+0xed2f8>
    0x2277243: add    rax,0x10
    0x2277247: mov    QWORD PTR [rbx],rax
    0x227724a: lea    rdi,[rbx+0x20]
    0x227724e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2277253: add    rsp,0x8
    0x2277257: pop    rbx
    0x2277258: pop    r14
    0x227725a: ret
    0x227725b: mov    r14,rax
    0x227725e: mov    rdi,rbx
    0x2277261: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2277266: mov    rdi,r14
    0x2277269: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2277230";
}
// XP2 pending 0x2281ae0
GameCore::Definition::Unit_MODE::~Unit_MODE() {
    /* XP2 assembly
    0x2281ae0: push   rbx
    0x2281ae1: mov    rbx,rdi
    0x2281ae4: mov    rax,QWORD PTR [rip+0x18939f5]        # 3b154e0 <vtable for GameCore::Definition::Unit_MODE+0xed2f8>
    0x2281aeb: add    rax,0x10
    0x2281aef: mov    QWORD PTR [rbx],rax
    0x2281af2: lea    rdi,[rbx+0x20]
    0x2281af6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281afb: mov    rdi,rbx
    0x2281afe: pop    rbx
    0x2281aff: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2281ae0";
}
// XP2 pending 0x2281b10
GameCore::Definition::Unit_MODE::~Unit_MODE() {
    /* XP2 assembly
    0x2281b10: push   rbx
    0x2281b11: mov    rbx,rdi
    0x2281b14: call   1ee40d0 <GameCore::Definition::Unit_MODE::~Unit_MODE()@plt>
    0x2281b19: mov    rdi,rbx
    0x2281b1c: pop    rbx
    0x2281b1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2281b10";
}
// XP2 pending 0x2277270
void GameCore::Definition::Unit_MODE::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2277270: mov    DWORD PTR [rdi+0x10],esi
    0x2277273: ret
    */
    throw "TODO: reconstruct 0x2277270";
}
// XP2 pending 0x23101f0
void GameCore::Definition::Unit_MODE::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x23101f0: mov    DWORD PTR [rdi+0x14],esi
    0x23101f3: ret
    */
    throw "TODO: reconstruct 0x23101f0";
}
// XP2 pending 0x231ed50
const char * GameCore::Definition::Unit_MODE::GetTypeName() const {
    /* XP2 assembly
    0x231ed50: add    rdi,0x20
    0x231ed54: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231ed50";
}
// XP2 pending 0x2277280
void GameCore::Definition::Unit_MODE::SetActionCharges(int32 actionCharges) {
    /* XP2 assembly
    0x2277280: mov    DWORD PTR [rdi+0x1c],esi
    0x2277283: ret
    */
    throw "TODO: reconstruct 0x2277280";
}
// XP2 pending 0x221e490
void GameCore::Definition::Unit_MODE::SetUnitType(const char * unitType) {
    /* XP2 assembly
    0x221e490: push   r14
    0x221e492: push   rbx
    0x221e493: push   rax
    0x221e494: mov    rbx,rsi
    0x221e497: mov    r14,rdi
    0x221e49a: lea    rdi,[r14+0x20]
    0x221e49e: test   rbx,rbx
    0x221e4a1: je     221e4b5
    0x221e4a3: mov    rsi,rbx
    0x221e4a6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221e4ab: mov    rdi,rbx
    0x221e4ae: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221e4b3: jmp    221e4bc
    0x221e4b5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221e4ba: xor    eax,eax
    0x221e4bc: mov    DWORD PTR [r14+0x18],eax
    0x221e4c0: add    rsp,0x8
    0x221e4c4: pop    rbx
    0x221e4c5: pop    r14
    0x221e4c7: ret
    */
    throw "TODO: reconstruct 0x221e490";
}
// XP2 pending 0x231ed20
void GameCore::Definition::Unit_MODE::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ed20: push   r14
    0x231ed22: push   rbx
    0x231ed23: push   rax
    0x231ed24: mov    r14,rsi
    0x231ed27: mov    rbx,rdi
    0x231ed2a: call   1e34170 <GameCore::Definition::Unit_MODE::GetTypeName() const@plt>
    0x231ed2f: mov    rdi,rbx
    0x231ed32: mov    rsi,r14
    0x231ed35: mov    rdx,rax
    0x231ed38: add    rsp,0x8
    0x231ed3c: pop    rbx
    0x231ed3d: pop    r14
    0x231ed3f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231ed20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Unit_MODECollectionBuilder
// XP2 pending 0x221e4d0
GameCore::Definition::Unit_MODE * GameCore::Definition::Unit_MODECollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221e4d0: push   r14
    0x221e4d2: push   rbx
    0x221e4d3: push   rax
    0x221e4d4: mov    r14,rdi
    0x221e4d7: mov    edi,0x28
    0x221e4dc: call   1e72570 <operator new(unsigned long)@plt>
    0x221e4e1: mov    rbx,rax
    0x221e4e4: xorps  xmm0,xmm0
    0x221e4e7: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221e4eb: movaps XMMWORD PTR [rbx],xmm0
    0x221e4ee: mov    QWORD PTR [rbx+0x20],0x0
    0x221e4f6: mov    rdi,rbx
    0x221e4f9: call   1ea3840 <GameCore::Definition::Unit_MODE::Unit_MODE()@plt>
    0x221e4fe: mov    rax,QWORD PTR [r14]
    0x221e501: xor    esi,esi
    0x221e503: mov    rdi,r14
    0x221e506: call   QWORD PTR [rax+0xf8]
    0x221e50c: mov    rdi,rbx
    0x221e50f: mov    esi,eax
    0x221e511: call   1eef7a0 <GameCore::Definition::Unit_MODE::SetDatabaseRowId(int)@plt>
    0x221e516: mov    rax,QWORD PTR [r14]
    0x221e519: mov    esi,0x1
    0x221e51e: mov    rdi,r14
    0x221e521: call   QWORD PTR [rax+0xf8]
    0x221e527: mov    rdi,rbx
    0x221e52a: mov    esi,eax
    0x221e52c: call   1eed280 <GameCore::Definition::Unit_MODE::SetActionCharges(int)@plt>
    0x221e531: mov    rax,QWORD PTR [r14]
    0x221e534: mov    esi,0x2
    0x221e539: mov    rdi,r14
    0x221e53c: call   QWORD PTR [rax+0xe8]
    0x221e542: mov    rdi,rbx
    0x221e545: mov    rsi,rax
    0x221e548: call   1e32830 <GameCore::Definition::Unit_MODE::SetUnitType(char const*)@plt>
    0x221e54d: mov    rax,rbx
    0x221e550: add    rsp,0x8
    0x221e554: pop    rbx
    0x221e555: pop    r14
    0x221e557: ret
    0x221e558: mov    r14,rax
    0x221e55b: mov    rdi,rbx
    0x221e55e: call   1e79f60 <operator delete(void*)@plt>
    0x221e563: mov    rdi,r14
    0x221e566: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221e4d0";
}
// XP2 pending 0x221e570
const char * GameCore::Definition::Unit_MODECollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221e570: lea    rax,[rip+0xc24f50]        # 2e434c7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd8a7>
    0x221e577: ret
    */
    throw "TODO: reconstruct 0x221e570";
}
// XP2 pending 0x221e580
const char * GameCore::Definition::Unit_MODECollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221e580: lea    rax,[rip+0xc24f60]        # 2e434e7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd8c7>
    0x221e587: ret
    */
    throw "TODO: reconstruct 0x221e580";
}
#endif // XP2 scaffold
