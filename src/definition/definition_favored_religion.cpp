
#if 0 // XP2 scaffold
// GameCore::Definition::FavoredReligion
// XP2 pending 0x2233670
GameCore::Definition::FavoredReligion::FavoredReligion() {
    /* XP2 assembly
    0x2233670: push   r15
    0x2233672: push   r14
    0x2233674: push   r12
    0x2233676: push   rbx
    0x2233677: push   rax
    0x2233678: mov    rbx,rdi
    0x223367b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2233680: mov    rax,QWORD PTR [rip+0x18df239]        # 3b128c0 <vtable for GameCore::Definition::FavoredReligion+0xedad8>
    0x2233687: add    rax,0x10
    0x223368b: mov    QWORD PTR [rbx],rax
    0x223368e: lea    r14,[rbx+0x18]
    0x2233692: mov    rdi,r14
    0x2233695: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223369a: lea    r12,[rbx+0x20]
    0x223369e: mov    rdi,r12
    0x22336a1: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22336a6: lea    rdi,[rbx+0x30]
    0x22336aa: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22336af: add    rsp,0x8
    0x22336b3: pop    rbx
    0x22336b4: pop    r12
    0x22336b6: pop    r14
    0x22336b8: pop    r15
    0x22336ba: ret
    0x22336bb: mov    r15,rax
    0x22336be: mov    rdi,r12
    0x22336c1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22336c6: jmp    22336cb
    0x22336c8: mov    r15,rax
    0x22336cb: mov    rdi,r14
    0x22336ce: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22336d3: jmp    22336d8
    0x22336d5: mov    r15,rax
    0x22336d8: mov    rdi,rbx
    0x22336db: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22336e0: mov    rdi,r15
    0x22336e3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2233670";
}
// XP2 pending 0x227bc40
GameCore::Definition::FavoredReligion::~FavoredReligion() {
    /* XP2 assembly
    0x227bc40: push   rbx
    0x227bc41: mov    rbx,rdi
    0x227bc44: mov    rax,QWORD PTR [rip+0x1896c75]        # 3b128c0 <vtable for GameCore::Definition::FavoredReligion+0xedad8>
    0x227bc4b: add    rax,0x10
    0x227bc4f: mov    QWORD PTR [rbx],rax
    0x227bc52: lea    rdi,[rbx+0x30]
    0x227bc56: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227bc5b: lea    rdi,[rbx+0x20]
    0x227bc5f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227bc64: lea    rdi,[rbx+0x18]
    0x227bc68: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227bc6d: mov    rdi,rbx
    0x227bc70: pop    rbx
    0x227bc71: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227bc40";
}
// XP2 pending 0x227bc80
GameCore::Definition::FavoredReligion::~FavoredReligion() {
    /* XP2 assembly
    0x227bc80: push   rbx
    0x227bc81: mov    rbx,rdi
    0x227bc84: call   1e30ad0 <GameCore::Definition::FavoredReligion::~FavoredReligion()@plt>
    0x227bc89: mov    rdi,rbx
    0x227bc8c: pop    rbx
    0x227bc8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227bc80";
}
// XP2 pending 0x22336f0
void GameCore::Definition::FavoredReligion::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22336f0: mov    DWORD PTR [rdi+0x10],esi
    0x22336f3: ret
    */
    throw "TODO: reconstruct 0x22336f0";
}
// XP2 pending 0x22ca8e0
void GameCore::Definition::FavoredReligion::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22ca8e0: mov    DWORD PTR [rdi+0x14],esi
    0x22ca8e3: ret
    */
    throw "TODO: reconstruct 0x22ca8e0";
}
// XP2 pending 0x21f8740
void GameCore::Definition::FavoredReligion::SetCivilizationType(const char * civilizationType) {
    /* XP2 assembly
    0x21f8740: push   r14
    0x21f8742: push   rbx
    0x21f8743: push   rax
    0x21f8744: mov    rbx,rdi
    0x21f8747: test   rsi,rsi
    0x21f874a: je     21f8776
    0x21f874c: mov    r14,rsp
    0x21f874f: mov    rdi,r14
    0x21f8752: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f8757: add    rbx,0x20
    0x21f875b: mov    rdi,rbx
    0x21f875e: mov    rsi,r14
    0x21f8761: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f8766: mov    rdi,rsp
    0x21f8769: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f876e: add    rsp,0x8
    0x21f8772: pop    rbx
    0x21f8773: pop    r14
    0x21f8775: ret
    0x21f8776: add    rbx,0x20
    0x21f877a: mov    rdi,rbx
    0x21f877d: add    rsp,0x8
    0x21f8781: pop    rbx
    0x21f8782: pop    r14
    0x21f8784: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f8789: mov    rbx,rax
    0x21f878c: mov    rdi,rsp
    0x21f878f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f8794: mov    rdi,rbx
    0x21f8797: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f8740";
}
// XP2 pending 0x21f87a0
void GameCore::Definition::FavoredReligion::SetLeaderType(const char * leaderType) {
    /* XP2 assembly
    0x21f87a0: push   r14
    0x21f87a2: push   rbx
    0x21f87a3: push   rax
    0x21f87a4: mov    rbx,rdi
    0x21f87a7: test   rsi,rsi
    0x21f87aa: je     21f87d6
    0x21f87ac: mov    r14,rsp
    0x21f87af: mov    rdi,r14
    0x21f87b2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f87b7: add    rbx,0x30
    0x21f87bb: mov    rdi,rbx
    0x21f87be: mov    rsi,r14
    0x21f87c1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f87c6: mov    rdi,rsp
    0x21f87c9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f87ce: add    rsp,0x8
    0x21f87d2: pop    rbx
    0x21f87d3: pop    r14
    0x21f87d5: ret
    0x21f87d6: add    rbx,0x30
    0x21f87da: mov    rdi,rbx
    0x21f87dd: add    rsp,0x8
    0x21f87e1: pop    rbx
    0x21f87e2: pop    r14
    0x21f87e4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f87e9: mov    rbx,rax
    0x21f87ec: mov    rdi,rsp
    0x21f87ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f87f4: mov    rdi,rbx
    0x21f87f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f87a0";
}
// XP2 pending 0x21f8800
void GameCore::Definition::FavoredReligion::SetReligionType(const char * religionType) {
    /* XP2 assembly
    0x21f8800: add    rdi,0x18
    0x21f8804: test   rsi,rsi
    0x21f8807: je     21f880e
    0x21f8809: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f880e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f8800";
}
// XP2 pending 0x231bef0
void GameCore::Definition::FavoredReligion::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231bef0: ret
    */
    throw "TODO: reconstruct 0x231bef0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::FavoredReligionCollectionBuilder
// XP2 pending 0x21f8820
GameCore::Definition::FavoredReligion * GameCore::Definition::FavoredReligionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f8820: push   r14
    0x21f8822: push   rbx
    0x21f8823: push   rax
    0x21f8824: mov    rbx,rdi
    0x21f8827: mov    edi,0x40
    0x21f882c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f8831: mov    r14,rax
    0x21f8834: xorps  xmm0,xmm0
    0x21f8837: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21f883c: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f8841: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f8846: movaps XMMWORD PTR [r14],xmm0
    0x21f884a: mov    rdi,r14
    0x21f884d: call   1efafc0 <GameCore::Definition::FavoredReligion::FavoredReligion()@plt>
    0x21f8852: mov    rax,QWORD PTR [rbx]
    0x21f8855: xor    esi,esi
    0x21f8857: mov    rdi,rbx
    0x21f885a: call   QWORD PTR [rax+0xf8]
    0x21f8860: mov    rdi,r14
    0x21f8863: mov    esi,eax
    0x21f8865: call   1ed6540 <GameCore::Definition::FavoredReligion::SetDatabaseRowId(int)@plt>
    0x21f886a: mov    rax,QWORD PTR [rbx]
    0x21f886d: mov    esi,0x1
    0x21f8872: mov    rdi,rbx
    0x21f8875: call   QWORD PTR [rax+0xd0]
    0x21f887b: cmp    eax,0x5
    0x21f887e: jne    21f8887
    0x21f8880: xor    esi,esi
    0x21f8882: mov    rdi,r14
    0x21f8885: jmp    21f889e
    0x21f8887: mov    rax,QWORD PTR [rbx]
    0x21f888a: mov    esi,0x1
    0x21f888f: mov    rdi,rbx
    0x21f8892: call   QWORD PTR [rax+0xe8]
    0x21f8898: mov    rdi,r14
    0x21f889b: mov    rsi,rax
    0x21f889e: call   1fabfa0 <GameCore::Definition::FavoredReligion::SetCivilizationType(char const*)@plt>
    0x21f88a3: mov    rax,QWORD PTR [rbx]
    0x21f88a6: mov    esi,0x2
    0x21f88ab: mov    rdi,rbx
    0x21f88ae: call   QWORD PTR [rax+0xd0]
    0x21f88b4: cmp    eax,0x5
    0x21f88b7: jne    21f88c0
    0x21f88b9: xor    esi,esi
    0x21f88bb: mov    rdi,r14
    0x21f88be: jmp    21f88d7
    0x21f88c0: mov    rax,QWORD PTR [rbx]
    0x21f88c3: mov    esi,0x2
    0x21f88c8: mov    rdi,rbx
    0x21f88cb: call   QWORD PTR [rax+0xe8]
    0x21f88d1: mov    rdi,r14
    0x21f88d4: mov    rsi,rax
    0x21f88d7: call   1f75830 <GameCore::Definition::FavoredReligion::SetLeaderType(char const*)@plt>
    0x21f88dc: mov    rax,QWORD PTR [rbx]
    0x21f88df: mov    esi,0x3
    0x21f88e4: mov    rdi,rbx
    0x21f88e7: call   QWORD PTR [rax+0xe8]
    0x21f88ed: mov    rdi,r14
    0x21f88f0: mov    rsi,rax
    0x21f88f3: call   1f1ffb0 <GameCore::Definition::FavoredReligion::SetReligionType(char const*)@plt>
    0x21f88f8: mov    rax,r14
    0x21f88fb: add    rsp,0x8
    0x21f88ff: pop    rbx
    0x21f8900: pop    r14
    0x21f8902: ret
    0x21f8903: mov    rbx,rax
    0x21f8906: mov    rdi,r14
    0x21f8909: call   1e79f60 <operator delete(void*)@plt>
    0x21f890e: mov    rdi,rbx
    0x21f8911: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f8820";
}
// XP2 pending 0x21f8920
const char * GameCore::Definition::FavoredReligionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f8920: lea    rax,[rip+0xc4220c]        # 2e3ab33 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4f13>
    0x21f8927: ret
    */
    throw "TODO: reconstruct 0x21f8920";
}
// XP2 pending 0x21f8930
const char * GameCore::Definition::FavoredReligionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f8930: lea    rax,[rip+0xc42222]        # 2e3ab59 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4f39>
    0x21f8937: ret
    */
    throw "TODO: reconstruct 0x21f8930";
}
#endif // XP2 scaffold
