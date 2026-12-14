
#if 0 // XP2 scaffold
// GameCore::Definition::GovernorModifiers
// XP2 pending 0x2236c60
GameCore::Definition::GovernorModifiers::GovernorModifiers() {
    /* XP2 assembly
    0x2236c60: push   r15
    0x2236c62: push   r14
    0x2236c64: push   rbx
    0x2236c65: mov    rbx,rdi
    0x2236c68: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2236c6d: mov    rax,QWORD PTR [rip+0x18e0974]        # 3b175e8 <vtable for GameCore::Definition::GovernorModifiers+0xf21c0>
    0x2236c74: add    rax,0x10
    0x2236c78: mov    QWORD PTR [rbx],rax
    0x2236c7b: lea    r14,[rbx+0x18]
    0x2236c7f: mov    rdi,r14
    0x2236c82: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2236c87: lea    rdi,[rbx+0x20]
    0x2236c8b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2236c90: pop    rbx
    0x2236c91: pop    r14
    0x2236c93: pop    r15
    0x2236c95: ret
    0x2236c96: mov    r15,rax
    0x2236c99: mov    rdi,r14
    0x2236c9c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2236ca1: jmp    2236ca6
    0x2236ca3: mov    r15,rax
    0x2236ca6: mov    rdi,rbx
    0x2236ca9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2236cae: mov    rdi,r15
    0x2236cb1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2236c60";
}
// XP2 pending 0x227c8a0
GameCore::Definition::GovernorModifiers::~GovernorModifiers() {
    /* XP2 assembly
    0x227c8a0: push   rbx
    0x227c8a1: mov    rbx,rdi
    0x227c8a4: mov    rax,QWORD PTR [rip+0x189ad3d]        # 3b175e8 <vtable for GameCore::Definition::GovernorModifiers+0xf21c0>
    0x227c8ab: add    rax,0x10
    0x227c8af: mov    QWORD PTR [rbx],rax
    0x227c8b2: lea    rdi,[rbx+0x20]
    0x227c8b6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c8bb: lea    rdi,[rbx+0x18]
    0x227c8bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c8c4: mov    rdi,rbx
    0x227c8c7: pop    rbx
    0x227c8c8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227c8a0";
}
// XP2 pending 0x227c8d0
GameCore::Definition::GovernorModifiers::~GovernorModifiers() {
    /* XP2 assembly
    0x227c8d0: push   rbx
    0x227c8d1: mov    rbx,rdi
    0x227c8d4: call   1f68fa0 <GameCore::Definition::GovernorModifiers::~GovernorModifiers()@plt>
    0x227c8d9: mov    rdi,rbx
    0x227c8dc: pop    rbx
    0x227c8dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227c8d0";
}
// XP2 pending 0x2236cc0
void GameCore::Definition::GovernorModifiers::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2236cc0: mov    DWORD PTR [rdi+0x10],esi
    0x2236cc3: ret
    */
    throw "TODO: reconstruct 0x2236cc0";
}
// XP2 pending 0x22d58b0
void GameCore::Definition::GovernorModifiers::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22d58b0: mov    DWORD PTR [rdi+0x14],esi
    0x22d58b3: ret
    */
    throw "TODO: reconstruct 0x22d58b0";
}
// XP2 pending 0x21fb840
void GameCore::Definition::GovernorModifiers::SetGovernorType(const char * governorType) {
    /* XP2 assembly
    0x21fb840: add    rdi,0x18
    0x21fb844: test   rsi,rsi
    0x21fb847: je     21fb84e
    0x21fb849: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fb84e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fb840";
}
// XP2 pending 0x21fb860
void GameCore::Definition::GovernorModifiers::SetModifierId(const char * modifierId) {
    /* XP2 assembly
    0x21fb860: add    rdi,0x20
    0x21fb864: test   rsi,rsi
    0x21fb867: je     21fb86e
    0x21fb869: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fb86e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fb860";
}
// XP2 pending 0x231c5c0
void GameCore::Definition::GovernorModifiers::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231c5c0: ret
    */
    throw "TODO: reconstruct 0x231c5c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorModifiersCollectionBuilder
// XP2 pending 0x21fb880
GameCore::Definition::GovernorModifiers * GameCore::Definition::GovernorModifiersCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fb880: push   r14
    0x21fb882: push   rbx
    0x21fb883: push   rax
    0x21fb884: mov    r14,rdi
    0x21fb887: mov    edi,0x28
    0x21fb88c: call   1e72570 <operator new(unsigned long)@plt>
    0x21fb891: mov    rbx,rax
    0x21fb894: xorps  xmm0,xmm0
    0x21fb897: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fb89b: movaps XMMWORD PTR [rbx],xmm0
    0x21fb89e: mov    QWORD PTR [rbx+0x20],0x0
    0x21fb8a6: mov    rdi,rbx
    0x21fb8a9: call   1f1c5c0 <GameCore::Definition::GovernorModifiers::GovernorModifiers()@plt>
    0x21fb8ae: mov    rax,QWORD PTR [r14]
    0x21fb8b1: xor    esi,esi
    0x21fb8b3: mov    rdi,r14
    0x21fb8b6: call   QWORD PTR [rax+0xf8]
    0x21fb8bc: mov    rdi,rbx
    0x21fb8bf: mov    esi,eax
    0x21fb8c1: call   1e04620 <GameCore::Definition::GovernorModifiers::SetDatabaseRowId(int)@plt>
    0x21fb8c6: mov    rax,QWORD PTR [r14]
    0x21fb8c9: mov    esi,0x1
    0x21fb8ce: mov    rdi,r14
    0x21fb8d1: call   QWORD PTR [rax+0xe8]
    0x21fb8d7: mov    rdi,rbx
    0x21fb8da: mov    rsi,rax
    0x21fb8dd: call   1f4a610 <GameCore::Definition::GovernorModifiers::SetGovernorType(char const*)@plt>
    0x21fb8e2: mov    rax,QWORD PTR [r14]
    0x21fb8e5: mov    esi,0x2
    0x21fb8ea: mov    rdi,r14
    0x21fb8ed: call   QWORD PTR [rax+0xe8]
    0x21fb8f3: mov    rdi,rbx
    0x21fb8f6: mov    rsi,rax
    0x21fb8f9: call   1f8bc50 <GameCore::Definition::GovernorModifiers::SetModifierId(char const*)@plt>
    0x21fb8fe: mov    rax,rbx
    0x21fb901: add    rsp,0x8
    0x21fb905: pop    rbx
    0x21fb906: pop    r14
    0x21fb908: ret
    0x21fb909: mov    r14,rax
    0x21fb90c: mov    rdi,rbx
    0x21fb90f: call   1e79f60 <operator delete(void*)@plt>
    0x21fb914: mov    rdi,r14
    0x21fb917: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fb880";
}
// XP2 pending 0x21fb920
const char * GameCore::Definition::GovernorModifiersCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fb920: lea    rax,[rip+0xc40245]        # 2e3bb6c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5f4c>
    0x21fb927: ret
    */
    throw "TODO: reconstruct 0x21fb920";
}
// XP2 pending 0x21fb930
const char * GameCore::Definition::GovernorModifiersCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fb930: lea    rax,[rip+0xc4025c]        # 2e3bb93 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5f73>
    0x21fb937: ret
    */
    throw "TODO: reconstruct 0x21fb930";
}
#endif // XP2 scaffold
