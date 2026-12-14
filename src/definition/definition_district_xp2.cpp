
#if 0 // XP2 scaffold
// GameCore::Definition::District_XP2
// XP2 pending 0x2230e30
GameCore::Definition::District_XP2::District_XP2() {
    /* XP2 assembly
    0x2230e30: push   r14
    0x2230e32: push   rbx
    0x2230e33: push   rax
    0x2230e34: mov    rbx,rdi
    0x2230e37: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2230e3c: mov    rax,QWORD PTR [rip+0x18da3d5]        # 3b0b218 <vtable for GameCore::Definition::District_XP2+0xe67f0>
    0x2230e43: add    rax,0x10
    0x2230e47: mov    QWORD PTR [rbx],rax
    0x2230e4a: lea    rdi,[rbx+0x20]
    0x2230e4e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2230e53: add    rsp,0x8
    0x2230e57: pop    rbx
    0x2230e58: pop    r14
    0x2230e5a: ret
    0x2230e5b: mov    r14,rax
    0x2230e5e: mov    rdi,rbx
    0x2230e61: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2230e66: mov    rdi,r14
    0x2230e69: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2230e30";
}
// XP2 pending 0x227b2d0
GameCore::Definition::District_XP2::~District_XP2() {
    /* XP2 assembly
    0x227b2d0: push   rbx
    0x227b2d1: mov    rbx,rdi
    0x227b2d4: mov    rax,QWORD PTR [rip+0x188ff3d]        # 3b0b218 <vtable for GameCore::Definition::District_XP2+0xe67f0>
    0x227b2db: add    rax,0x10
    0x227b2df: mov    QWORD PTR [rbx],rax
    0x227b2e2: lea    rdi,[rbx+0x20]
    0x227b2e6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b2eb: mov    rdi,rbx
    0x227b2ee: pop    rbx
    0x227b2ef: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227b2d0";
}
// XP2 pending 0x227b300
GameCore::Definition::District_XP2::~District_XP2() {
    /* XP2 assembly
    0x227b300: push   rbx
    0x227b301: mov    rbx,rdi
    0x227b304: call   1f15500 <GameCore::Definition::District_XP2::~District_XP2()@plt>
    0x227b309: mov    rdi,rbx
    0x227b30c: pop    rbx
    0x227b30d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227b300";
}
// XP2 pending 0x2230e70
void GameCore::Definition::District_XP2::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2230e70: mov    DWORD PTR [rdi+0x10],esi
    0x2230e73: ret
    */
    throw "TODO: reconstruct 0x2230e70";
}
// XP2 pending 0x22c4570
void GameCore::Definition::District_XP2::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22c4570: mov    DWORD PTR [rdi+0x14],esi
    0x22c4573: ret
    */
    throw "TODO: reconstruct 0x22c4570";
}
// XP2 pending 0x231bb30
const char * GameCore::Definition::District_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231bb30: add    rdi,0x20
    0x231bb34: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231bb30";
}
// XP2 pending 0x2230e80
void GameCore::Definition::District_XP2::SetAttackRange(int32 attackRange) {
    /* XP2 assembly
    0x2230e80: mov    DWORD PTR [rdi+0x1c],esi
    0x2230e83: ret
    */
    throw "TODO: reconstruct 0x2230e80";
}
// XP2 pending 0x2230e90
void GameCore::Definition::District_XP2::SetIsCanal(bool canal) {
    /* XP2 assembly
    0x2230e90: mov    al,BYTE PTR [rdi+0x28]
    0x2230e93: and    al,0xfe
    0x2230e95: or     al,sil
    0x2230e98: mov    BYTE PTR [rdi+0x28],al
    0x2230e9b: ret
    */
    throw "TODO: reconstruct 0x2230e90";
}
// XP2 pending 0x21f5be0
void GameCore::Definition::District_XP2::SetDistrictType(const char * districtType) {
    /* XP2 assembly
    0x21f5be0: push   r14
    0x21f5be2: push   rbx
    0x21f5be3: push   rax
    0x21f5be4: mov    rbx,rsi
    0x21f5be7: mov    r14,rdi
    0x21f5bea: lea    rdi,[r14+0x20]
    0x21f5bee: test   rbx,rbx
    0x21f5bf1: je     21f5c05
    0x21f5bf3: mov    rsi,rbx
    0x21f5bf6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f5bfb: mov    rdi,rbx
    0x21f5bfe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f5c03: jmp    21f5c0c
    0x21f5c05: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f5c0a: xor    eax,eax
    0x21f5c0c: mov    DWORD PTR [r14+0x18],eax
    0x21f5c10: add    rsp,0x8
    0x21f5c14: pop    rbx
    0x21f5c15: pop    r14
    0x21f5c17: ret
    */
    throw "TODO: reconstruct 0x21f5be0";
}
// XP2 pending 0x2230ea0
void GameCore::Definition::District_XP2::SetIsOnePerRiver(bool onePerRiver) {
    /* XP2 assembly
    0x2230ea0: mov    al,BYTE PTR [rdi+0x28]
    0x2230ea3: add    sil,sil
    0x2230ea6: and    al,0xfd
    0x2230ea8: or     al,sil
    0x2230eab: mov    BYTE PTR [rdi+0x28],al
    0x2230eae: ret
    */
    throw "TODO: reconstruct 0x2230ea0";
}
// XP2 pending 0x2230eb0
void GameCore::Definition::District_XP2::SetIsPreventsDrought(bool preventsDrought) {
    /* XP2 assembly
    0x2230eb0: mov    al,BYTE PTR [rdi+0x28]
    0x2230eb3: shl    sil,0x2
    0x2230eb7: and    al,0xfb
    0x2230eb9: or     al,sil
    0x2230ebc: mov    BYTE PTR [rdi+0x28],al
    0x2230ebf: ret
    */
    throw "TODO: reconstruct 0x2230eb0";
}
// XP2 pending 0x2230ec0
void GameCore::Definition::District_XP2::SetIsPreventsFloods(bool preventsFloods) {
    /* XP2 assembly
    0x2230ec0: mov    al,BYTE PTR [rdi+0x28]
    0x2230ec3: shl    sil,0x3
    0x2230ec7: and    al,0xf7
    0x2230ec9: or     al,sil
    0x2230ecc: mov    BYTE PTR [rdi+0x28],al
    0x2230ecf: ret
    */
    throw "TODO: reconstruct 0x2230ec0";
}
// XP2 pending 0x231bb00
void GameCore::Definition::District_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231bb00: push   r14
    0x231bb02: push   rbx
    0x231bb03: push   rax
    0x231bb04: mov    r14,rsi
    0x231bb07: mov    rbx,rdi
    0x231bb0a: call   1f997c0 <GameCore::Definition::District_XP2::GetTypeName() const@plt>
    0x231bb0f: mov    rdi,rbx
    0x231bb12: mov    rsi,r14
    0x231bb15: mov    rdx,rax
    0x231bb18: add    rsp,0x8
    0x231bb1c: pop    rbx
    0x231bb1d: pop    r14
    0x231bb1f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231bb00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::District_XP2CollectionBuilder
// XP2 pending 0x21f5c20
GameCore::Definition::District_XP2 * GameCore::Definition::District_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f5c20: push   r14
    0x21f5c22: push   rbx
    0x21f5c23: push   rax
    0x21f5c24: mov    rbx,rdi
    0x21f5c27: mov    edi,0x30
    0x21f5c2c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f5c31: mov    r14,rax
    0x21f5c34: xorps  xmm0,xmm0
    0x21f5c37: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f5c3c: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f5c41: movaps XMMWORD PTR [r14],xmm0
    0x21f5c45: mov    rdi,r14
    0x21f5c48: call   1f70690 <GameCore::Definition::District_XP2::District_XP2()@plt>
    0x21f5c4d: mov    rax,QWORD PTR [rbx]
    0x21f5c50: xor    esi,esi
    0x21f5c52: mov    rdi,rbx
    0x21f5c55: call   QWORD PTR [rax+0xf8]
    0x21f5c5b: mov    rdi,r14
    0x21f5c5e: mov    esi,eax
    0x21f5c60: call   1f43610 <GameCore::Definition::District_XP2::SetDatabaseRowId(int)@plt>
    0x21f5c65: mov    rax,QWORD PTR [rbx]
    0x21f5c68: mov    esi,0x1
    0x21f5c6d: mov    rdi,rbx
    0x21f5c70: call   QWORD PTR [rax+0xf8]
    0x21f5c76: mov    rdi,r14
    0x21f5c79: mov    esi,eax
    0x21f5c7b: call   1efd2a0 <GameCore::Definition::District_XP2::SetAttackRange(int)@plt>
    0x21f5c80: mov    rax,QWORD PTR [rbx]
    0x21f5c83: mov    esi,0x2
    0x21f5c88: mov    rdi,rbx
    0x21f5c8b: call   QWORD PTR [rax+0xf0]
    0x21f5c91: movzx  esi,al
    0x21f5c94: mov    rdi,r14
    0x21f5c97: call   1f75030 <GameCore::Definition::District_XP2::SetIsCanal(bool)@plt>
    0x21f5c9c: mov    rax,QWORD PTR [rbx]
    0x21f5c9f: mov    esi,0x3
    0x21f5ca4: mov    rdi,rbx
    0x21f5ca7: call   QWORD PTR [rax+0xe8]
    0x21f5cad: mov    rdi,r14
    0x21f5cb0: mov    rsi,rax
    0x21f5cb3: call   1f6a990 <GameCore::Definition::District_XP2::SetDistrictType(char const*)@plt>
    0x21f5cb8: mov    rax,QWORD PTR [rbx]
    0x21f5cbb: mov    esi,0x4
    0x21f5cc0: mov    rdi,rbx
    0x21f5cc3: call   QWORD PTR [rax+0xf0]
    0x21f5cc9: movzx  esi,al
    0x21f5ccc: mov    rdi,r14
    0x21f5ccf: call   1f3ef80 <GameCore::Definition::District_XP2::SetIsOnePerRiver(bool)@plt>
    0x21f5cd4: mov    rax,QWORD PTR [rbx]
    0x21f5cd7: mov    esi,0x5
    0x21f5cdc: mov    rdi,rbx
    0x21f5cdf: call   QWORD PTR [rax+0xf0]
    0x21f5ce5: movzx  esi,al
    0x21f5ce8: mov    rdi,r14
    0x21f5ceb: call   1f22220 <GameCore::Definition::District_XP2::SetIsPreventsDrought(bool)@plt>
    0x21f5cf0: mov    rax,QWORD PTR [rbx]
    0x21f5cf3: mov    esi,0x6
    0x21f5cf8: mov    rdi,rbx
    0x21f5cfb: call   QWORD PTR [rax+0xf0]
    0x21f5d01: movzx  esi,al
    0x21f5d04: mov    rdi,r14
    0x21f5d07: call   1f11770 <GameCore::Definition::District_XP2::SetIsPreventsFloods(bool)@plt>
    0x21f5d0c: mov    rax,r14
    0x21f5d0f: add    rsp,0x8
    0x21f5d13: pop    rbx
    0x21f5d14: pop    r14
    0x21f5d16: ret
    0x21f5d17: mov    rbx,rax
    0x21f5d1a: mov    rdi,r14
    0x21f5d1d: call   1e79f60 <operator delete(void*)@plt>
    0x21f5d22: mov    rdi,rbx
    0x21f5d25: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f5c20";
}
// XP2 pending 0x21f5d30
const char * GameCore::Definition::District_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f5d30: lea    rax,[rip+0xc4427f]        # 2e39fb6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4396>
    0x21f5d37: ret
    */
    throw "TODO: reconstruct 0x21f5d30";
}
// XP2 pending 0x21f5d40
const char * GameCore::Definition::District_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f5d40: lea    rax,[rip+0xc44292]        # 2e39fd9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x43b9>
    0x21f5d47: ret
    */
    throw "TODO: reconstruct 0x21f5d40";
}
#endif // XP2 scaffold
