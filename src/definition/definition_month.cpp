
#if 0 // XP2 scaffold
// GameCore::Definition::Month
// XP2 pending 0x223f480
GameCore::Definition::Month::Month() {
    /* XP2 assembly
    0x223f480: push   r15
    0x223f482: push   r14
    0x223f484: push   rbx
    0x223f485: mov    rbx,rdi
    0x223f488: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223f48d: mov    rax,QWORD PTR [rip+0x18da804]        # 3b19c98 <vtable for GameCore::Definition::Month+0xf3b30>
    0x223f494: add    rax,0x10
    0x223f498: mov    QWORD PTR [rbx],rax
    0x223f49b: lea    r14,[rbx+0x20]
    0x223f49f: mov    rdi,r14
    0x223f4a2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223f4a7: lea    rdi,[rbx+0x28]
    0x223f4ab: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223f4b0: pop    rbx
    0x223f4b1: pop    r14
    0x223f4b3: pop    r15
    0x223f4b5: ret
    0x223f4b6: mov    r15,rax
    0x223f4b9: mov    rdi,r14
    0x223f4bc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223f4c1: jmp    223f4c6
    0x223f4c3: mov    r15,rax
    0x223f4c6: mov    rdi,rbx
    0x223f4c9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223f4ce: mov    rdi,r15
    0x223f4d1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223f480";
}
// XP2 pending 0x227e130
GameCore::Definition::Month::~Month() {
    /* XP2 assembly
    0x227e130: push   rbx
    0x227e131: mov    rbx,rdi
    0x227e134: mov    rax,QWORD PTR [rip+0x189bb5d]        # 3b19c98 <vtable for GameCore::Definition::Month+0xf3b30>
    0x227e13b: add    rax,0x10
    0x227e13f: mov    QWORD PTR [rbx],rax
    0x227e142: lea    rdi,[rbx+0x28]
    0x227e146: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e14b: lea    rdi,[rbx+0x20]
    0x227e14f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e154: mov    rdi,rbx
    0x227e157: pop    rbx
    0x227e158: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227e130";
}
// XP2 pending 0x227e160
GameCore::Definition::Month::~Month() {
    /* XP2 assembly
    0x227e160: push   rbx
    0x227e161: mov    rbx,rdi
    0x227e164: call   1eb8820 <GameCore::Definition::Month::~Month()@plt>
    0x227e169: mov    rdi,rbx
    0x227e16c: pop    rbx
    0x227e16d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227e160";
}
// XP2 pending 0x223f4e0
void GameCore::Definition::Month::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x223f4e0: mov    DWORD PTR [rdi+0x10],esi
    0x223f4e3: ret
    */
    throw "TODO: reconstruct 0x223f4e0";
}
// XP2 pending 0x22e8020
void GameCore::Definition::Month::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22e8020: mov    DWORD PTR [rdi+0x14],esi
    0x22e8023: ret
    */
    throw "TODO: reconstruct 0x22e8020";
}
// XP2 pending 0x22e8550
uint32 GameCore::Definition::Month::GetTypeHash() const {
    /* XP2 assembly
    0x22e8550: mov    eax,DWORD PTR [rdi+0x18]
    0x22e8553: ret
    */
    throw "TODO: reconstruct 0x22e8550";
}
// XP2 pending 0x231d0c0
const char * GameCore::Definition::Month::GetTypeName() const {
    /* XP2 assembly
    0x231d0c0: add    rdi,0x28
    0x231d0c4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231d0c0";
}
// XP2 pending 0x29651a0
const char * GameCore::Definition::Month::GetDescription() const {
    /* XP2 assembly
    0x29651a0: add    rdi,0x20
    0x29651a4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x29651a0";
}
// XP2 pending 0x22033e0
void GameCore::Definition::Month::SetDescription(const char * description) {
    /* XP2 assembly
    0x22033e0: add    rdi,0x20
    0x22033e4: test   rsi,rsi
    0x22033e7: je     22033ee
    0x22033e9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22033ee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x22033e0";
}
// XP2 pending 0x2203400
void GameCore::Definition::Month::SetMonthType(const char * monthType) {
    /* XP2 assembly
    0x2203400: push   r14
    0x2203402: push   rbx
    0x2203403: push   rax
    0x2203404: mov    rbx,rsi
    0x2203407: mov    r14,rdi
    0x220340a: lea    rdi,[r14+0x28]
    0x220340e: test   rbx,rbx
    0x2203411: je     2203425
    0x2203413: mov    rsi,rbx
    0x2203416: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220341b: mov    rdi,rbx
    0x220341e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2203423: jmp    220342c
    0x2203425: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220342a: xor    eax,eax
    0x220342c: mov    DWORD PTR [r14+0x18],eax
    0x2203430: add    rsp,0x8
    0x2203434: pop    rbx
    0x2203435: pop    r14
    0x2203437: ret
    */
    throw "TODO: reconstruct 0x2203400";
}
// XP2 pending 0x231d090
void GameCore::Definition::Month::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d090: push   r14
    0x231d092: push   rbx
    0x231d093: push   rax
    0x231d094: mov    r14,rsi
    0x231d097: mov    rbx,rdi
    0x231d09a: call   1ee0a40 <GameCore::Definition::Month::GetTypeName() const@plt>
    0x231d09f: mov    rdi,rbx
    0x231d0a2: mov    rsi,r14
    0x231d0a5: mov    rdx,rax
    0x231d0a8: add    rsp,0x8
    0x231d0ac: pop    rbx
    0x231d0ad: pop    r14
    0x231d0af: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231d090";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MonthCollectionBuilder
// XP2 pending 0x2203440
GameCore::Definition::Month * GameCore::Definition::MonthCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2203440: push   r14
    0x2203442: push   rbx
    0x2203443: push   rax
    0x2203444: mov    r14,rdi
    0x2203447: mov    edi,0x30
    0x220344c: call   1e72570 <operator new(unsigned long)@plt>
    0x2203451: mov    rbx,rax
    0x2203454: xorps  xmm0,xmm0
    0x2203457: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220345b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220345f: movaps XMMWORD PTR [rbx],xmm0
    0x2203462: mov    rdi,rbx
    0x2203465: call   1e63c30 <GameCore::Definition::Month::Month()@plt>
    0x220346a: mov    rax,QWORD PTR [r14]
    0x220346d: xor    esi,esi
    0x220346f: mov    rdi,r14
    0x2203472: call   QWORD PTR [rax+0xf8]
    0x2203478: mov    rdi,rbx
    0x220347b: mov    esi,eax
    0x220347d: call   1e960b0 <GameCore::Definition::Month::SetDatabaseRowId(int)@plt>
    0x2203482: mov    rax,QWORD PTR [r14]
    0x2203485: mov    esi,0x1
    0x220348a: mov    rdi,r14
    0x220348d: call   QWORD PTR [rax+0xe8]
    0x2203493: mov    rdi,rbx
    0x2203496: mov    rsi,rax
    0x2203499: call   1f01b40 <GameCore::Definition::Month::SetDescription(char const*)@plt>
    0x220349e: mov    rax,QWORD PTR [r14]
    0x22034a1: mov    esi,0x2
    0x22034a6: mov    rdi,r14
    0x22034a9: call   QWORD PTR [rax+0xe8]
    0x22034af: mov    rdi,rbx
    0x22034b2: mov    rsi,rax
    0x22034b5: call   1e1c630 <GameCore::Definition::Month::SetMonthType(char const*)@plt>
    0x22034ba: mov    rax,rbx
    0x22034bd: add    rsp,0x8
    0x22034c1: pop    rbx
    0x22034c2: pop    r14
    0x22034c4: ret
    0x22034c5: mov    r14,rax
    0x22034c8: mov    rdi,rbx
    0x22034cb: call   1e79f60 <operator delete(void*)@plt>
    0x22034d0: mov    rdi,r14
    0x22034d3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2203440";
}
// XP2 pending 0x22034e0
const char * GameCore::Definition::MonthCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22034e0: lea    rax,[rip+0xc3ae6d]        # 2e3e354 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8734>
    0x22034e7: ret
    */
    throw "TODO: reconstruct 0x22034e0";
}
// XP2 pending 0x22034f0
const char * GameCore::Definition::MonthCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22034f0: lea    rax,[rip+0xc3ae79]        # 2e3e370 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8750>
    0x22034f7: ret
    */
    throw "TODO: reconstruct 0x22034f0";
}
#endif // XP2 scaffold
