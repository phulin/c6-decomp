
#if 0 // XP2 scaffold
// GameCore::Definition::PrevailingWind
// XP2 pending 0x2241f40
GameCore::Definition::PrevailingWind::PrevailingWind() {
    /* XP2 assembly
    0x2241f40: push   r14
    0x2241f42: push   rbx
    0x2241f43: push   rax
    0x2241f44: mov    rbx,rdi
    0x2241f47: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2241f4c: mov    rax,QWORD PTR [rip+0x18cee95]        # 3b10de8 <vtable for GameCore::Definition::PrevailingWind+0xea640>
    0x2241f53: add    rax,0x10
    0x2241f57: mov    QWORD PTR [rbx],rax
    0x2241f5a: lea    rdi,[rbx+0x28]
    0x2241f5e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2241f63: add    rsp,0x8
    0x2241f67: pop    rbx
    0x2241f68: pop    r14
    0x2241f6a: ret
    0x2241f6b: mov    r14,rax
    0x2241f6e: mov    rdi,rbx
    0x2241f71: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2241f76: mov    rdi,r14
    0x2241f79: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2241f40";
}
// XP2 pending 0x227ea40
GameCore::Definition::PrevailingWind::~PrevailingWind() {
    /* XP2 assembly
    0x227ea40: push   rbx
    0x227ea41: mov    rbx,rdi
    0x227ea44: mov    rax,QWORD PTR [rip+0x189239d]        # 3b10de8 <vtable for GameCore::Definition::PrevailingWind+0xea640>
    0x227ea4b: add    rax,0x10
    0x227ea4f: mov    QWORD PTR [rbx],rax
    0x227ea52: lea    rdi,[rbx+0x28]
    0x227ea56: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ea5b: mov    rdi,rbx
    0x227ea5e: pop    rbx
    0x227ea5f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227ea40";
}
// XP2 pending 0x227ea70
GameCore::Definition::PrevailingWind::~PrevailingWind() {
    /* XP2 assembly
    0x227ea70: push   rbx
    0x227ea71: mov    rbx,rdi
    0x227ea74: call   1f7c0c0 <GameCore::Definition::PrevailingWind::~PrevailingWind()@plt>
    0x227ea79: mov    rdi,rbx
    0x227ea7c: pop    rbx
    0x227ea7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227ea70";
}
// XP2 pending 0x2241f80
void GameCore::Definition::PrevailingWind::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2241f80: mov    DWORD PTR [rdi+0x10],esi
    0x2241f83: ret
    */
    throw "TODO: reconstruct 0x2241f80";
}
// XP2 pending 0x22f0e30
void GameCore::Definition::PrevailingWind::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22f0e30: mov    DWORD PTR [rdi+0x14],esi
    0x22f0e33: ret
    */
    throw "TODO: reconstruct 0x22f0e30";
}
// XP2 pending 0x2205c70
void GameCore::Definition::PrevailingWind::SetDirectionType(const char * directionType) {
    /* XP2 assembly
    0x2205c70: add    rdi,0x28
    0x2205c74: test   rsi,rsi
    0x2205c77: je     2205c7e
    0x2205c79: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2205c7e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2205c70";
}
// XP2 pending 0x2241f90
void GameCore::Definition::PrevailingWind::SetMaximumLatitude(int32 maximumLatitude) {
    /* XP2 assembly
    0x2241f90: mov    DWORD PTR [rdi+0x18],esi
    0x2241f93: ret
    */
    throw "TODO: reconstruct 0x2241f90";
}
// XP2 pending 0x2241fa0
void GameCore::Definition::PrevailingWind::SetMinimumLatitude(int32 minimumLatitude) {
    /* XP2 assembly
    0x2241fa0: mov    DWORD PTR [rdi+0x1c],esi
    0x2241fa3: ret
    */
    throw "TODO: reconstruct 0x2241fa0";
}
// XP2 pending 0x2241fb0
void GameCore::Definition::PrevailingWind::SetWeight(int32 weight) {
    /* XP2 assembly
    0x2241fb0: mov    DWORD PTR [rdi+0x20],esi
    0x2241fb3: ret
    */
    throw "TODO: reconstruct 0x2241fb0";
}
// XP2 pending 0x231d550
void GameCore::Definition::PrevailingWind::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d550: ret
    */
    throw "TODO: reconstruct 0x231d550";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::PrevailingWindCollectionBuilder
// XP2 pending 0x2205c90
GameCore::Definition::PrevailingWind * GameCore::Definition::PrevailingWindCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2205c90: push   r14
    0x2205c92: push   rbx
    0x2205c93: push   rax
    0x2205c94: mov    rbx,rdi
    0x2205c97: mov    edi,0x30
    0x2205c9c: call   1e72570 <operator new(unsigned long)@plt>
    0x2205ca1: mov    r14,rax
    0x2205ca4: xorps  xmm0,xmm0
    0x2205ca7: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2205cac: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2205cb1: movaps XMMWORD PTR [r14],xmm0
    0x2205cb5: mov    rdi,r14
    0x2205cb8: call   1e66450 <GameCore::Definition::PrevailingWind::PrevailingWind()@plt>
    0x2205cbd: mov    rax,QWORD PTR [rbx]
    0x2205cc0: xor    esi,esi
    0x2205cc2: mov    rdi,rbx
    0x2205cc5: call   QWORD PTR [rax+0xf8]
    0x2205ccb: mov    rdi,r14
    0x2205cce: mov    esi,eax
    0x2205cd0: call   1ebb7e0 <GameCore::Definition::PrevailingWind::SetDatabaseRowId(int)@plt>
    0x2205cd5: mov    rax,QWORD PTR [rbx]
    0x2205cd8: mov    esi,0x1
    0x2205cdd: mov    rdi,rbx
    0x2205ce0: call   QWORD PTR [rax+0xe8]
    0x2205ce6: mov    rdi,r14
    0x2205ce9: mov    rsi,rax
    0x2205cec: call   1f128c0 <GameCore::Definition::PrevailingWind::SetDirectionType(char const*)@plt>
    0x2205cf1: mov    rax,QWORD PTR [rbx]
    0x2205cf4: mov    esi,0x2
    0x2205cf9: mov    rdi,rbx
    0x2205cfc: call   QWORD PTR [rax+0xf8]
    0x2205d02: mov    rdi,r14
    0x2205d05: mov    esi,eax
    0x2205d07: call   1ec1070 <GameCore::Definition::PrevailingWind::SetMaximumLatitude(int)@plt>
    0x2205d0c: mov    rax,QWORD PTR [rbx]
    0x2205d0f: mov    esi,0x3
    0x2205d14: mov    rdi,rbx
    0x2205d17: call   QWORD PTR [rax+0xf8]
    0x2205d1d: mov    rdi,r14
    0x2205d20: mov    esi,eax
    0x2205d22: call   1e48f90 <GameCore::Definition::PrevailingWind::SetMinimumLatitude(int)@plt>
    0x2205d27: mov    rax,QWORD PTR [rbx]
    0x2205d2a: mov    esi,0x4
    0x2205d2f: mov    rdi,rbx
    0x2205d32: call   QWORD PTR [rax+0xf8]
    0x2205d38: mov    rdi,r14
    0x2205d3b: mov    esi,eax
    0x2205d3d: call   1f3b710 <GameCore::Definition::PrevailingWind::SetWeight(int)@plt>
    0x2205d42: mov    rax,r14
    0x2205d45: add    rsp,0x8
    0x2205d49: pop    rbx
    0x2205d4a: pop    r14
    0x2205d4c: ret
    0x2205d4d: mov    rbx,rax
    0x2205d50: mov    rdi,r14
    0x2205d53: call   1e79f60 <operator delete(void*)@plt>
    0x2205d58: mov    rdi,rbx
    0x2205d5b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2205c90";
}
// XP2 pending 0x2205d60
const char * GameCore::Definition::PrevailingWindCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2205d60: lea    rax,[rip+0xc39317]        # 2e3f07e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x945e>
    0x2205d67: ret
    */
    throw "TODO: reconstruct 0x2205d60";
}
// XP2 pending 0x2205d70
const char * GameCore::Definition::PrevailingWindCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2205d70: lea    rax,[rip+0xc3932c]        # 2e3f0a3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9483>
    0x2205d77: ret
    */
    throw "TODO: reconstruct 0x2205d70";
}
#endif // XP2 scaffold
