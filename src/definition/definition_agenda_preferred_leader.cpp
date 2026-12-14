
#if 0 // XP2 scaffold
// GameCore::Definition::AgendaPreferredLeader
// XP2 pending 0x2220d20
GameCore::Definition::AgendaPreferredLeader::AgendaPreferredLeader() {
    /* XP2 assembly
    0x2220d20: push   r15
    0x2220d22: push   r14
    0x2220d24: push   rbx
    0x2220d25: mov    rbx,rdi
    0x2220d28: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2220d2d: mov    rax,QWORD PTR [rip+0x18f51fc]        # 3b15f30 <vtable for GameCore::Definition::AgendaPreferredLeader+0xf2ac8>
    0x2220d34: add    rax,0x10
    0x2220d38: mov    QWORD PTR [rbx],rax
    0x2220d3b: lea    r14,[rbx+0x20]
    0x2220d3f: mov    rdi,r14
    0x2220d42: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2220d47: lea    rdi,[rbx+0x28]
    0x2220d4b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2220d50: pop    rbx
    0x2220d51: pop    r14
    0x2220d53: pop    r15
    0x2220d55: ret
    0x2220d56: mov    r15,rax
    0x2220d59: mov    rdi,r14
    0x2220d5c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2220d61: jmp    2220d66
    0x2220d63: mov    r15,rax
    0x2220d66: mov    rdi,rbx
    0x2220d69: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2220d6e: mov    rdi,r15
    0x2220d71: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2220d20";
}
// XP2 pending 0x22782a0
GameCore::Definition::AgendaPreferredLeader::~AgendaPreferredLeader() {
    /* XP2 assembly
    0x22782a0: push   rbx
    0x22782a1: mov    rbx,rdi
    0x22782a4: mov    rax,QWORD PTR [rip+0x189dc85]        # 3b15f30 <vtable for GameCore::Definition::AgendaPreferredLeader+0xf2ac8>
    0x22782ab: add    rax,0x10
    0x22782af: mov    QWORD PTR [rbx],rax
    0x22782b2: lea    rdi,[rbx+0x28]
    0x22782b6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22782bb: lea    rdi,[rbx+0x20]
    0x22782bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22782c4: mov    rdi,rbx
    0x22782c7: pop    rbx
    0x22782c8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x22782a0";
}
// XP2 pending 0x22782d0
GameCore::Definition::AgendaPreferredLeader::~AgendaPreferredLeader() {
    /* XP2 assembly
    0x22782d0: push   rbx
    0x22782d1: mov    rbx,rdi
    0x22782d4: call   1e714b0 <GameCore::Definition::AgendaPreferredLeader::~AgendaPreferredLeader()@plt>
    0x22782d9: mov    rdi,rbx
    0x22782dc: pop    rbx
    0x22782dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x22782d0";
}
// XP2 pending 0x2282d10
int32 GameCore::Definition::AgendaPreferredLeader::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2282d10: mov    eax,DWORD PTR [rdi+0x10]
    0x2282d13: ret
    */
    throw "TODO: reconstruct 0x2282d10";
}
// XP2 pending 0x2220d80
void GameCore::Definition::AgendaPreferredLeader::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2220d80: mov    DWORD PTR [rdi+0x10],esi
    0x2220d83: ret
    */
    throw "TODO: reconstruct 0x2220d80";
}
// XP2 pending 0x22a7620
void GameCore::Definition::AgendaPreferredLeader::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22a7620: mov    DWORD PTR [rdi+0x14],esi
    0x22a7623: ret
    */
    throw "TODO: reconstruct 0x22a7620";
}
// XP2 pending 0x21e81e0
void GameCore::Definition::AgendaPreferredLeader::SetAgendaType(const char * agendaType) {
    /* XP2 assembly
    0x21e81e0: add    rdi,0x20
    0x21e81e4: test   rsi,rsi
    0x21e81e7: je     21e81ee
    0x21e81e9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e81ee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21e81e0";
}
// XP2 pending 0x21e8200
void GameCore::Definition::AgendaPreferredLeader::SetLeaderType(const char * leaderType) {
    /* XP2 assembly
    0x21e8200: add    rdi,0x28
    0x21e8204: test   rsi,rsi
    0x21e8207: je     21e820e
    0x21e8209: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e820e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21e8200";
}
// XP2 pending 0x2220d90
void GameCore::Definition::AgendaPreferredLeader::SetPercentageChance(int32 percentageChance) {
    /* XP2 assembly
    0x2220d90: mov    DWORD PTR [rdi+0x18],esi
    0x2220d93: ret
    */
    throw "TODO: reconstruct 0x2220d90";
}
// XP2 pending 0x2282d90
void GameCore::Definition::AgendaPreferredLeader::SetLeaderReference(const GameCore::Definition::Leader * leaderReference) {
    /* XP2 assembly
    0x2282d90: mov    QWORD PTR [rdi+0x30],rsi
    0x2282d94: ret
    */
    throw "TODO: reconstruct 0x2282d90";
}
// XP2 pending 0x2282dc0
void GameCore::Definition::AgendaPreferredLeader::SetRandomAgendaReference(const GameCore::Definition::RandomAgenda * randomAgendaReference) {
    /* XP2 assembly
    0x2282dc0: mov    QWORD PTR [rdi+0x38],rsi
    0x2282dc4: ret
    */
    throw "TODO: reconstruct 0x2282dc0";
}
// XP2 pending 0x231a9d0
void GameCore::Definition::AgendaPreferredLeader::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231a9d0: ret
    */
    throw "TODO: reconstruct 0x231a9d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AgendaPreferredLeaderCollectionBuilder
// XP2 pending 0x21e8220
GameCore::Definition::AgendaPreferredLeader * GameCore::Definition::AgendaPreferredLeaderCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21e8220: push   r14
    0x21e8222: push   rbx
    0x21e8223: push   rax
    0x21e8224: mov    r14,rdi
    0x21e8227: mov    edi,0x40
    0x21e822c: call   1e72570 <operator new(unsigned long)@plt>
    0x21e8231: mov    rbx,rax
    0x21e8234: xorps  xmm0,xmm0
    0x21e8237: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21e823b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21e823f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21e8243: movaps XMMWORD PTR [rbx],xmm0
    0x21e8246: mov    rdi,rbx
    0x21e8249: call   1e414c0 <GameCore::Definition::AgendaPreferredLeader::AgendaPreferredLeader()@plt>
    0x21e824e: mov    rax,QWORD PTR [r14]
    0x21e8251: xor    esi,esi
    0x21e8253: mov    rdi,r14
    0x21e8256: call   QWORD PTR [rax+0xf8]
    0x21e825c: mov    rdi,rbx
    0x21e825f: mov    esi,eax
    0x21e8261: call   1f30450 <GameCore::Definition::AgendaPreferredLeader::SetDatabaseRowId(int)@plt>
    0x21e8266: mov    rax,QWORD PTR [r14]
    0x21e8269: mov    esi,0x1
    0x21e826e: mov    rdi,r14
    0x21e8271: call   QWORD PTR [rax+0xe8]
    0x21e8277: mov    rdi,rbx
    0x21e827a: mov    rsi,rax
    0x21e827d: call   1e194b0 <GameCore::Definition::AgendaPreferredLeader::SetAgendaType(char const*)@plt>
    0x21e8282: mov    rax,QWORD PTR [r14]
    0x21e8285: mov    esi,0x2
    0x21e828a: mov    rdi,r14
    0x21e828d: call   QWORD PTR [rax+0xe8]
    0x21e8293: mov    rdi,rbx
    0x21e8296: mov    rsi,rax
    0x21e8299: call   1e4ac60 <GameCore::Definition::AgendaPreferredLeader::SetLeaderType(char const*)@plt>
    0x21e829e: mov    rax,QWORD PTR [r14]
    0x21e82a1: mov    esi,0x3
    0x21e82a6: mov    rdi,r14
    0x21e82a9: call   QWORD PTR [rax+0xf8]
    0x21e82af: mov    rdi,rbx
    0x21e82b2: mov    esi,eax
    0x21e82b4: call   1e6a930 <GameCore::Definition::AgendaPreferredLeader::SetPercentageChance(int)@plt>
    0x21e82b9: mov    rax,rbx
    0x21e82bc: add    rsp,0x8
    0x21e82c0: pop    rbx
    0x21e82c1: pop    r14
    0x21e82c3: ret
    0x21e82c4: mov    r14,rax
    0x21e82c7: mov    rdi,rbx
    0x21e82ca: call   1e79f60 <operator delete(void*)@plt>
    0x21e82cf: mov    rdi,r14
    0x21e82d2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e8220";
}
// XP2 pending 0x21e82e0
const char * GameCore::Definition::AgendaPreferredLeaderCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21e82e0: lea    rax,[rip+0xc4dc8c]        # 2e35f73 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x353>
    0x21e82e7: ret
    */
    throw "TODO: reconstruct 0x21e82e0";
}
// XP2 pending 0x21e82f0
const char * GameCore::Definition::AgendaPreferredLeaderCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21e82f0: lea    rax,[rip+0xc4dca8]        # 2e35f9f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x37f>
    0x21e82f7: ret
    */
    throw "TODO: reconstruct 0x21e82f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AgendaPreferredLeaderLeaderReferencePropertyBuilder
// XP2 pending 0x2282ce0
const char * GameCore::Definition::AgendaPreferredLeaderLeaderReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2282ce0: lea    rax,[rip+0xbc183c]        # 2e44523 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xe903>
    0x2282ce7: ret
    */
    throw "TODO: reconstruct 0x2282ce0";
}
// XP2 pending 0x2282d70
void GameCore::Definition::AgendaPreferredLeaderLeaderReferencePropertyBuilder::AssignProperty(GameCore::Definition::AgendaPreferredLeader * agendaPreferredLeader, const GameCore::Definition::Leader * leaderReference) {
    /* XP2 assembly
    0x2282d70: jmp    1f14840 <GameCore::Definition::AgendaPreferredLeader::SetLeaderReference(GameCore::Definition::Leader const*)@plt>
    */
    throw "TODO: reconstruct 0x2282d70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder
// XP2 pending 0x2282da0
const char * GameCore::Definition::AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2282da0: lea    rax,[rip+0xbc1819]        # 2e445c0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xe9a0>
    0x2282da7: ret
    */
    throw "TODO: reconstruct 0x2282da0";
}
// XP2 pending 0x2282db0
void GameCore::Definition::AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder::AssignProperty(GameCore::Definition::AgendaPreferredLeader * agendaPreferredLeader, const GameCore::Definition::RandomAgenda * randomAgendaReference) {
    /* XP2 assembly
    0x2282db0: jmp    1ed27c0 <GameCore::Definition::AgendaPreferredLeader::SetRandomAgendaReference(GameCore::Definition::RandomAgenda const*)@plt>
    */
    throw "TODO: reconstruct 0x2282db0";
}
#endif // XP2 scaffold
