
#if 0 // XP2 scaffold
// GameCore::Definition::Policy_GovernmentExclusive_XP2
// XP2 pending 0x2241c20
GameCore::Definition::Policy_GovernmentExclusive_XP2::Policy_GovernmentExclusive_XP2() {
    /* XP2 assembly
    0x2241c20: push   r15
    0x2241c22: push   r14
    0x2241c24: push   rbx
    0x2241c25: mov    rbx,rdi
    0x2241c28: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2241c2d: mov    rax,QWORD PTR [rip+0x18c99dc]        # 3b0b610 <vtable for GameCore::Definition::Policy_GovernmentExclusive_XP2+0xe4ee8>
    0x2241c34: add    rax,0x10
    0x2241c38: mov    QWORD PTR [rbx],rax
    0x2241c3b: lea    r14,[rbx+0x18]
    0x2241c3f: mov    rdi,r14
    0x2241c42: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2241c47: lea    rdi,[rbx+0x28]
    0x2241c4b: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2241c50: pop    rbx
    0x2241c51: pop    r14
    0x2241c53: pop    r15
    0x2241c55: ret
    0x2241c56: mov    r15,rax
    0x2241c59: mov    rdi,r14
    0x2241c5c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2241c61: jmp    2241c66
    0x2241c63: mov    r15,rax
    0x2241c66: mov    rdi,rbx
    0x2241c69: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2241c6e: mov    rdi,r15
    0x2241c71: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2241c20";
}
// XP2 pending 0x227e990
GameCore::Definition::Policy_GovernmentExclusive_XP2::~Policy_GovernmentExclusive_XP2() {
    /* XP2 assembly
    0x227e990: push   rbx
    0x227e991: mov    rbx,rdi
    0x227e994: mov    rax,QWORD PTR [rip+0x188cc75]        # 3b0b610 <vtable for GameCore::Definition::Policy_GovernmentExclusive_XP2+0xe4ee8>
    0x227e99b: add    rax,0x10
    0x227e99f: mov    QWORD PTR [rbx],rax
    0x227e9a2: lea    rdi,[rbx+0x28]
    0x227e9a6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e9ab: lea    rdi,[rbx+0x18]
    0x227e9af: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e9b4: mov    rdi,rbx
    0x227e9b7: pop    rbx
    0x227e9b8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227e990";
}
// XP2 pending 0x227e9c0
GameCore::Definition::Policy_GovernmentExclusive_XP2::~Policy_GovernmentExclusive_XP2() {
    /* XP2 assembly
    0x227e9c0: push   rbx
    0x227e9c1: mov    rbx,rdi
    0x227e9c4: call   1f40ea0 <GameCore::Definition::Policy_GovernmentExclusive_XP2::~Policy_GovernmentExclusive_XP2()@plt>
    0x227e9c9: mov    rdi,rbx
    0x227e9cc: pop    rbx
    0x227e9cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227e9c0";
}
// XP2 pending 0x2241c80
void GameCore::Definition::Policy_GovernmentExclusive_XP2::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2241c80: mov    DWORD PTR [rdi+0x10],esi
    0x2241c83: ret
    */
    throw "TODO: reconstruct 0x2241c80";
}
// XP2 pending 0x22f0010
void GameCore::Definition::Policy_GovernmentExclusive_XP2::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22f0010: mov    DWORD PTR [rdi+0x14],esi
    0x22f0013: ret
    */
    throw "TODO: reconstruct 0x22f0010";
}
// XP2 pending 0x2205830
void GameCore::Definition::Policy_GovernmentExclusive_XP2::SetGovernmentType(const char * governmentType) {
    /* XP2 assembly
    0x2205830: push   r14
    0x2205832: push   rbx
    0x2205833: push   rax
    0x2205834: mov    rbx,rdi
    0x2205837: test   rsi,rsi
    0x220583a: je     2205866
    0x220583c: mov    r14,rsp
    0x220583f: mov    rdi,r14
    0x2205842: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2205847: add    rbx,0x18
    0x220584b: mov    rdi,rbx
    0x220584e: mov    rsi,r14
    0x2205851: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2205856: mov    rdi,rsp
    0x2205859: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220585e: add    rsp,0x8
    0x2205862: pop    rbx
    0x2205863: pop    r14
    0x2205865: ret
    0x2205866: add    rbx,0x18
    0x220586a: mov    rdi,rbx
    0x220586d: add    rsp,0x8
    0x2205871: pop    rbx
    0x2205872: pop    r14
    0x2205874: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2205879: mov    rbx,rax
    0x220587c: mov    rdi,rsp
    0x220587f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2205884: mov    rdi,rbx
    0x2205887: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2205830";
}
// XP2 pending 0x2205890
void GameCore::Definition::Policy_GovernmentExclusive_XP2::SetPolicyType(const char * policyType) {
    /* XP2 assembly
    0x2205890: push   r14
    0x2205892: push   rbx
    0x2205893: push   rax
    0x2205894: mov    rbx,rdi
    0x2205897: test   rsi,rsi
    0x220589a: je     22058c6
    0x220589c: mov    r14,rsp
    0x220589f: mov    rdi,r14
    0x22058a2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x22058a7: add    rbx,0x28
    0x22058ab: mov    rdi,rbx
    0x22058ae: mov    rsi,r14
    0x22058b1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x22058b6: mov    rdi,rsp
    0x22058b9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22058be: add    rsp,0x8
    0x22058c2: pop    rbx
    0x22058c3: pop    r14
    0x22058c5: ret
    0x22058c6: add    rbx,0x28
    0x22058ca: mov    rdi,rbx
    0x22058cd: add    rsp,0x8
    0x22058d1: pop    rbx
    0x22058d2: pop    r14
    0x22058d4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x22058d9: mov    rbx,rax
    0x22058dc: mov    rdi,rsp
    0x22058df: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22058e4: mov    rdi,rbx
    0x22058e7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2205890";
}
// XP2 pending 0x231d4b0
void GameCore::Definition::Policy_GovernmentExclusive_XP2::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d4b0: ret
    */
    throw "TODO: reconstruct 0x231d4b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Policy_GovernmentExclusive_XP2CollectionBuilder
// XP2 pending 0x22058f0
GameCore::Definition::Policy_GovernmentExclusive_XP2 * GameCore::Definition::Policy_GovernmentExclusive_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22058f0: push   r14
    0x22058f2: push   rbx
    0x22058f3: push   rax
    0x22058f4: mov    rbx,rdi
    0x22058f7: mov    edi,0x38
    0x22058fc: call   1e72570 <operator new(unsigned long)@plt>
    0x2205901: mov    r14,rax
    0x2205904: xorps  xmm0,xmm0
    0x2205907: movaps XMMWORD PTR [r14+0x20],xmm0
    0x220590c: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2205911: movaps XMMWORD PTR [r14],xmm0
    0x2205915: mov    QWORD PTR [r14+0x30],0x0
    0x220591d: mov    rdi,r14
    0x2205920: call   1e4ce50 <GameCore::Definition::Policy_GovernmentExclusive_XP2::Policy_GovernmentExclusive_XP2()@plt>
    0x2205925: mov    rax,QWORD PTR [rbx]
    0x2205928: xor    esi,esi
    0x220592a: mov    rdi,rbx
    0x220592d: call   QWORD PTR [rax+0xf8]
    0x2205933: mov    rdi,r14
    0x2205936: mov    esi,eax
    0x2205938: call   1f90e50 <GameCore::Definition::Policy_GovernmentExclusive_XP2::SetDatabaseRowId(int)@plt>
    0x220593d: mov    rax,QWORD PTR [rbx]
    0x2205940: mov    esi,0x1
    0x2205945: mov    rdi,rbx
    0x2205948: call   QWORD PTR [rax+0xd0]
    0x220594e: cmp    eax,0x5
    0x2205951: jne    220595a
    0x2205953: xor    esi,esi
    0x2205955: mov    rdi,r14
    0x2205958: jmp    2205971
    0x220595a: mov    rax,QWORD PTR [rbx]
    0x220595d: mov    esi,0x1
    0x2205962: mov    rdi,rbx
    0x2205965: call   QWORD PTR [rax+0xe8]
    0x220596b: mov    rdi,r14
    0x220596e: mov    rsi,rax
    0x2205971: call   1f42950 <GameCore::Definition::Policy_GovernmentExclusive_XP2::SetGovernmentType(char const*)@plt>
    0x2205976: mov    rax,QWORD PTR [rbx]
    0x2205979: mov    esi,0x2
    0x220597e: mov    rdi,rbx
    0x2205981: call   QWORD PTR [rax+0xd0]
    0x2205987: cmp    eax,0x5
    0x220598a: jne    2205993
    0x220598c: xor    esi,esi
    0x220598e: mov    rdi,r14
    0x2205991: jmp    22059aa
    0x2205993: mov    rax,QWORD PTR [rbx]
    0x2205996: mov    esi,0x2
    0x220599b: mov    rdi,rbx
    0x220599e: call   QWORD PTR [rax+0xe8]
    0x22059a4: mov    rdi,r14
    0x22059a7: mov    rsi,rax
    0x22059aa: call   1f9bd40 <GameCore::Definition::Policy_GovernmentExclusive_XP2::SetPolicyType(char const*)@plt>
    0x22059af: mov    rax,r14
    0x22059b2: add    rsp,0x8
    0x22059b6: pop    rbx
    0x22059b7: pop    r14
    0x22059b9: ret
    0x22059ba: mov    rbx,rax
    0x22059bd: mov    rdi,r14
    0x22059c0: call   1e79f60 <operator delete(void*)@plt>
    0x22059c5: mov    rdi,rbx
    0x22059c8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22058f0";
}
// XP2 pending 0x22059d0
const char * GameCore::Definition::Policy_GovernmentExclusive_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22059d0: lea    rax,[rip+0xc39575]        # 2e3ef4c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x932c>
    0x22059d7: ret
    */
    throw "TODO: reconstruct 0x22059d0";
}
// XP2 pending 0x22059e0
const char * GameCore::Definition::Policy_GovernmentExclusive_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22059e0: lea    rax,[rip+0xc3959a]        # 2e3ef81 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9361>
    0x22059e7: ret
    */
    throw "TODO: reconstruct 0x22059e0";
}
#endif // XP2 scaffold
