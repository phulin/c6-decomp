
#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgendaCivicTag
// XP2 pending 0x22445e0
GameCore::Definition::RandomAgendaCivicTag::RandomAgendaCivicTag() {
    /* XP2 assembly
    0x22445e0: push   r15
    0x22445e2: push   r14
    0x22445e4: push   rbx
    0x22445e5: mov    rbx,rdi
    0x22445e8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22445ed: mov    rax,QWORD PTR [rip+0x18cfcec]        # 3b142e0 <vtable for GameCore::Definition::RandomAgendaCivicTag+0xed778>
    0x22445f4: add    rax,0x10
    0x22445f8: mov    QWORD PTR [rbx],rax
    0x22445fb: lea    r14,[rbx+0x18]
    0x22445ff: mov    rdi,r14
    0x2244602: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2244607: lea    rdi,[rbx+0x20]
    0x224460b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2244610: pop    rbx
    0x2244611: pop    r14
    0x2244613: pop    r15
    0x2244615: ret
    0x2244616: mov    r15,rax
    0x2244619: mov    rdi,r14
    0x224461c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2244621: jmp    2244626
    0x2244623: mov    r15,rax
    0x2244626: mov    rdi,rbx
    0x2244629: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x224462e: mov    rdi,r15
    0x2244631: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22445e0";
}
// XP2 pending 0x227f170
GameCore::Definition::RandomAgendaCivicTag::~RandomAgendaCivicTag() {
    /* XP2 assembly
    0x227f170: push   rbx
    0x227f171: mov    rbx,rdi
    0x227f174: mov    rax,QWORD PTR [rip+0x1895165]        # 3b142e0 <vtable for GameCore::Definition::RandomAgendaCivicTag+0xed778>
    0x227f17b: add    rax,0x10
    0x227f17f: mov    QWORD PTR [rbx],rax
    0x227f182: lea    rdi,[rbx+0x20]
    0x227f186: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f18b: lea    rdi,[rbx+0x18]
    0x227f18f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f194: mov    rdi,rbx
    0x227f197: pop    rbx
    0x227f198: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227f170";
}
// XP2 pending 0x227f1a0
GameCore::Definition::RandomAgendaCivicTag::~RandomAgendaCivicTag() {
    /* XP2 assembly
    0x227f1a0: push   rbx
    0x227f1a1: mov    rbx,rdi
    0x227f1a4: call   1ef6da0 <GameCore::Definition::RandomAgendaCivicTag::~RandomAgendaCivicTag()@plt>
    0x227f1a9: mov    rdi,rbx
    0x227f1ac: pop    rbx
    0x227f1ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227f1a0";
}
// XP2 pending 0x2244640
void GameCore::Definition::RandomAgendaCivicTag::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2244640: mov    DWORD PTR [rdi+0x10],esi
    0x2244643: ret
    */
    throw "TODO: reconstruct 0x2244640";
}
// XP2 pending 0x22f71b0
void GameCore::Definition::RandomAgendaCivicTag::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22f71b0: mov    DWORD PTR [rdi+0x14],esi
    0x22f71b3: ret
    */
    throw "TODO: reconstruct 0x22f71b0";
}
// XP2 pending 0x2207eb0
void GameCore::Definition::RandomAgendaCivicTag::SetAgendaTag(const char * agendaTag) {
    /* XP2 assembly
    0x2207eb0: add    rdi,0x18
    0x2207eb4: test   rsi,rsi
    0x2207eb7: je     2207ebe
    0x2207eb9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2207ebe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2207eb0";
}
// XP2 pending 0x2207ed0
void GameCore::Definition::RandomAgendaCivicTag::SetCivicType(const char * civicType) {
    /* XP2 assembly
    0x2207ed0: add    rdi,0x20
    0x2207ed4: test   rsi,rsi
    0x2207ed7: je     2207ede
    0x2207ed9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2207ede: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2207ed0";
}
// XP2 pending 0x231d920
void GameCore::Definition::RandomAgendaCivicTag::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d920: ret
    */
    throw "TODO: reconstruct 0x231d920";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgendaCivicTagCollectionBuilder
// XP2 pending 0x2207ef0
GameCore::Definition::RandomAgendaCivicTag * GameCore::Definition::RandomAgendaCivicTagCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2207ef0: push   r14
    0x2207ef2: push   rbx
    0x2207ef3: push   rax
    0x2207ef4: mov    r14,rdi
    0x2207ef7: mov    edi,0x28
    0x2207efc: call   1e72570 <operator new(unsigned long)@plt>
    0x2207f01: mov    rbx,rax
    0x2207f04: xorps  xmm0,xmm0
    0x2207f07: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2207f0b: movaps XMMWORD PTR [rbx],xmm0
    0x2207f0e: mov    QWORD PTR [rbx+0x20],0x0
    0x2207f16: mov    rdi,rbx
    0x2207f19: call   1f09750 <GameCore::Definition::RandomAgendaCivicTag::RandomAgendaCivicTag()@plt>
    0x2207f1e: mov    rax,QWORD PTR [r14]
    0x2207f21: xor    esi,esi
    0x2207f23: mov    rdi,r14
    0x2207f26: call   QWORD PTR [rax+0xf8]
    0x2207f2c: mov    rdi,rbx
    0x2207f2f: mov    esi,eax
    0x2207f31: call   1e4c130 <GameCore::Definition::RandomAgendaCivicTag::SetDatabaseRowId(int)@plt>
    0x2207f36: mov    rax,QWORD PTR [r14]
    0x2207f39: mov    esi,0x1
    0x2207f3e: mov    rdi,r14
    0x2207f41: call   QWORD PTR [rax+0xe8]
    0x2207f47: mov    rdi,rbx
    0x2207f4a: mov    rsi,rax
    0x2207f4d: call   1ea4d10 <GameCore::Definition::RandomAgendaCivicTag::SetAgendaTag(char const*)@plt>
    0x2207f52: mov    rax,QWORD PTR [r14]
    0x2207f55: mov    esi,0x2
    0x2207f5a: mov    rdi,r14
    0x2207f5d: call   QWORD PTR [rax+0xe8]
    0x2207f63: mov    rdi,rbx
    0x2207f66: mov    rsi,rax
    0x2207f69: call   1f87560 <GameCore::Definition::RandomAgendaCivicTag::SetCivicType(char const*)@plt>
    0x2207f6e: mov    rax,rbx
    0x2207f71: add    rsp,0x8
    0x2207f75: pop    rbx
    0x2207f76: pop    r14
    0x2207f78: ret
    0x2207f79: mov    r14,rax
    0x2207f7c: mov    rdi,rbx
    0x2207f7f: call   1e79f60 <operator delete(void*)@plt>
    0x2207f84: mov    rdi,r14
    0x2207f87: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2207ef0";
}
// XP2 pending 0x2207f90
const char * GameCore::Definition::RandomAgendaCivicTagCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2207f90: lea    rax,[rip+0xc37a7e]        # 2e3fa15 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9df5>
    0x2207f97: ret
    */
    throw "TODO: reconstruct 0x2207f90";
}
// XP2 pending 0x2207fa0
const char * GameCore::Definition::RandomAgendaCivicTagCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2207fa0: lea    rax,[rip+0xc37a99]        # 2e3fa40 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9e20>
    0x2207fa7: ret
    */
    throw "TODO: reconstruct 0x2207fa0";
}
#endif // XP2 scaffold
