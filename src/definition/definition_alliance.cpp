
#if 0 // XP2 scaffold
// GameCore::Definition::Alliance
// XP2 pending 0x2221860
GameCore::Definition::Alliance::Alliance() {
    /* XP2 assembly
    0x2221860: push   r15
    0x2221862: push   r14
    0x2221864: push   r12
    0x2221866: push   rbx
    0x2221867: push   rax
    0x2221868: mov    rbx,rdi
    0x222186b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2221870: mov    rax,QWORD PTR [rip+0x18ef901]        # 3b11178 <vtable for GameCore::Definition::Alliance+0xedb10>
    0x2221877: add    rax,0x10
    0x222187b: mov    QWORD PTR [rbx],rax
    0x222187e: lea    r14,[rbx+0x20]
    0x2221882: mov    rdi,r14
    0x2221885: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222188a: lea    r12,[rbx+0x28]
    0x222188e: mov    rdi,r12
    0x2221891: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221896: lea    rdi,[rbx+0x30]
    0x222189a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222189f: add    rbx,0x40
    0x22218a3: mov    rdi,rbx
    0x22218a6: add    rsp,0x8
    0x22218aa: pop    rbx
    0x22218ab: pop    r12
    0x22218ad: pop    r14
    0x22218af: pop    r15
    0x22218b1: jmp    1efd3d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::DefinitionReferenceCollection()@plt>
    0x22218b6: mov    r15,rax
    0x22218b9: mov    rdi,r12
    0x22218bc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22218c1: jmp    22218c6
    0x22218c3: mov    r15,rax
    0x22218c6: mov    rdi,r14
    0x22218c9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22218ce: jmp    22218d3
    0x22218d0: mov    r15,rax
    0x22218d3: mov    rdi,rbx
    0x22218d6: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22218db: mov    rdi,r15
    0x22218de: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2221860";
}
// XP2 pending 0x2278570
GameCore::Definition::Alliance::~Alliance() {
    /* XP2 assembly
    0x2278570: push   rbx
    0x2278571: mov    rbx,rdi
    0x2278574: mov    rax,QWORD PTR [rip+0x1898bfd]        # 3b11178 <vtable for GameCore::Definition::Alliance+0xedb10>
    0x227857b: add    rax,0x10
    0x227857f: mov    QWORD PTR [rbx],rax
    0x2278582: lea    rdi,[rbx+0x40]
    0x2278586: call   1eb82e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::~DefinitionReferenceCollection()@plt>
    0x227858b: lea    rdi,[rbx+0x30]
    0x227858f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278594: lea    rdi,[rbx+0x28]
    0x2278598: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227859d: lea    rdi,[rbx+0x20]
    0x22785a1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22785a6: mov    rdi,rbx
    0x22785a9: pop    rbx
    0x22785aa: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2278570";
}
// XP2 pending 0x22785b0
GameCore::Definition::Alliance::~Alliance() {
    /* XP2 assembly
    0x22785b0: push   rbx
    0x22785b1: mov    rbx,rdi
    0x22785b4: call   1e17360 <GameCore::Definition::Alliance::~Alliance()@plt>
    0x22785b9: mov    rdi,rbx
    0x22785bc: pop    rbx
    0x22785bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x22785b0";
}
// XP2 pending 0x2112910
int32 GameCore::Definition::Alliance::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2112910: mov    eax,DWORD PTR [rdi+0x10]
    0x2112913: ret
    */
    throw "TODO: reconstruct 0x2112910";
}
// XP2 pending 0x22218f0
void GameCore::Definition::Alliance::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22218f0: mov    DWORD PTR [rdi+0x10],esi
    0x22218f3: ret
    */
    throw "TODO: reconstruct 0x22218f0";
}
// XP2 pending 0x22aa2a0
void GameCore::Definition::Alliance::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22aa2a0: mov    DWORD PTR [rdi+0x14],esi
    0x22aa2a3: ret
    */
    throw "TODO: reconstruct 0x22aa2a0";
}
// XP2 pending 0x208ebd0
uint32 GameCore::Definition::Alliance::GetAllianceTypeHash() const {
    /* XP2 assembly
    0x208ebd0: mov    eax,DWORD PTR [rdi+0x18]
    0x208ebd3: ret
    */
    throw "TODO: reconstruct 0x208ebd0";
}
// XP2 pending 0x21e8dd0
void GameCore::Definition::Alliance::SetAllianceType(const char * allianceType) {
    /* XP2 assembly
    0x21e8dd0: push   r15
    0x21e8dd2: push   r14
    0x21e8dd4: push   rbx
    0x21e8dd5: sub    rsp,0x10
    0x21e8dd9: mov    rbx,rsi
    0x21e8ddc: mov    r14,rdi
    0x21e8ddf: test   rbx,rbx
    0x21e8de2: je     21e8e14
    0x21e8de4: lea    r15,[rsp+0x8]
    0x21e8de9: mov    rdi,r15
    0x21e8dec: mov    rsi,rbx
    0x21e8def: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e8df4: lea    rdi,[r14+0x30]
    0x21e8df8: mov    rsi,r15
    0x21e8dfb: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e8e00: lea    rdi,[rsp+0x8]
    0x21e8e05: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e8e0a: mov    rdi,rbx
    0x21e8e0d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21e8e12: jmp    21e8e1f
    0x21e8e14: lea    rdi,[r14+0x30]
    0x21e8e18: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e8e1d: xor    eax,eax
    0x21e8e1f: mov    DWORD PTR [r14+0x18],eax
    0x21e8e23: add    rsp,0x10
    0x21e8e27: pop    rbx
    0x21e8e28: pop    r14
    0x21e8e2a: pop    r15
    0x21e8e2c: ret
    0x21e8e2d: mov    rbx,rax
    0x21e8e30: lea    rdi,[rsp+0x8]
    0x21e8e35: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e8e3a: mov    rdi,rbx
    0x21e8e3d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e8dd0";
}
// XP2 pending 0x21e8e50
void GameCore::Definition::Alliance::SetDescription(const char * description) {
    /* XP2 assembly
    0x21e8e50: add    rdi,0x20
    0x21e8e54: test   rsi,rsi
    0x21e8e57: je     21e8e5e
    0x21e8e59: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e8e5e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21e8e50";
}
// XP2 pending 0x295c0b0
const char * GameCore::Definition::Alliance::GetName() const {
    /* XP2 assembly
    0x295c0b0: add    rdi,0x28
    0x295c0b4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x295c0b0";
}
// XP2 pending 0x21e8e70
void GameCore::Definition::Alliance::SetName(const char * name) {
    /* XP2 assembly
    0x21e8e70: add    rdi,0x28
    0x21e8e74: test   rsi,rsi
    0x21e8e77: je     21e8e7e
    0x21e8e79: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e8e7e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21e8e70";
}
// XP2 pending 0x2283240
void GameCore::Definition::Alliance::SetActionCollection(GameCore::Definition::DiplomaticActionReferenceCollection && actionCollection) {
    /* XP2 assembly
    0x2283240: add    rdi,0x40
    0x2283244: jmp    1e931f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>&&)@plt>
    */
    throw "TODO: reconstruct 0x2283240";
}
// XP2 pending 0x231ab90
void GameCore::Definition::Alliance::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ab90: push   r14
    0x231ab92: push   rbx
    0x231ab93: push   rax
    0x231ab94: mov    r14,rsi
    0x231ab97: mov    rbx,rdi
    0x231ab9a: call   1effde0 <GameCore::Definition::Alliance::GetTypeName() const@plt>
    0x231ab9f: mov    rdi,rbx
    0x231aba2: mov    rsi,r14
    0x231aba5: mov    rdx,rax
    0x231aba8: add    rsp,0x8
    0x231abac: pop    rbx
    0x231abad: pop    r14
    0x231abaf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231ab90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AllianceActionCollectionPropertyBuilder
// XP2 pending 0x2282fa0
const char * GameCore::Definition::AllianceActionCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2282fa0: lea    rax,[rip+0xbc1a01]        # 2e449a8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xed88>
    0x2282fa7: ret
    */
    throw "TODO: reconstruct 0x2282fa0";
}
// XP2 pending 0x2283000
void GameCore::Definition::AllianceActionCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Alliance * alliance, GameCore::Definition::DiplomaticActionReferenceCollection && actionCollection) {
    /* XP2 assembly
    0x2283000: jmp    1e1b490 <GameCore::Definition::Alliance::SetActionCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>&&)@plt>
    */
    throw "TODO: reconstruct 0x2283000";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AllianceCollectionBuilder
// XP2 pending 0x21e8e90
GameCore::Definition::Alliance * GameCore::Definition::AllianceCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21e8e90: push   r14
    0x21e8e92: push   rbx
    0x21e8e93: push   rax
    0x21e8e94: mov    r14,rdi
    0x21e8e97: mov    edi,0x58
    0x21e8e9c: call   1e72570 <operator new(unsigned long)@plt>
    0x21e8ea1: mov    rbx,rax
    0x21e8ea4: xorps  xmm0,xmm0
    0x21e8ea7: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x21e8eab: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21e8eaf: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21e8eb3: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21e8eb7: movaps XMMWORD PTR [rbx],xmm0
    0x21e8eba: mov    QWORD PTR [rbx+0x50],0x0
    0x21e8ec2: mov    rdi,rbx
    0x21e8ec5: call   1e8bb00 <GameCore::Definition::Alliance::Alliance()@plt>
    0x21e8eca: mov    rax,QWORD PTR [r14]
    0x21e8ecd: xor    esi,esi
    0x21e8ecf: mov    rdi,r14
    0x21e8ed2: call   QWORD PTR [rax+0xf8]
    0x21e8ed8: mov    rdi,rbx
    0x21e8edb: mov    esi,eax
    0x21e8edd: call   1f08990 <GameCore::Definition::Alliance::SetDatabaseRowId(int)@plt>
    0x21e8ee2: mov    rax,QWORD PTR [r14]
    0x21e8ee5: mov    esi,0x1
    0x21e8eea: mov    rdi,r14
    0x21e8eed: call   QWORD PTR [rax+0xd0]
    0x21e8ef3: cmp    eax,0x5
    0x21e8ef6: jne    21e8eff
    0x21e8ef8: xor    esi,esi
    0x21e8efa: mov    rdi,rbx
    0x21e8efd: jmp    21e8f16
    0x21e8eff: mov    rax,QWORD PTR [r14]
    0x21e8f02: mov    esi,0x1
    0x21e8f07: mov    rdi,r14
    0x21e8f0a: call   QWORD PTR [rax+0xe8]
    0x21e8f10: mov    rdi,rbx
    0x21e8f13: mov    rsi,rax
    0x21e8f16: call   1f20b80 <GameCore::Definition::Alliance::SetAllianceType(char const*)@plt>
    0x21e8f1b: mov    rax,QWORD PTR [r14]
    0x21e8f1e: mov    esi,0x2
    0x21e8f23: mov    rdi,r14
    0x21e8f26: call   QWORD PTR [rax+0xe8]
    0x21e8f2c: mov    rdi,rbx
    0x21e8f2f: mov    rsi,rax
    0x21e8f32: call   1e1af20 <GameCore::Definition::Alliance::SetDescription(char const*)@plt>
    0x21e8f37: mov    rax,QWORD PTR [r14]
    0x21e8f3a: mov    esi,0x3
    0x21e8f3f: mov    rdi,r14
    0x21e8f42: call   QWORD PTR [rax+0xe8]
    0x21e8f48: mov    rdi,rbx
    0x21e8f4b: mov    rsi,rax
    0x21e8f4e: call   1eb0ab0 <GameCore::Definition::Alliance::SetName(char const*)@plt>
    0x21e8f53: mov    rax,rbx
    0x21e8f56: add    rsp,0x8
    0x21e8f5a: pop    rbx
    0x21e8f5b: pop    r14
    0x21e8f5d: ret
    0x21e8f5e: mov    r14,rax
    0x21e8f61: mov    rdi,rbx
    0x21e8f64: call   1e79f60 <operator delete(void*)@plt>
    0x21e8f69: mov    rdi,r14
    0x21e8f6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e8e90";
}
// XP2 pending 0x21e8f80
const char * GameCore::Definition::AllianceCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21e8f80: lea    rax,[rip+0xc4d3df]        # 2e36366 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x746>
    0x21e8f87: ret
    */
    throw "TODO: reconstruct 0x21e8f80";
}
// XP2 pending 0x21e8f90
const char * GameCore::Definition::AllianceCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21e8f90: lea    rax,[rip+0xc4d3ee]        # 2e36385 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x765>
    0x21e8f97: ret
    */
    throw "TODO: reconstruct 0x21e8f90";
}
#endif // XP2 scaffold
