
#if 0 // XP2 scaffold
// GameCore::Definition::Project_XP1
// XP2 pending 0x2243810
GameCore::Definition::Project_XP1::Project_XP1() {
    /* XP2 assembly
    0x2243810: push   r14
    0x2243812: push   rbx
    0x2243813: push   rax
    0x2243814: mov    rbx,rdi
    0x2243817: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x224381c: mov    rax,QWORD PTR [rip+0x18d220d]        # 3b15a30 <vtable for GameCore::Definition::Project_XP1+0xef0c8>
    0x2243823: add    rax,0x10
    0x2243827: mov    QWORD PTR [rbx],rax
    0x224382a: lea    rdi,[rbx+0x20]
    0x224382e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2243833: add    rsp,0x8
    0x2243837: pop    rbx
    0x2243838: pop    r14
    0x224383a: ret
    0x224383b: mov    r14,rax
    0x224383e: mov    rdi,rbx
    0x2243841: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2243846: mov    rdi,r14
    0x2243849: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2243810";
}
// XP2 pending 0x227ee00
GameCore::Definition::Project_XP1::~Project_XP1() {
    /* XP2 assembly
    0x227ee00: push   rbx
    0x227ee01: mov    rbx,rdi
    0x227ee04: mov    rax,QWORD PTR [rip+0x1896c25]        # 3b15a30 <vtable for GameCore::Definition::Project_XP1+0xef0c8>
    0x227ee0b: add    rax,0x10
    0x227ee0f: mov    QWORD PTR [rbx],rax
    0x227ee12: lea    rdi,[rbx+0x20]
    0x227ee16: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ee1b: mov    rdi,rbx
    0x227ee1e: pop    rbx
    0x227ee1f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227ee00";
}
// XP2 pending 0x227ee30
GameCore::Definition::Project_XP1::~Project_XP1() {
    /* XP2 assembly
    0x227ee30: push   rbx
    0x227ee31: mov    rbx,rdi
    0x227ee34: call   1e1a5d0 <GameCore::Definition::Project_XP1::~Project_XP1()@plt>
    0x227ee39: mov    rdi,rbx
    0x227ee3c: pop    rbx
    0x227ee3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227ee30";
}
// XP2 pending 0x2243850
void GameCore::Definition::Project_XP1::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2243850: mov    DWORD PTR [rdi+0x10],esi
    0x2243853: ret
    */
    throw "TODO: reconstruct 0x2243850";
}
// XP2 pending 0x22f2a90
void GameCore::Definition::Project_XP1::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22f2a90: mov    DWORD PTR [rdi+0x14],esi
    0x22f2a93: ret
    */
    throw "TODO: reconstruct 0x22f2a90";
}
// XP2 pending 0x231d670
const char * GameCore::Definition::Project_XP1::GetTypeName() const {
    /* XP2 assembly
    0x231d670: add    rdi,0x20
    0x231d674: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231d670";
}
// XP2 pending 0x2243860
void GameCore::Definition::Project_XP1::SetIdentityPerCitizenChange(float identityPerCitizenChange) {
    /* XP2 assembly
    0x2243860: movss  DWORD PTR [rdi+0x1c],xmm0
    0x2243865: ret
    */
    throw "TODO: reconstruct 0x2243860";
}
// XP2 pending 0x2206f00
void GameCore::Definition::Project_XP1::SetProjectType(const char * projectType) {
    /* XP2 assembly
    0x2206f00: push   r14
    0x2206f02: push   rbx
    0x2206f03: push   rax
    0x2206f04: mov    rbx,rsi
    0x2206f07: mov    r14,rdi
    0x2206f0a: lea    rdi,[r14+0x20]
    0x2206f0e: test   rbx,rbx
    0x2206f11: je     2206f25
    0x2206f13: mov    rsi,rbx
    0x2206f16: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2206f1b: mov    rdi,rbx
    0x2206f1e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2206f23: jmp    2206f2c
    0x2206f25: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2206f2a: xor    eax,eax
    0x2206f2c: mov    DWORD PTR [r14+0x18],eax
    0x2206f30: add    rsp,0x8
    0x2206f34: pop    rbx
    0x2206f35: pop    r14
    0x2206f37: ret
    */
    throw "TODO: reconstruct 0x2206f00";
}
// XP2 pending 0x2243870
void GameCore::Definition::Project_XP1::SetIsUnlocksFromEffect(bool unlocksFromEffect) {
    /* XP2 assembly
    0x2243870: mov    al,BYTE PTR [rdi+0x28]
    0x2243873: and    al,0xfe
    0x2243875: or     al,sil
    0x2243878: mov    BYTE PTR [rdi+0x28],al
    0x224387b: ret
    */
    throw "TODO: reconstruct 0x2243870";
}
// XP2 pending 0x231d640
void GameCore::Definition::Project_XP1::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d640: push   r14
    0x231d642: push   rbx
    0x231d643: push   rax
    0x231d644: mov    r14,rsi
    0x231d647: mov    rbx,rdi
    0x231d64a: call   1facb30 <GameCore::Definition::Project_XP1::GetTypeName() const@plt>
    0x231d64f: mov    rdi,rbx
    0x231d652: mov    rsi,r14
    0x231d655: mov    rdx,rax
    0x231d658: add    rsp,0x8
    0x231d65c: pop    rbx
    0x231d65d: pop    r14
    0x231d65f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231d640";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Project_XP1CollectionBuilder
// XP2 pending 0x2206f40
GameCore::Definition::Project_XP1 * GameCore::Definition::Project_XP1CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2206f40: push   r14
    0x2206f42: push   rbx
    0x2206f43: push   rax
    0x2206f44: mov    r14,rdi
    0x2206f47: mov    edi,0x30
    0x2206f4c: call   1e72570 <operator new(unsigned long)@plt>
    0x2206f51: mov    rbx,rax
    0x2206f54: xorps  xmm0,xmm0
    0x2206f57: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2206f5b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2206f5f: movaps XMMWORD PTR [rbx],xmm0
    0x2206f62: mov    rdi,rbx
    0x2206f65: call   1e041e0 <GameCore::Definition::Project_XP1::Project_XP1()@plt>
    0x2206f6a: mov    rax,QWORD PTR [r14]
    0x2206f6d: xor    esi,esi
    0x2206f6f: mov    rdi,r14
    0x2206f72: call   QWORD PTR [rax+0xf8]
    0x2206f78: mov    rdi,rbx
    0x2206f7b: mov    esi,eax
    0x2206f7d: call   1f52910 <GameCore::Definition::Project_XP1::SetDatabaseRowId(int)@plt>
    0x2206f82: mov    rax,QWORD PTR [r14]
    0x2206f85: mov    esi,0x1
    0x2206f8a: mov    rdi,r14
    0x2206f8d: call   QWORD PTR [rax+0x118]
    0x2206f93: mov    rdi,rbx
    0x2206f96: call   1f9e9a0 <GameCore::Definition::Project_XP1::SetIdentityPerCitizenChange(float)@plt>
    0x2206f9b: mov    rax,QWORD PTR [r14]
    0x2206f9e: mov    esi,0x2
    0x2206fa3: mov    rdi,r14
    0x2206fa6: call   QWORD PTR [rax+0xe8]
    0x2206fac: mov    rdi,rbx
    0x2206faf: mov    rsi,rax
    0x2206fb2: call   1f389e0 <GameCore::Definition::Project_XP1::SetProjectType(char const*)@plt>
    0x2206fb7: mov    rax,QWORD PTR [r14]
    0x2206fba: mov    esi,0x3
    0x2206fbf: mov    rdi,r14
    0x2206fc2: call   QWORD PTR [rax+0xf0]
    0x2206fc8: movzx  esi,al
    0x2206fcb: mov    rdi,rbx
    0x2206fce: call   1e8f390 <GameCore::Definition::Project_XP1::SetIsUnlocksFromEffect(bool)@plt>
    0x2206fd3: mov    rax,rbx
    0x2206fd6: add    rsp,0x8
    0x2206fda: pop    rbx
    0x2206fdb: pop    r14
    0x2206fdd: ret
    0x2206fde: mov    r14,rax
    0x2206fe1: mov    rdi,rbx
    0x2206fe4: call   1e79f60 <operator delete(void*)@plt>
    0x2206fe9: mov    rdi,r14
    0x2206fec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2206f40";
}
// XP2 pending 0x2207000
const char * GameCore::Definition::Project_XP1CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2207000: lea    rax,[rip+0xc3856b]        # 2e3f572 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9952>
    0x2207007: ret
    */
    throw "TODO: reconstruct 0x2207000";
}
// XP2 pending 0x2207010
const char * GameCore::Definition::Project_XP1CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2207010: lea    rax,[rip+0xc3857d]        # 2e3f594 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9974>
    0x2207017: ret
    */
    throw "TODO: reconstruct 0x2207010";
}
#endif // XP2 scaffold
