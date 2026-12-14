
#if 0 // XP2 scaffold
// GameCore::Definition::CivilizationCitizenName
// XP2 pending 0x222a420
GameCore::Definition::CivilizationCitizenName::CivilizationCitizenName() {
    /* XP2 assembly
    0x222a420: push   r15
    0x222a422: push   r14
    0x222a424: push   rbx
    0x222a425: mov    rbx,rdi
    0x222a428: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222a42d: mov    rax,QWORD PTR [rip+0x18ef5c4]        # 3b199f8 <vtable for GameCore::Definition::CivilizationCitizenName+0xf5910>
    0x222a434: add    rax,0x10
    0x222a438: mov    QWORD PTR [rbx],rax
    0x222a43b: lea    r14,[rbx+0x18]
    0x222a43f: mov    rdi,r14
    0x222a442: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222a447: lea    rdi,[rbx+0x20]
    0x222a44b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222a450: pop    rbx
    0x222a451: pop    r14
    0x222a453: pop    r15
    0x222a455: ret
    0x222a456: mov    r15,rax
    0x222a459: mov    rdi,r14
    0x222a45c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222a461: jmp    222a466
    0x222a463: mov    r15,rax
    0x222a466: mov    rdi,rbx
    0x222a469: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222a46e: mov    rdi,r15
    0x222a471: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222a420";
}
// XP2 pending 0x2279fb0
GameCore::Definition::CivilizationCitizenName::~CivilizationCitizenName() {
    /* XP2 assembly
    0x2279fb0: push   rbx
    0x2279fb1: mov    rbx,rdi
    0x2279fb4: mov    rax,QWORD PTR [rip+0x189fa3d]        # 3b199f8 <vtable for GameCore::Definition::CivilizationCitizenName+0xf5910>
    0x2279fbb: add    rax,0x10
    0x2279fbf: mov    QWORD PTR [rbx],rax
    0x2279fc2: lea    rdi,[rbx+0x20]
    0x2279fc6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279fcb: lea    rdi,[rbx+0x18]
    0x2279fcf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279fd4: mov    rdi,rbx
    0x2279fd7: pop    rbx
    0x2279fd8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2279fb0";
}
// XP2 pending 0x2279fe0
GameCore::Definition::CivilizationCitizenName::~CivilizationCitizenName() {
    /* XP2 assembly
    0x2279fe0: push   rbx
    0x2279fe1: mov    rbx,rdi
    0x2279fe4: call   1eab610 <GameCore::Definition::CivilizationCitizenName::~CivilizationCitizenName()@plt>
    0x2279fe9: mov    rdi,rbx
    0x2279fec: pop    rbx
    0x2279fed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2279fe0";
}
// XP2 pending 0x22897a0
int32 GameCore::Definition::CivilizationCitizenName::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22897a0: mov    eax,DWORD PTR [rdi+0x10]
    0x22897a3: ret
    */
    throw "TODO: reconstruct 0x22897a0";
}
// XP2 pending 0x222a480
void GameCore::Definition::CivilizationCitizenName::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x222a480: mov    DWORD PTR [rdi+0x10],esi
    0x222a483: ret
    */
    throw "TODO: reconstruct 0x222a480";
}
// XP2 pending 0x22b7d00
void GameCore::Definition::CivilizationCitizenName::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22b7d00: mov    DWORD PTR [rdi+0x14],esi
    0x22b7d03: ret
    */
    throw "TODO: reconstruct 0x22b7d00";
}
// XP2 pending 0x21efc90
void GameCore::Definition::CivilizationCitizenName::SetCitizenName(const char * citizenName) {
    /* XP2 assembly
    0x21efc90: add    rdi,0x18
    0x21efc94: test   rsi,rsi
    0x21efc97: je     21efc9e
    0x21efc99: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21efc9e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21efc90";
}
// XP2 pending 0x21efcb0
void GameCore::Definition::CivilizationCitizenName::SetCivilizationType(const char * civilizationType) {
    /* XP2 assembly
    0x21efcb0: add    rdi,0x20
    0x21efcb4: test   rsi,rsi
    0x21efcb7: je     21efcbe
    0x21efcb9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21efcbe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21efcb0";
}
// XP2 pending 0x222a490
void GameCore::Definition::CivilizationCitizenName::SetIsFemale(bool female) {
    /* XP2 assembly
    0x222a490: mov    al,BYTE PTR [rdi+0x28]
    0x222a493: and    al,0xfe
    0x222a495: or     al,sil
    0x222a498: mov    BYTE PTR [rdi+0x28],al
    0x222a49b: ret
    */
    throw "TODO: reconstruct 0x222a490";
}
// XP2 pending 0x222a4a0
void GameCore::Definition::CivilizationCitizenName::SetIsModern(bool modern) {
    /* XP2 assembly
    0x222a4a0: mov    al,BYTE PTR [rdi+0x28]
    0x222a4a3: add    sil,sil
    0x222a4a6: and    al,0xfd
    0x222a4a8: or     al,sil
    0x222a4ab: mov    BYTE PTR [rdi+0x28],al
    0x222a4ae: ret
    */
    throw "TODO: reconstruct 0x222a4a0";
}
// XP2 pending 0x231b390
void GameCore::Definition::CivilizationCitizenName::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b390: ret
    */
    throw "TODO: reconstruct 0x231b390";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivilizationCitizenNameCollectionBuilder
// XP2 pending 0x21efcd0
GameCore::Definition::CivilizationCitizenName * GameCore::Definition::CivilizationCitizenNameCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21efcd0: push   r14
    0x21efcd2: push   rbx
    0x21efcd3: push   rax
    0x21efcd4: mov    rbx,rdi
    0x21efcd7: mov    edi,0x30
    0x21efcdc: call   1e72570 <operator new(unsigned long)@plt>
    0x21efce1: mov    r14,rax
    0x21efce4: xorps  xmm0,xmm0
    0x21efce7: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21efcec: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21efcf1: movaps XMMWORD PTR [r14],xmm0
    0x21efcf5: mov    rdi,r14
    0x21efcf8: call   1fb6790 <GameCore::Definition::CivilizationCitizenName::CivilizationCitizenName()@plt>
    0x21efcfd: mov    rax,QWORD PTR [rbx]
    0x21efd00: xor    esi,esi
    0x21efd02: mov    rdi,rbx
    0x21efd05: call   QWORD PTR [rax+0xf8]
    0x21efd0b: mov    rdi,r14
    0x21efd0e: mov    esi,eax
    0x21efd10: call   1f3a720 <GameCore::Definition::CivilizationCitizenName::SetDatabaseRowId(int)@plt>
    0x21efd15: mov    rax,QWORD PTR [rbx]
    0x21efd18: mov    esi,0x1
    0x21efd1d: mov    rdi,rbx
    0x21efd20: call   QWORD PTR [rax+0xe8]
    0x21efd26: mov    rdi,r14
    0x21efd29: mov    rsi,rax
    0x21efd2c: call   1ef5bb0 <GameCore::Definition::CivilizationCitizenName::SetCitizenName(char const*)@plt>
    0x21efd31: mov    rax,QWORD PTR [rbx]
    0x21efd34: mov    esi,0x2
    0x21efd39: mov    rdi,rbx
    0x21efd3c: call   QWORD PTR [rax+0xe8]
    0x21efd42: mov    rdi,r14
    0x21efd45: mov    rsi,rax
    0x21efd48: call   1ec2d50 <GameCore::Definition::CivilizationCitizenName::SetCivilizationType(char const*)@plt>
    0x21efd4d: mov    rax,QWORD PTR [rbx]
    0x21efd50: mov    esi,0x3
    0x21efd55: mov    rdi,rbx
    0x21efd58: call   QWORD PTR [rax+0xf0]
    0x21efd5e: movzx  esi,al
    0x21efd61: mov    rdi,r14
    0x21efd64: call   1e17750 <GameCore::Definition::CivilizationCitizenName::SetIsFemale(bool)@plt>
    0x21efd69: mov    rax,QWORD PTR [rbx]
    0x21efd6c: mov    esi,0x4
    0x21efd71: mov    rdi,rbx
    0x21efd74: call   QWORD PTR [rax+0xf0]
    0x21efd7a: movzx  esi,al
    0x21efd7d: mov    rdi,r14
    0x21efd80: call   1f47e70 <GameCore::Definition::CivilizationCitizenName::SetIsModern(bool)@plt>
    0x21efd85: mov    rax,r14
    0x21efd88: add    rsp,0x8
    0x21efd8c: pop    rbx
    0x21efd8d: pop    r14
    0x21efd8f: ret
    0x21efd90: mov    rbx,rax
    0x21efd93: mov    rdi,r14
    0x21efd96: call   1e79f60 <operator delete(void*)@plt>
    0x21efd9b: mov    rdi,rbx
    0x21efd9e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21efcd0";
}
// XP2 pending 0x21efdb0
const char * GameCore::Definition::CivilizationCitizenNameCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21efdb0: lea    rax,[rip+0xc48398]        # 2e3814f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x252f>
    0x21efdb7: ret
    */
    throw "TODO: reconstruct 0x21efdb0";
}
// XP2 pending 0x21efdc0
const char * GameCore::Definition::CivilizationCitizenNameCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21efdc0: lea    rax,[rip+0xc483b6]        # 2e3817d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x255d>
    0x21efdc7: ret
    */
    throw "TODO: reconstruct 0x21efdc0";
}
#endif // XP2 scaffold
