
#if 0 // XP2 scaffold
// GameCore::Definition::Difficulty
// XP2 pending 0x222b7e0
GameCore::Definition::Difficulty::Difficulty() {
    /* XP2 assembly
    0x222b7e0: push   r15
    0x222b7e2: push   r14
    0x222b7e4: push   rbx
    0x222b7e5: mov    rbx,rdi
    0x222b7e8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222b7ed: mov    rax,QWORD PTR [rip+0x18f34dc]        # 3b1ecd0 <vtable for GameCore::Definition::Difficulty+0xfa828>
    0x222b7f4: add    rax,0x10
    0x222b7f8: mov    QWORD PTR [rbx],rax
    0x222b7fb: lea    r14,[rbx+0x20]
    0x222b7ff: mov    rdi,r14
    0x222b802: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222b807: lea    rdi,[rbx+0x28]
    0x222b80b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222b810: pop    rbx
    0x222b811: pop    r14
    0x222b813: pop    r15
    0x222b815: ret
    0x222b816: mov    r15,rax
    0x222b819: mov    rdi,r14
    0x222b81c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222b821: jmp    222b826
    0x222b823: mov    r15,rax
    0x222b826: mov    rdi,rbx
    0x222b829: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222b82e: mov    rdi,r15
    0x222b831: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222b7e0";
}
// XP2 pending 0x227a5e0
GameCore::Definition::Difficulty::~Difficulty() {
    /* XP2 assembly
    0x227a5e0: push   rbx
    0x227a5e1: mov    rbx,rdi
    0x227a5e4: mov    rax,QWORD PTR [rip+0x18a46e5]        # 3b1ecd0 <vtable for GameCore::Definition::Difficulty+0xfa828>
    0x227a5eb: add    rax,0x10
    0x227a5ef: mov    QWORD PTR [rbx],rax
    0x227a5f2: lea    rdi,[rbx+0x28]
    0x227a5f6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a5fb: lea    rdi,[rbx+0x20]
    0x227a5ff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a604: mov    rdi,rbx
    0x227a607: pop    rbx
    0x227a608: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227a5e0";
}
// XP2 pending 0x227a610
GameCore::Definition::Difficulty::~Difficulty() {
    /* XP2 assembly
    0x227a610: push   rbx
    0x227a611: mov    rbx,rdi
    0x227a614: call   1ec93b0 <GameCore::Definition::Difficulty::~Difficulty()@plt>
    0x227a619: mov    rdi,rbx
    0x227a61c: pop    rbx
    0x227a61d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227a610";
}
// XP2 pending 0x2282f50
int32 GameCore::Definition::Difficulty::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2282f50: mov    eax,DWORD PTR [rdi+0x10]
    0x2282f53: ret
    */
    throw "TODO: reconstruct 0x2282f50";
}
// XP2 pending 0x222b840
void GameCore::Definition::Difficulty::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x222b840: mov    DWORD PTR [rdi+0x10],esi
    0x222b843: ret
    */
    throw "TODO: reconstruct 0x222b840";
}
// XP2 pending 0x22bd380
void GameCore::Definition::Difficulty::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22bd380: mov    DWORD PTR [rdi+0x14],esi
    0x22bd383: ret
    */
    throw "TODO: reconstruct 0x22bd380";
}
// XP2 pending 0x26db250
const char * GameCore::Definition::Difficulty::GetDifficultyType() const {
    /* XP2 assembly
    0x26db250: add    rdi,0x20
    0x26db254: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26db250";
}
// XP2 pending 0x21f2280
void GameCore::Definition::Difficulty::SetDifficultyType(const char * difficultyType) {
    /* XP2 assembly
    0x21f2280: push   r14
    0x21f2282: push   rbx
    0x21f2283: push   rax
    0x21f2284: mov    rbx,rsi
    0x21f2287: mov    r14,rdi
    0x21f228a: lea    rdi,[r14+0x20]
    0x21f228e: test   rbx,rbx
    0x21f2291: je     21f22a5
    0x21f2293: mov    rsi,rbx
    0x21f2296: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f229b: mov    rdi,rbx
    0x21f229e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f22a3: jmp    21f22ac
    0x21f22a5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f22aa: xor    eax,eax
    0x21f22ac: mov    DWORD PTR [r14+0x18],eax
    0x21f22b0: add    rsp,0x8
    0x21f22b4: pop    rbx
    0x21f22b5: pop    r14
    0x21f22b7: ret
    */
    throw "TODO: reconstruct 0x21f2280";
}
// XP2 pending 0x295c0a0
const char * GameCore::Definition::Difficulty::GetName() const {
    /* XP2 assembly
    0x295c0a0: add    rdi,0x28
    0x295c0a4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x295c0a0";
}
// XP2 pending 0x21f22c0
void GameCore::Definition::Difficulty::SetName(const char * name) {
    /* XP2 assembly
    0x21f22c0: add    rdi,0x28
    0x21f22c4: test   rsi,rsi
    0x21f22c7: je     21f22ce
    0x21f22c9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f22ce: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f22c0";
}
// XP2 pending 0x231b780
void GameCore::Definition::Difficulty::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b780: push   r14
    0x231b782: push   rbx
    0x231b783: push   rax
    0x231b784: mov    r14,rsi
    0x231b787: mov    rbx,rdi
    0x231b78a: call   1e39930 <GameCore::Definition::Difficulty::GetTypeName() const@plt>
    0x231b78f: mov    rdi,rbx
    0x231b792: mov    rsi,r14
    0x231b795: mov    rdx,rax
    0x231b798: add    rsp,0x8
    0x231b79c: pop    rbx
    0x231b79d: pop    r14
    0x231b79f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231b780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DifficultyCollectionBuilder
// XP2 pending 0x21f22e0
GameCore::Definition::Difficulty * GameCore::Definition::DifficultyCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f22e0: push   r14
    0x21f22e2: push   rbx
    0x21f22e3: push   rax
    0x21f22e4: mov    r14,rdi
    0x21f22e7: mov    edi,0x30
    0x21f22ec: call   1e72570 <operator new(unsigned long)@plt>
    0x21f22f1: mov    rbx,rax
    0x21f22f4: xorps  xmm0,xmm0
    0x21f22f7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f22fb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f22ff: movaps XMMWORD PTR [rbx],xmm0
    0x21f2302: mov    rdi,rbx
    0x21f2305: call   1f92380 <GameCore::Definition::Difficulty::Difficulty()@plt>
    0x21f230a: mov    rax,QWORD PTR [r14]
    0x21f230d: xor    esi,esi
    0x21f230f: mov    rdi,r14
    0x21f2312: call   QWORD PTR [rax+0xf8]
    0x21f2318: mov    rdi,rbx
    0x21f231b: mov    esi,eax
    0x21f231d: call   1e503c0 <GameCore::Definition::Difficulty::SetDatabaseRowId(int)@plt>
    0x21f2322: mov    rax,QWORD PTR [r14]
    0x21f2325: mov    esi,0x1
    0x21f232a: mov    rdi,r14
    0x21f232d: call   QWORD PTR [rax+0xe8]
    0x21f2333: mov    rdi,rbx
    0x21f2336: mov    rsi,rax
    0x21f2339: call   1e4c920 <GameCore::Definition::Difficulty::SetDifficultyType(char const*)@plt>
    0x21f233e: mov    rax,QWORD PTR [r14]
    0x21f2341: mov    esi,0x2
    0x21f2346: mov    rdi,r14
    0x21f2349: call   QWORD PTR [rax+0xe8]
    0x21f234f: mov    rdi,rbx
    0x21f2352: mov    rsi,rax
    0x21f2355: call   1e806d0 <GameCore::Definition::Difficulty::SetName(char const*)@plt>
    0x21f235a: mov    rax,rbx
    0x21f235d: add    rsp,0x8
    0x21f2361: pop    rbx
    0x21f2362: pop    r14
    0x21f2364: ret
    0x21f2365: mov    r14,rax
    0x21f2368: mov    rdi,rbx
    0x21f236b: call   1e79f60 <operator delete(void*)@plt>
    0x21f2370: mov    rdi,r14
    0x21f2373: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f22e0";
}
// XP2 pending 0x21f2380
const char * GameCore::Definition::DifficultyCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f2380: lea    rax,[rip+0xc468e1]        # 2e38c68 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x3048>
    0x21f2387: ret
    */
    throw "TODO: reconstruct 0x21f2380";
}
// XP2 pending 0x21f2390
const char * GameCore::Definition::DifficultyCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f2390: lea    rax,[rip+0xc468f3]        # 2e38c8a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x306a>
    0x21f2397: ret
    */
    throw "TODO: reconstruct 0x21f2390";
}
#endif // XP2 scaffold
