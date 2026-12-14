
#if 0 // XP2 scaffold
// GameCore::Definition::ScenarioSpecificCommand
// XP2 pending 0x226dc10
GameCore::Definition::ScenarioSpecificCommand::ScenarioSpecificCommand() {
    /* XP2 assembly
    0x226dc10: push   r15
    0x226dc12: push   r14
    0x226dc14: push   r12
    0x226dc16: push   rbx
    0x226dc17: push   rax
    0x226dc18: mov    rbx,rdi
    0x226dc1b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226dc20: mov    rax,QWORD PTR [rip+0x18addb9]        # 3b1b9e0 <vtable for GameCore::Definition::ScenarioSpecificCommand+0xf44f8>
    0x226dc27: add    rax,0x10
    0x226dc2b: mov    QWORD PTR [rbx],rax
    0x226dc2e: lea    r14,[rbx+0x20]
    0x226dc32: mov    rdi,r14
    0x226dc35: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226dc3a: lea    r12,[rbx+0x28]
    0x226dc3e: mov    rdi,r12
    0x226dc41: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226dc46: lea    rdi,[rbx+0x30]
    0x226dc4a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226dc4f: add    rsp,0x8
    0x226dc53: pop    rbx
    0x226dc54: pop    r12
    0x226dc56: pop    r14
    0x226dc58: pop    r15
    0x226dc5a: ret
    0x226dc5b: mov    r15,rax
    0x226dc5e: mov    rdi,r12
    0x226dc61: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226dc66: jmp    226dc6b
    0x226dc68: mov    r15,rax
    0x226dc6b: mov    rdi,r14
    0x226dc6e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226dc73: jmp    226dc78
    0x226dc75: mov    r15,rax
    0x226dc78: mov    rdi,rbx
    0x226dc7b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226dc80: mov    rdi,r15
    0x226dc83: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226dc10";
}
// XP2 pending 0x22801c0
GameCore::Definition::ScenarioSpecificCommand::~ScenarioSpecificCommand() {
    /* XP2 assembly
    0x22801c0: push   rbx
    0x22801c1: mov    rbx,rdi
    0x22801c4: mov    rax,QWORD PTR [rip+0x189b815]        # 3b1b9e0 <vtable for GameCore::Definition::ScenarioSpecificCommand+0xf44f8>
    0x22801cb: add    rax,0x10
    0x22801cf: mov    QWORD PTR [rbx],rax
    0x22801d2: lea    rdi,[rbx+0x30]
    0x22801d6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22801db: lea    rdi,[rbx+0x28]
    0x22801df: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22801e4: lea    rdi,[rbx+0x20]
    0x22801e8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22801ed: mov    rdi,rbx
    0x22801f0: pop    rbx
    0x22801f1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x22801c0";
}
// XP2 pending 0x2280200
GameCore::Definition::ScenarioSpecificCommand::~ScenarioSpecificCommand() {
    /* XP2 assembly
    0x2280200: push   rbx
    0x2280201: mov    rbx,rdi
    0x2280204: call   1f6d180 <GameCore::Definition::ScenarioSpecificCommand::~ScenarioSpecificCommand()@plt>
    0x2280209: mov    rdi,rbx
    0x228020c: pop    rbx
    0x228020d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2280200";
}
// XP2 pending 0x226dc90
void GameCore::Definition::ScenarioSpecificCommand::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x226dc90: mov    DWORD PTR [rdi+0x10],esi
    0x226dc93: ret
    */
    throw "TODO: reconstruct 0x226dc90";
}
// XP2 pending 0x23028d0
void GameCore::Definition::ScenarioSpecificCommand::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x23028d0: mov    DWORD PTR [rdi+0x14],esi
    0x23028d3: ret
    */
    throw "TODO: reconstruct 0x23028d0";
}
// XP2 pending 0x2216fa0
void GameCore::Definition::ScenarioSpecificCommand::SetCommandName(const char * commandName) {
    /* XP2 assembly
    0x2216fa0: add    rdi,0x20
    0x2216fa4: test   rsi,rsi
    0x2216fa7: je     2216fae
    0x2216fa9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2216fae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2216fa0";
}
// XP2 pending 0x2216fc0
void GameCore::Definition::ScenarioSpecificCommand::SetTargetHeuristic(const char * targetHeuristic) {
    /* XP2 assembly
    0x2216fc0: push   r15
    0x2216fc2: push   r14
    0x2216fc4: push   rbx
    0x2216fc5: sub    rsp,0x10
    0x2216fc9: mov    rbx,rsi
    0x2216fcc: mov    r14,rdi
    0x2216fcf: test   rbx,rbx
    0x2216fd2: je     2217004
    0x2216fd4: lea    r15,[rsp+0x8]
    0x2216fd9: mov    rdi,r15
    0x2216fdc: mov    rsi,rbx
    0x2216fdf: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2216fe4: lea    rdi,[r14+0x30]
    0x2216fe8: mov    rsi,r15
    0x2216feb: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2216ff0: lea    rdi,[rsp+0x8]
    0x2216ff5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2216ffa: mov    rdi,rbx
    0x2216ffd: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2217002: jmp    221700f
    0x2217004: lea    rdi,[r14+0x30]
    0x2217008: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221700d: xor    eax,eax
    0x221700f: mov    DWORD PTR [r14+0x18],eax
    0x2217013: add    rsp,0x10
    0x2217017: pop    rbx
    0x2217018: pop    r14
    0x221701a: pop    r15
    0x221701c: ret
    0x221701d: mov    rbx,rax
    0x2217020: lea    rdi,[rsp+0x8]
    0x2217025: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221702a: mov    rdi,rbx
    0x221702d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2216fc0";
}
// XP2 pending 0x2217040
void GameCore::Definition::ScenarioSpecificCommand::SetTraitName(const char * traitName) {
    /* XP2 assembly
    0x2217040: add    rdi,0x28
    0x2217044: test   rsi,rsi
    0x2217047: je     221704e
    0x2217049: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221704e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2217040";
}
// XP2 pending 0x231e220
void GameCore::Definition::ScenarioSpecificCommand::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e220: ret
    */
    throw "TODO: reconstruct 0x231e220";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScenarioSpecificCommandCollectionBuilder
// XP2 pending 0x2217060
GameCore::Definition::ScenarioSpecificCommand * GameCore::Definition::ScenarioSpecificCommandCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2217060: push   r14
    0x2217062: push   rbx
    0x2217063: push   rax
    0x2217064: mov    r14,rdi
    0x2217067: mov    edi,0x40
    0x221706c: call   1e72570 <operator new(unsigned long)@plt>
    0x2217071: mov    rbx,rax
    0x2217074: xorps  xmm0,xmm0
    0x2217077: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x221707b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221707f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2217083: movaps XMMWORD PTR [rbx],xmm0
    0x2217086: mov    rdi,rbx
    0x2217089: call   1f106a0 <GameCore::Definition::ScenarioSpecificCommand::ScenarioSpecificCommand()@plt>
    0x221708e: mov    rax,QWORD PTR [r14]
    0x2217091: xor    esi,esi
    0x2217093: mov    rdi,r14
    0x2217096: call   QWORD PTR [rax+0xf8]
    0x221709c: mov    rdi,rbx
    0x221709f: mov    esi,eax
    0x22170a1: call   1f3b440 <GameCore::Definition::ScenarioSpecificCommand::SetDatabaseRowId(int)@plt>
    0x22170a6: mov    rax,QWORD PTR [r14]
    0x22170a9: mov    esi,0x1
    0x22170ae: mov    rdi,r14
    0x22170b1: call   QWORD PTR [rax+0xe8]
    0x22170b7: mov    rdi,rbx
    0x22170ba: mov    rsi,rax
    0x22170bd: call   1e297a0 <GameCore::Definition::ScenarioSpecificCommand::SetCommandName(char const*)@plt>
    0x22170c2: mov    rax,QWORD PTR [r14]
    0x22170c5: mov    esi,0x2
    0x22170ca: mov    rdi,r14
    0x22170cd: call   QWORD PTR [rax+0xd0]
    0x22170d3: cmp    eax,0x5
    0x22170d6: jne    22170df
    0x22170d8: xor    esi,esi
    0x22170da: mov    rdi,rbx
    0x22170dd: jmp    22170f6
    0x22170df: mov    rax,QWORD PTR [r14]
    0x22170e2: mov    esi,0x2
    0x22170e7: mov    rdi,r14
    0x22170ea: call   QWORD PTR [rax+0xe8]
    0x22170f0: mov    rdi,rbx
    0x22170f3: mov    rsi,rax
    0x22170f6: call   1fb8100 <GameCore::Definition::ScenarioSpecificCommand::SetTargetHeuristic(char const*)@plt>
    0x22170fb: mov    rax,QWORD PTR [r14]
    0x22170fe: mov    esi,0x3
    0x2217103: mov    rdi,r14
    0x2217106: call   QWORD PTR [rax+0xe8]
    0x221710c: mov    rdi,rbx
    0x221710f: mov    rsi,rax
    0x2217112: call   1ea9890 <GameCore::Definition::ScenarioSpecificCommand::SetTraitName(char const*)@plt>
    0x2217117: mov    rax,rbx
    0x221711a: add    rsp,0x8
    0x221711e: pop    rbx
    0x221711f: pop    r14
    0x2217121: ret
    0x2217122: mov    r14,rax
    0x2217125: mov    rdi,rbx
    0x2217128: call   1e79f60 <operator delete(void*)@plt>
    0x221712d: mov    rdi,r14
    0x2217130: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2217060";
}
// XP2 pending 0x2217140
const char * GameCore::Definition::ScenarioSpecificCommandCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2217140: lea    rax,[rip+0xc2a0d2]        # 2e41219 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb5f9>
    0x2217147: ret
    */
    throw "TODO: reconstruct 0x2217140";
}
// XP2 pending 0x2217150
const char * GameCore::Definition::ScenarioSpecificCommandCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2217150: lea    rax,[rip+0xc2a0ef]        # 2e41246 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb626>
    0x2217157: ret
    */
    throw "TODO: reconstruct 0x2217150";
}
#endif // XP2 scaffold
